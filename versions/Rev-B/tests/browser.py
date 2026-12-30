"""Run with Playwright Python and Chromium. No ESP32 or network required."""
from playwright.sync_api import sync_playwright
import pathlib
with sync_playwright() as engine:
    browser=engine.chromium.launch()
    page=browser.new_page(viewport={'width':390,'height':844})
    errors=[]
    page.on('pageerror',lambda e:errors.append(str(e)))
    page.on('dialog',lambda d:d.accept())
    page.goto((pathlib.Path(__file__).resolve().parents[1]/'index.html').as_uri())
    page.click('#demo')
    page.click('#go')
    page.click('#try')
    page.wait_for_function("document.querySelector('#score').textContent==='1'")
    page.click('#go')
    page.wait_for_function("document.querySelector('#phase').textContent==='Paused'")
    assert page.evaluate('document.body.scrollWidth<=innerWidth')
    page.click('#clear')
    assert page.inner_text('#score')=='0'
    page.evaluate("""()=>{
    window.fetch=async (path,opt)=>{
      if(path==='/control'){window.sent=opt.body;return {ok:true}}
      return {ok:true,arrayBuffer:async()=>Uint8Array.of(1,3,1,9,7,0,0,0,96,234,0,0,0,0,0,0,0,32).buffer}
    }
    }""")
    page.click('#wifi')
    page.wait_for_function("document.querySelector('#score').textContent==='7'")
    assert page.inner_text('#clock')=='01:00'
    page.click('#go')
    assert page.evaluate('sent')=='2'
    page.evaluate("""()=>{
      const st=new EventTarget();
      st.startNotifications=async()=>{window.st=st;st.value=new DataView(Uint8Array.of(1,2,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0).buffer);st.dispatchEvent(new Event('characteristicvaluechanged'))};
      const ctrl={writeValueWithResponse:async v=>window.written=v[0]};
      const d=new EventTarget();window.d=d;
      d.gatt={connected:true,disconnect:()=>d.dispatchEvent(new Event('gattserverdisconnected')),connect:async()=>({getPrimaryService:async()=>({getCharacteristic:async k=>k.startsWith('bae10002')?st:ctrl})})};
      Object.defineProperty(navigator,'bluetooth',{value:{requestDevice:async()=>d}})
    }""")
    page.click('#ble')
    page.wait_for_function("document.querySelector('#phase').textContent==='Ready'",timeout=2000)
    page.click('#go')
    assert page.evaluate('written')==1
    page.evaluate('d.gatt.disconnect()')
    assert page.is_disabled('#go') and page.inner_text('#badge')=='Offline'
    assert not errors,errors
    browser.close()
