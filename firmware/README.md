# PassRing Rev A firmware

Bench prototype for a classic 30-pin ESP32-WROOM. The dashboard runs without a cloud service. One firmware image supports two connection modes, one at a time. Counting happens on the ring, so closing a tab does not interrupt a running session. The browser demo is simulated.

## First run

1. Try **Try demo** on the [dashboard](https://aaron-ragsdale.github.io/PassRing/) or run `python3 -m http.server 8000` from the repository root and open http://localhost:8000 on that computer.
2. With the ESP32 removed from the carrier, install **esp32 by Espressif Systems 3.3.5** in Arduino IDE. Open [PassRing.ino](PassRing/PassRing.ino) with both headers in the same directory. Select **ESP32 Dev Module**, 4 MB flash and **Huge APP (3 MB No OTA)** on a 4 MB module. All libraries come with this board package.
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

## Rev A wiring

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

Wi-Fi GET /state returns an 18-byte snapshot. POST /control with X-PassRing set to 1 and a single ASCII digit as the plain text body. Use 1 for start/resume, 2 for pause, 3 for reset. Confirm changes in subsequent snapshots. Commands received in an invalid state are ignored.

BLE uses service `bae10001-e682-4fec-87c2-0ae54bcfb102`. Replace the first group with `bae10002` for status (read/notify) and `bae10003` for commands (write with response). Write one binary byte with value 1, 2 or 3. Notifications arrive about ten times per second and contain the same little-endian packet as Wi-Fi.

| Offset | Value |
| --- | --- |
| 0 | Protocol version 1 |
| 1 | Phase 0 off, 1 aligning, 2 ready, 3 running, 4 held, 5 paused, 6 output fault |
| 2, 3 | Current missing mask and last counted beam mask, one byte each |
| 4, 8, 12 | Count, active milliseconds, last pass at active milliseconds, each uint32 |
| 16 | Scan interval in microseconds, uint16, capped at 65535 |

## Development

Edit [index.html](../index.html) and run `python3 tools/embed.py` from the root before flashing. Commit Dashboard.h with the HTML. Run the following from the repository root.

```sh
g++ -std=c++17 -Wall -Wextra tests/count.cpp -o /tmp/passring-test && /tmp/passring-test
node tests/dashboard.mjs
# Optional real browser with simulated transports, requires Python Playwright and its Chromium
python3 tests/browser.py
```

[Web Bluetooth browser requirements](https://developer.chrome.com/docs/capabilities/bluetooth) · [ESP32 RMT API](https://docs.espressif.com/projects/arduino-esp32/en/latest/libraries/rmt.html)
