// OpenSportSense PassRing Rev C. Classic ESP32-WROOM, Arduino-ESP32 3.3.5.
#include <Arduino.h>
#include <WiFi.h>
#include <Wire.h>
#include "Piezo.h"
#include <WebServer.h>
#include <Preferences.h>
#include <BLEDevice.h>
#include <BLE2902.h>
#include <esp_system.h>
#include <esp32-hal-rmt.h>
#include "Counter.h"
#include "Transit.h"
#include "Dashboard.h"

constexpr int TX_PINS[]={32,33,25,26,27,14};
constexpr int RX_PINS[]={23,22,21,19,18,17};
constexpr int PIXELS[]={13,16};
constexpr unsigned LED_COUNT=50; // per side, GRB 800 kHz
constexpr unsigned IR_HZ=38000; // confirm TSOP38238 before enabling
constexpr unsigned ARM_MS=300000;
constexpr char SERVICE[]="bae10001-e682-4fec-87c2-0ae54bcfb102";
constexpr char STATUS_ID[]="bae10002-e682-4fec-87c2-0ae54bcfb102";
constexpr char CONTROL_ID[]="bae10003-e682-4fec-87c2-0ae54bcfb102";
Preferences prefs;
WebServer http(80);
BLECharacteristic *statusChar=nullptr;
volatile bool connected=false,advertiseAgain=false;
bool bleMode=false;
QueueHandle_t commands, snapshots;
uint8_t packet[60]={2};
QueueHandle_t discs;
rmt_data_t burst[16], strip[LED_COUNT*24];
volatile uint32_t edges[6]={};

void ARDUINO_ISR_ATTR falling(void *arg) {
  edges[(uintptr_t)arg]++;
}
void sendCommand(uint8_t cmd) {
  if(cmd>=1 && cmd<=3) xQueueSend(commands,&cmd,0);
}
class Control : public BLECharacteristicCallbacks {
  void onWrite(BLECharacteristic *ch) override {
    auto val=ch->getValue();
    if(val.length()==1) sendCommand(val[0]);
  }
};
class Connections : public BLEServerCallbacks {
  void onConnect(BLEServer*) override {connected=true;}
  void onDisconnect(BLEServer*) override {connected=false;advertiseAgain=true;}
};
void startBluetooth(const char *name) {
  BLEDevice::init(name);
  BLEServer *server=BLEDevice::createServer();
  server->setCallbacks(new Connections());
  auto service=server->createService(SERVICE);
  statusChar=service->createCharacteristic(STATUS_ID,BLECharacteristic::PROPERTY_READ|BLECharacteristic::PROPERTY_NOTIFY);
  statusChar->addDescriptor(new BLE2902());
  statusChar->setValue(packet,20);
  auto ctrl=service->createCharacteristic(CONTROL_ID,BLECharacteristic::PROPERTY_WRITE);
  ctrl->setCallbacks(new Control());
  service->start();
  auto ad=BLEDevice::getAdvertising();
  ad->addServiceUUID(SERVICE);
  ad->setScanResponse(true);
  ad->start();
}
void startLocal(const char *name) {
  String key=prefs.getString("key","");
  if(key.length()!=12) {
    char temp[13];
    snprintf(temp,sizeof temp,"%08lx%04lx",(unsigned long)esp_random(),(unsigned long)(esp_random()&65535));
    key=temp;prefs.putString("key",key);
  }
  WiFi.mode(WIFI_AP);
  if(!WiFi.softAP(name,key.c_str())) {Serial.println("AP failed");return;}
  Serial.printf("Join %s  password %s  http://%s/\n",name,key.c_str(),WiFi.softAPIP().toString().c_str());
  http.on("/",HTTP_GET,[]{http.send_P(200,"text/html; charset=utf-8",DASHBOARD);});
  http.on("/state",HTTP_GET,[]{
    http.sendHeader("Cache-Control","no-store");
    if(packet[20]!=0xc3){http.send(503,"text/plain","Starting");return;}
    http.setContentLength(sizeof packet);
    http.send(200,"application/octet-stream","");
    http.sendContent((const char*)packet,sizeof packet);
  });
  const char *headers[]={"X-PassRing"};
  http.collectHeaders(headers,1);
  http.on("/control",HTTP_POST,[]{
    String s=http.arg("plain");
    if(http.header("X-PassRing")!="1" || s.length()!=1 || s[0]<'1'||s[0]>'3'){
      http.send(400,"text/plain","Invalid command");return;
    }
    sendCommand(s[0]-'0');http.send(200,"text/plain","queued");
  });
  http.begin();
}
bool pixels(uint32_t grb) {
  // 40 MHz tick. 0 = 0.4/0.85 us, 1 = 0.8/0.45 us.
  for(unsigned i=0;i<LED_COUNT*24;i++) {
    bool one=grb&(1UL<<(23-i%24));
    strip[i].level0=1;strip[i].duration0=one?32:16;
    strip[i].level1=0;strip[i].duration1=one?18:34;
  }
  for(int pin:PIXELS) if(!rmtWrite(pin,strip,LED_COUNT*24,50)) return false;
  return true;
}
bool initOutputs(){
  for(int i=0;i<6;i++){
    pinMode(RX_PINS[i],INPUT_PULLUP);
    attachInterruptArg(RX_PINS[i],falling,(void*)(uintptr_t)i,FALLING);
    if(!rmtInit(TX_PINS[i],RMT_TX_MODE,RMT_MEM_NUM_BLOCKS_1,10000000))return false;
  }
  for(int pin:PIXELS) if(!rmtInit(pin,RMT_TX_MODE,RMT_MEM_NUM_BLOCKS_1,40000000))return false;
  unsigned period=(10000000+IR_HZ/2)/IR_HZ;
  for(auto &v:burst){
    v.level0=1; v.duration0=period/4;
    v.level1=0; v.duration1=period-period/4;
  }
  return pixels(0);
}
// Dedicated sampler keeps I2C retries out of the IR scan loop.
struct Sample {int16_t xyz[3]; uint32_t stamp; bool valid;};
QueueHandle_t samples;
uint8_t address=0x68;
bool readRegs(uint8_t reg,uint8_t *data,uint8_t n){
  Wire.beginTransmission(address);
  Wire.write(reg);
  if(Wire.endTransmission(false)!=0 || Wire.requestFrom(address,(size_t)n)!=n)return false;
  for(int i=0;i<n;i++)data[i]=Wire.read();
  return true;
}
bool writeReg(uint8_t reg,uint8_t value){
  Wire.beginTransmission(address);Wire.write(reg);Wire.write(value);
  return Wire.endTransmission()==0;
}
bool findIMU(){
  for(address=0x68;address<=0x69;++address){
    uint8_t id=0;
    if(!readRegs(0x75,&id,1) || id!=0x68 || !writeReg(0x6b,0))continue;
    delay(100);
    // 94 Hz accelerometer bandwidth, +/-16 g, full internal rate.
    if(writeReg(0x1a,2) && writeReg(0x19,0) && writeReg(0x1c,0x18)
       && readRegs(0x1c,&id,1) && (id&0x18)==0x18)return true;
  }
  return false;
}
void imuTask(void*){
  if(!Wire.begin(4,5,100000)){vTaskDelete(nullptr);return;}
  Wire.setTimeOut(10);
  for(;;){
    if(findIMU()){
      TickType_t tick=xTaskGetTickCount();
      for(;;){
        Sample s={};
        uint8_t data[6];
        s.valid=readRegs(0x3b,data,6);
        s.stamp=millis();
        if(s.valid)for(int i=0;i<3;i++)s.xyz[i]=(int16_t)((data[2*i]<<8)|data[2*i+1]);
        xQueueSend(samples,&s,0);
        if(!s.valid)break;
        vTaskDelayUntil(&tick,pdMS_TO_TICKS(4));
      }
    }
    delay(1500);
  }
}
void discTask(void*) {
  const uint8_t pins[]={36,39,34,35};
  analogReadResolution(12);
  for(int i=0;i<4;i++)if(PIEZO_MASK&(1<<i))analogSetPinAttenuation(pins[i],ADC_11db);
  for(;;){
    DiscFrame frame={};
    for(int i=0;i<4;i++)if(PIEZO_MASK&(1<<i))frame.value[i]=analogRead(pins[i]);
    xQueueSend(discs,&frame,0);
    vTaskDelay(1);
  }
}
void scanTask(void*) {
  Counter state;
  Transit transit;
  Impact imu,disc,combined;
  Piezo pz;
  uint32_t window=0;
  uint32_t lastSample=0; bool red=false;
  if(!initOutputs())state.phase=Counter::Fault;
  uint32_t armed=0,previous=0,lit=0,flash=0;
  bool flashing=false;
  for(;;){
    uint8_t cmd,raw=0;
    while(xQueueReceive(commands,&cmd,0)==pdTRUE) {
      if(cmd==4 && state.phase!=Counter::Fault){
        bool enable=state.phase==Counter::Off;
        state=Counter();transit=Transit();imu=Impact();disc=Impact();combined=Impact();pz.reset();flashing=false;
        if(enable){armed=millis();state.phase=Counter::Align;}
      }else {
        if(cmd==1 && !state.live()){
          xQueueReset(discs);
          xQueueReset(samples);
        }
        state.command(cmd);
        if(cmd==3){transit=Transit();imu.stop();imu.hits=0;imu.peak=0;disc=Impact();combined=Impact();pz.reset();}
      }
    }
    if(state.phase!=Counter::Off && state.phase!=Counter::Fault && millis()-armed>=ARM_MS){
      state.phase=Counter::Off;flashing=false;
    }
    uint32_t begin=micros(),period=begin-previous; previous=begin;
    uint32_t prior=state.count;
    uint16_t oldHits=combined.hits;
    if(state.phase!=Counter::Off && state.phase!=Counter::Fault){
      if(state.phase!=Counter::Running)transit.clearEdges();
      for(int i=0;i<6;i++){
        // A static LOW, disconnected wire or missing falling edge is not a clear beam.
        bool idle=digitalRead(RX_PINS[i])==HIGH;
        uint32_t before=edges[i];
        uint32_t probe=micros();
        if(!rmtWrite(TX_PINS[i],burst,16,15)){state.phase=Counter::Fault;break;}
        delayMicroseconds(145);
        if(!idle || before==edges[i])raw|=1u<<i;
        transit.beam[i].sample(probe,(raw&(1u<<i))!=0);
        delayMicroseconds(510);
      }

      state.frame(millis(),raw);
      if(state.count!=prior){
        transit.finish(state.last);
        transit.clearEdges();
      }
    }
    const uint32_t now=millis();
    if(now-window>=400){
      window=now;
      for(auto &level:pz.recent)level=0;
    }
    DiscFrame frame;
    while(xQueueReceive(discs,&frame,0)==pdTRUE){
      if(pz.sample(frame,state.live(),now)){
        disc.trigger(now);
        combined.trigger(now);
      }
    }
    Sample s;
    while(xQueueReceive(samples,&s,0)==pdTRUE){
      lastSample=s.stamp;
      if(s.valid){
        if(imu.sample(now,s.xyz,state.live()))combined.trigger(now);
      }
      else imu.lost();
    }
    if(millis()-lastSample>100)imu.lost();
    resolveImpacts(imu,disc,combined,now,state.count!=prior,state.crossing,state.live());
    if(state.count!=prior || combined.hits!=oldHits){
      red=combined.hits!=oldHits;flash=millis();flashing=true;
    }
    if(millis()-flash>140 || !state.live())flashing=false;
    uint32_t color=flashing?(red?0x000c00:0x0c0002):0;
    if(lit!=color && state.phase!=Counter::Fault){
      if(!pixels(color))state.phase=Counter::Fault;
      lit=color;
    }
    uint8_t out[60];
    state.encode(out,raw,period>65535?65535:period,imu);
    out[18]=combined.hits;out[19]=combined.hits>>8;
    pz.encode(out+20,imu,disc);
    transit.encode(out+40,state.count,state.lastAt);
    xQueueOverwrite(snapshots,out);
    vTaskDelay(state.phase==Counter::Off||state.phase==Counter::Fault?10:1);
  }
}
void setup(){
  Serial.begin(115200);pinMode(0,INPUT_PULLUP);
  commands=xQueueCreate(8,1);snapshots=xQueueCreate(1,sizeof packet);
  samples=xQueueCreate(32,sizeof(Sample));
  discs=xQueueCreate(64,sizeof(DiscFrame));
  if(!commands||!snapshots||!samples||!discs)abort();
  prefs.begin("passring",false);
  bleMode=prefs.getBool("ble",false);
  char name[24];
  snprintf(name,sizeof name,"PassRing-%04X",(unsigned)(ESP.getEfuseMac()>>32)&65535);
  Serial.printf("%s / %s. Tap BOOT to arm or disarm. Hold 2s then release to switch mode.\n",name,bleMode?"BLE":"Wi-Fi");
  if(bleMode)startBluetooth(name);else startLocal(name);
  if(PIEZO_MASK && xTaskCreatePinnedToCore(discTask,"discs",4096,nullptr,2,nullptr,0)!=pdPASS)abort();
  if(xTaskCreatePinnedToCore(imuTask,"imu",4096,nullptr,3,nullptr,1)!=pdPASS)abort();
  if(xTaskCreatePinnedToCore(scanTask,"ring",6144,nullptr,2,nullptr,1)!=pdPASS)abort();
}
void loop(){
  static bool pressed=false;
  static uint32_t down=0,last=0;
  if(!digitalRead(0)){
    if(!pressed){pressed=true;down=millis();}
  }else if(pressed){
    pressed=false;uint32_t duration=millis()-down;
    if(duration>=2000){prefs.putBool("ble",!bleMode);prefs.end();delay(80);ESP.restart();}
    else if(duration>=45){uint8_t cmd=4;xQueueSend(commands,&cmd,0);}
  }
  static uint8_t part=0;
  if(millis()-last>=(bleMode?34:100)){
    last=millis();
    if(!bleMode || part==0)xQueuePeek(snapshots,packet,0);
    if(bleMode){
      if(advertiseAgain){advertiseAgain=false;BLEDevice::startAdvertising();}
      statusChar->setValue(packet+20*part,20);
      part=packet[40]==0xd1?(part+1)%3:0;
      if(connected)statusChar->notify();
    }
  }
  if(!bleMode)http.handleClient();
  delay(2);
}
