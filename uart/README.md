# uart (ESP32-C3 UART0 Echo Example)

An ESP-IDF C application for **ESP32-C3** that configures `UART_NUM_0` at 115200 baud (`8N1`) using `driver/uart.h` and echoes any typed characters in QEMU or over a serial monitor.

## Project Structure

```text
uart/
├── CMakeLists.txt          # Top-level ESP-IDF project config
├── main/
│   ├── CMakeLists.txt      # Component registration (SRCS + PRIV_REQUIRES esp_driver_uart)
│   └── uart_main.c         # UART0 driver setup and echo loop in app_main
└── README.md               # This file
```

## Build & Run (Windows PowerShell)

Run from the repository root (`F:\ARM_EXP\ESP32_Docker`):

1. **First-time target setup + build:**
   ```powershell
   docker run --rm -v "${PWD}:/project" -w /project/uart esp32c3-qemu bash -c "idf.py set-target esp32c3 && idf.py build"
   ```

2. **Rebuild after editing C files:**
   ```powershell
   docker run --rm -v "${PWD}:/project" -w /project/uart esp32c3-qemu idf.py build
   ```

3. **Run in QEMU** (type characters to test echo; press **`Ctrl+]`** to stop/exit):
   ```powershell
   docker run --rm -it -v "${PWD}:/project" -w /project/uart esp32c3-qemu idf.py qemu monitor
   ```

## Build & Run (WSL / Bash)

Run from `/mnt/f/ARM_EXP/ESP32_Docker`:

1. **First-time target setup + build:**
   ```bash
   docker run --rm -v "$(pwd):/project" -w /project/uart esp32c3-qemu bash -c "idf.py set-target esp32c3 && idf.py build"
   ```

2. **Rebuild after editing C files:**
   ```bash
   docker run --rm -v "$(pwd):/project" -w /project/uart esp32c3-qemu idf.py build
   ```

3. **Run in QEMU** (type characters to test echo; press **`Ctrl+]`** to stop/exit):
   ```bash
   docker run --rm -it -v "$(pwd):/project" -w /project/uart esp32c3-qemu idf.py qemu monitor
   ```

## Monitor Shortcuts & VS Code Terminal Note

- **`Ctrl+]`** quits `esp-idf-monitor` and stops QEMU (works directly in VS Code's integrated terminal).
- **`Ctrl+T`** is a prefix key in `esp-idf-monitor` (e.g., `Ctrl+T` then `Ctrl+H` for help), so pressing `Ctrl+T` alone prints nothing. In **VS Code's integrated terminal**, `Ctrl+T` is intercepted by VS Code unless `"terminal.integrated.sendKeybindingsToShell": true` is enabled in VS Code settings.
