# PassRing Rev C firmware

Bench prototype for a classic 30-pin ESP32-WROOM. The dashboard runs without a cloud service. One firmware image supports two connection modes, one at a time. Counting happens on the ring, so closing a tab does not interrupt a running session. The browser demo is simulated.

## First run

1. Try **Try demo** on the [dashboard](https://aaron-ragsdale.github.io/PassRing/) or run `python3 -m http.server 8000` from the repository root and open http://localhost:8000 on that computer.
2. With the ESP32 removed from the carrier, install **esp32 by Espressif Systems 3.3.5** in Arduino IDE. Open [PassRing.ino](PassRing/PassRing.ino) with all five headers in the same directory. Select **ESP32 Dev Module**, 4 MB flash and **Huge APP (3 MB No OTA)** on a 4 MB module. All libraries come with this board package.
3. Upload over USB. Open Serial Monitor at 115200 baud and tap EN to see the network name and generated Wi-Fi password. Save the password. It persists until flash storage is erased. Test both connections with the module on USB alone. Missing sensors should prevent counting.
4. Disconnect USB before seating the ESP32. Follow [Wiring.pdf](../Wiring.pdf) and [the build notes](../BUILD.md). J17 needs externally fused, regulated 5 V. Remove the module to program it. Confirm the IR parts, emitter drive limits, optical safety and power path before arming. Do not rely on prototype detection for safety.

## Two routes to the same dashboard

| Mode | How to connect | Where the page lives |
| --- | --- | --- |
| Wi-Fi, default | Join PassRing-XXXX, stay connected without internet, then open http://192.168.4.1 | Embedded on the ESP32. No router required. Good for iPad Safari. |
| BLE | Leave the computer on its normal network. Open the HTTPS dashboard in Chrome on Mac or Android, choose **Connect BLE**, then select the ring. | Static website or localhost. The browser communicates directly with the ESP32 over GATT. |

With the board already running, **hold BOOT for at least two seconds and release** to switch modes and restart. Allow access to BOOT in the enclosure. The selection persists, the session does not. Holding BOOT during reset can enter download mode. Use the local IP in Wi-Fi mode. An HTTPS page on another origin cannot act as a proxy to the ring. Web Bluetooth needs a supported browser, Bluetooth permission and a secure context.

Use one operator on a supervised bench. Anyone joined to the access point can control the session. BLE control is unpaired and unauthenticated. Disconnect if finished. No accounts, remote storage or persistent score history.

## First passes

- Tap BOOT once to arm for five minutes. Tap again to disarm. The count stays visible until reset or re-arming. Only the physical button enables scanning. The timer runs while counting, including a held obstruction.
- Align all six pairs. A broken orange line means the expected receiver response was missing or the input was already low. Clear all beams continuously for 500 ms, then select Start. Hold a card over each pair individually to verify the channel map. Check this before using a ball.
- A candidate begins after two consecutive misses on one beam. Nearby breaks merge into one event. After 45 ms continuously clear, the counter adds one pass. A candidate still open at 450 ms is rejected and needs 150 ms clear to re-arm. Pause discards a pending pass. Reset clears the count and timer. The event is an optical crossing, not proof of a ball or direction.
- Both strips flash briefly at low brightness on a count. Adjust LED_COUNT in the sketch if the two GRB strips are not 50 pixels each. Verify maximum load separately. Keep the IR carrier matched to the actual receiver suffix. Defaults assume 38 kHz TSOP38238.
- For validation, log manual totals for 20 slow and 20 fast passes, long obstructions and two rapid passes. Check for cross-talk, indoor/outdoor interference and unintended hand triggers. A short interruption can fall between dashboard updates. The last-pass mask and running count come from the device. No physical accuracy or speed claims yet.

## Ball speed

Use three beams in each of two parallel planes. The ring opening and its frame thickness may differ from the actual optical spacing. Measure between beam centers along the axis perpendicular to the planes. The SVG shows both sets looking through the opening.

| Layer | Channels | TX | RX |
| --- | --- | --- | --- |
| Front | Top, Mid V, Bottom | J3–J5 | J9–J11 |
| Rear | Right, Mid H, Left | J6–J8 | J12–J14 |

- Enter the measured gap in **Beam spacing** in mm. A blank or zero gap disables the readout. The dashboard stores the value locally per browser and site when storage is available. Enter it separately for the ESP32 page and the hosted BLE page. Recheck when switching rings. Editing the gap recalculates the last timed pass.
- For example, 200 mm / 20 ms = 10 m/s = 22.4 mph. Try demo, enter 200, press Start and simulate the first pass to check the arithmetic. Demo timings are synthetic.
- The ESP32 timestamps each probe with micros(). For each confirmed beam interruption, the entry lies between the previous clear sample and first blocked sample. The exit lies between the final blocked sample and next clear sample. The midpoint of the two edge estimates approximates the center of a round ball moving straight through, even with different chord lengths. The firmware intersects timing intervals within each plane. It uses the absolute difference between plane centers, so both directions work. It never uses browser arrival times.
- The estimate measures speed perpendicular to the ring. Angled throws, deflections, misalignment, receiver delays and nonuniform motion can bias it. The displayed range describes sampling uncertainty only. An optical pass can still count without a speed. Missing layers, repeated breaks in a beam, conflicting timing or transit no larger than twice the timing uncertainty suppress the reading.
- Before locking the spacers, check the displayed scan period under load. With one beam per plane and uniform scans, aim for transit longer than two full scans, preferably several. For example, at 10 m/s and 8 ms per scan, 160 mm is only two scans. At 100 mm the same pass takes 10 ms and may have no speed. This is a sizing example, not a measured scan rate. Each beam must also catch two consecutive blocked samples. If the gap is large enough for all beams to clear for 45 ms between planes the existing counter can split a pass. Keep both interruptions within the 450 ms crossing window. Validate slow and fast throws in both directions against independent timing or high-frame-rate video before relying on the results.

## Rev C wiring

| Beam | TX / GPIO | RX / GPIO |
| --- | --- | --- |
| Top | J3 / 32 | J9 / 23 |
| Mid V | J4 / 33 | J10 / 22 |
| Bottom | J5 / 25 | J11 / 21 |
| Right | J6 / 26 | J12 / 19 |
| Mid H | J7 / 27 | J13 / 18 |
| Left | J8 / 14 | J14 / 17 |

J15 and J16 use GPIO13 and GPIO16 through U1. The scanner sends a 16-cycle burst to one emitter at a time and checks for a falling edge on its receiver. Six RMT channels generate IR and two drive pixels. An extra 655 microseconds per beam provides response time and a dark interval. The paired receiver must first return high. Tune after testing the [receiver data sheet](https://www.vishay.com/docs/82491/tsop382.pdf) against the fitted module. Mask bits 0 through 5 follow the table.

## Interface for other websites

Wi-Fi GET /state returns a 60-byte snapshot (score, diagnostics and transit, 20 bytes each). POST /control with X-PassRing set to 1 and a single ASCII digit as the plain text body. Use 1 for start/resume, 2 for pause, 3 for reset. Confirm changes in subsequent snapshots. Commands received in an invalid state are ignored.

BLE uses service `bae10001-e682-4fec-87c2-0ae54bcfb102`. Replace the first group with `bae10002` for status (read/notify) and `bae10003` for commands (write with response). Write one binary byte with value 1, 2 or 3. Notifications cycle through the three little-endian frames from the same snapshot at roughly 34 ms intervals. Dispatch by first byte. Use the Rev C dashboard for this firmware.

| Offset | Value |
| --- | --- |
| 0 | Protocol version 2 |
| 1 | Phase 0 off, 1 aligning, 2 ready, 3 running, 4 held, 5 paused, 6 output fault |
| 2, 3 | Current missing mask (low 6 bits) with IMU online in bit 7, then last counted beam mask |
| 4, 8, 12 | Count, active milliseconds, last pass at active milliseconds, each uint32 |
| 16 | Scan interval in 0.1 ms units, capped at 255 |
| 17 | Session peak dynamic acceleration in 0.1 g units, capped at 255 |
| 18 | Combined estimated rim misses, uint16, saturating at 65535 |

The transit frame starts with 0xD1. Byte 1 is quality (0 none, 1 usable, 2 missing layer, 3 inconsistent, 4 too close). Bytes 2–3 are reserved. Four little-endian uint32 values at offsets 4, 8, 12 and 16 hold pass count, last pass time in active ms, transit in µs and sampling uncertainty in µs. Match both count and last pass time to the score before display. Only quality 1 permits a speed. Use the updated dashboard with the new firmware. The new dashboard accepts older status packets without speed.

## Development

Edit [index.html](../index.html) and run `python3 tools/embed.py` from the root before flashing. Commit Dashboard.h with the HTML. Run the following from the repository root.

```sh
g++ -std=c++17 -Wall -Wextra tests/count.cpp -o /tmp/passring-test && /tmp/passring-test
node tests/dashboard.mjs
# Optional real browser with simulated transports, requires Python Playwright and its Chromium
python3 tests/browser.py
```

[Web Bluetooth browser requirements](https://developer.chrome.com/docs/capabilities/bluetooth) · [ESP32 RMT API](https://docs.espressif.com/projects/arduino-esp32/en/latest/libraries/rmt.html)

## Rim impact test

With the antenna notch up, J18 starts at the square pad on the right. Match labels individually. The extra GY-521 pins can remain open on a module with an onboard AD0 bias. Confirm the actual 30-pin ESP32 pinout before fabrication.

| J18 | GY-521 | Rev A solder point on J2 |
| --- | --- | --- |
| 1 | VCC | 15 (3V3) |
| 2 | GND | 14 (GND) |
| 3 | SCL | 8 (GPIO5) |
| 4 | SDA | 11 (GPIO4) |

For an existing Rev A board, solder a removable four-wire pigtail to the underside of J2 with power disconnected. Use the archived Rev B sketch or set PIEZO_MASK to 0 on Rev C firmware. Verify continuity, insulate the joints and strain-relieve the cable. The controller supplies 3.3 V. Verify the specific breakout works at this input and has pull-ups to a compatible supply. No pull-ups are fitted on the controller. Check idle levels and cold boot with the module attached, since GPIO5 is sampled at reset. Never pull either line to 5 V. Keep the harness short, away from strip power. Test under full LED activity with the final cable.

1. Bolt the insulated module firmly to the ring near the controller. Leave it still at power-up. Check that the dashboard reports a connected IMU. The sketch checks 0x68 and 0x69 and retries on loss. IR counting can continue without it. An outage makes the miss total incomplete.
2. In a running session, measure the displayed peak with no throws, normal floor vibration and representative stand bumps. Reset and restart between trials. Repeat for soft and hard strikes at several points, including the opposite side. Record the peak for each. Only set the threshold between background and real hits if the ranges separate. Otherwise change the mount or add sensing.
3. Compare manual labels for clean passes, hits that bounce away, hits that go through, complete airballs and rapid pairs. Test at least 20 of each. A nearby hand or frame movement can also break a beam. A hit that breaks a beam without going through can look like a pass. Report estimated rim misses separately from true shooting accuracy.

The firmware reads the accelerometer only at a target 250 Hz with ±16 g range over 100 kHz I²C. It subtracts a moving gravity baseline and takes the 3D residual magnitude. The initial 1.5 g threshold in Impact.h is provisional. After an impact it waits 250 ms and waits out a crossing already in progress. A confirmed pass cancels the pending impact and suppresses new impacts for 250 ms. Ringing needs 400 ms below threshold before another impact. Closely spaced attempts can merge. A miss flashes red and a pass flashes green. Pause cancels pending hits. Reset clears totals and peak. The dashboard accepts v1 pass-only and v2 packets.

[MPU-6050 register map](https://invensense.tdk.com/wp-content/uploads/2015/02/MPU-6000-Register-Map.pdf) · [ESP32 strap settings](https://docs.espressif.com/projects/arduino-esp32/en/latest/boards/ESP32-DevKitC-1.html)

## Piezo comparison

1. Use the [Rev C bench checks](../BUILD.md#piezo-harnesses-and-input-limits) first. J19 top, J20 bottom, J21 right and J22 left use GPIO36, GPIO39, GPIO34 and GPIO35. Set PIEZO_MASK in [Piezo.h](PassRing/Piezo.h) to the populated inputs. Bits 0 through 3 follow that order. Use 0x0F for all, 0x03 for top and bottom, 0 for IMU alone. For a piezo-only test disconnect J18 with the power off.
2. Leave the ring still at power-up. Startup averages 256 frames and checks for a plausible bias. Check means the channel is warming up or its bias failed. Inspect wiring and reboot if it persists. A missing disc can still show valid bias. Tap each disc in a running session and check its response. The task polls all enabled inputs then sleeps one RTOS tick. Short spikes can be missed.
3. Start a session. The impact panel shows recent deviations in 400 ms windows, session peaks in raw 12-bit ADC counts, the last triggered group and independent IMU and piezo miss totals. Reset and start between trials for single-throw peaks. Thresholds start at 140 counts per channel and 1.5 g for the IMU. These are provisional. Discs can respond to the same vibration. A large peak is not proof of impact location.
4. Record quiet peaks, stand bumps, LED switching, gym-floor bounces and light and hard hits at each segment. Check at least 20 trials per condition, including passes that touch the frame. Repeat after disassembly. Choose each TRIP value above nuisance peaks and below light-hit peaks only if those ranges separate. Repeat the trials after tuning.
5. A trigger from either sensor can start a combined event. It is held for 250 ms or until an active crossing resolves. A valid pass takes priority. The 400 ms ringing interval merges overlapping hits. Totals can differ for closely spaced attempts. Do not sum the two independent counts. A stand bump can still count. No detector can see a complete airball.

Diagnostic frame offsets follow. Positions use top, bottom, right, left order. The existing score format remains version 2.

| Bytes | Meaning |
| --- | --- |
| 0 | 0xC3 |
| 1, 2, 3 | Bias-valid, last piezo trigger group, enabled masks |
| 4–5, 6–7 | IMU and piezo independent estimates, uint16 each |
| 8–15 | Four session peaks, uint16 each |
| 16–19 | Four recent peaks divided by 16, uint8 each |
