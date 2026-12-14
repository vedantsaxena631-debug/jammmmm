# AirScout ESP32 Device Explorer

A static, no-backend dashboard for nearby Wi-Fi networks and Bluetooth Low Energy devices scanned by an ESP32.

## How the connection works

1. Flash [`esp32/airscout.ino`](esp32/airscout.ino) to a classic ESP32, after entering the Wi-Fi name and password in the sketch.
2. Open the Serial Monitor once at 115200 baud to read the printed local IP address, then close it. Serial is only used during firmware setup; the dashboard itself uses Wi-Fi.
3. Open the AirScout site, choose **Connect over Wi-Fi**, and enter the IP address shown by the ESP32.
4. Allow the browser's local-network permission prompt. The page reads `http://<ESP32-IP>/api/scan` every three seconds by default.

Keep the ESP32 and the browser device on the same Wi-Fi network. Guest Wi-Fi networks with client isolation can prevent them from reaching each other.

## Browser and firmware notes

- The site is plain HTML/CSS/JavaScript with no backend or database.
- GitHub Pages serves it over HTTPS. Current Chrome/Edge may ask permission before a public HTTPS page talks to a local-network device. Safari and some other browsers block this mixed HTTP/HTTPS setup; for those, use the page served directly from the ESP32 or a local HTTP page.
- Firmware responds with JSON containing `wifi` and `bluetooth` arrays and sends permissive CORS headers for the browser request.
- The included BLE scanning sketch targets classic ESP32 boards with Arduino-ESP32 core 2.x (bundled legacy BLE API). ESP32-C3/S3 or Arduino core 3.x may require the NimBLE or newer BLE API variant.
- Scans are performed when `/api/scan` is requested; a BLE scan takes about three seconds.

## Local preview

Open `index.html` directly to preview sample data, or serve the repository locally:

```powershell
python -m http.server 8000
```

Then open `http://localhost:8000`.
