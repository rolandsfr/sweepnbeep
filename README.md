# RADAR

This projects aims to build RWS and TWS radar that works in a IFF system.
It uses ESP32 MCUs for WSN and embedded and linux host for more resource demanding computing and radar visualization.

This project was done in University of Latvia, faculty of computer science.

## Hardware

Project utilized ESP32 WROOM dev board for main radar and ESP32-C to communicate with via IFF (Identification Friend or Foe) protocol.

## Firmware (ESP32-D, ESP-IDF / C)

Toolchain: [PlatformIO](https://platformio.org/) — install the VS Code /
Cursor extension, or the CLI via `pip install platformio`. PlatformIO will
download the ESP-IDF toolchain automatically on the first build.

Entry point is `app_main()` in `firmware/src/main.c` (not `main()`).

```bash
cd firmware
pio run                 # build
pio run -t upload       # flash
pio device monitor      # serial console at 115200
pio run -t menuconfig   # ESP-IDF sdkconfig editor (Wi-Fi, partitions, ...)
```

## Host (Python)

Requires Python 3.11+.

```bash
cd host
python -m venv .venv && source .venv/bin/activate
pip install -e .
python main.py
```
