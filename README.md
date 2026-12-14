# AirScout ESP32 Device Explorer

A static, no-backend dashboard for nearby Wi-Fi networks and Bluetooth Low Energy devices scanned by an ESP32.

## How the connection works

1. Flash [`esp32/airscout.ino`](esp32/airscout.ino) to a classic ESP32, after entering the Wi-Fi name and password in the sketch. The sketch prints scan JSON to USB Serial at 115200 baud and serves the same scan at `/api/scan` over Wi-Fi.
2. Open the AirScout site and click **Connect ESP32**.
3. Choose **Connect COM port** for USB Serial, or enter the ESP32's local IP under **Wi-Fi**. Both connections can be active together.
4. For Wi-Fi, allow the browser's local-network permission prompt. AirScout requests `http://<ESP32-IP>/api/scan` every three seconds by default. For COM, close Arduino Serial Monitor/Plotter and use 115200 baud.

Keep the ESP32 and the browser device on the same Wi-Fi network. Guest Wi-Fi networks with client isolation can prevent them from reaching each other.

## Browser and firmware notes

- The site is plain HTML/CSS/JavaScript with no backend or database. USB Serial is handled directly by Web Serial; the firmware also prints one newline-delimited JSON scan every five seconds.
- GitHub Pages serves it over HTTPS. Current Chrome/Edge may ask permission before a public HTTPS page talks to a local-network device. Safari and some other browsers block this mixed HTTP/HTTPS setup; for those, use the page served directly from the ESP32 or a local HTTP page.
- Firmware responds with JSON containing `wifi` and `bluetooth` arrays and sends permissive CORS headers for the browser request.
- The included BLE scanning sketch targets classic ESP32 boards with Arduino-ESP32 core 2.x (bundled legacy BLE API). ESP32-C3/S3 or Arduino core 3.x may require the NimBLE or newer BLE API variant.
- Firmware scans Wi-Fi and BLE every five seconds, returns the latest scan from `/api/scan`, and prints that same JSON to Serial. A BLE scan takes about three seconds.

## Local preview

Open `index.html` directly to preview sample data, or serve the repository locally:

```powershell
python -m http.server 8000
```

Then open `http://localhost:8000`.
