# timer (ESP32-C3 100ms GPTimer + Queue Example)

An ESP-IDF C application for **ESP32-C3** that configures a 1 MHz General Purpose Timer (`gptimer`) with a 100 ms auto-reload alarm and prints interrupt counts from an ISR via a FreeRTOS queue.

## Project Structure

```text
timer/
├── CMakeLists.txt          # Top-level ESP-IDF project config
├── main/
│   ├── CMakeLists.txt      # Component registration (SRCS + PRIV_REQUIRES esp_driver_gptimer)
│   └── timer_main.c        # GPTimer ISR + queue consumer in app_main
└── README.md               # This file
```

## Build & Run (Windows PowerShell)

Run from the repository root (`F:\ARM_EXP\ESP32_Docker`):

1. **First-time target setup + build:**
   ```powershell
   docker run --rm -v "${PWD}:/project" -w /project/timer esp32c3-qemu bash -c "idf.py set-target esp32c3 && idf.py build"
   ```

2. **Rebuild after editing C files:**
   ```powershell
   docker run --rm -v "${PWD}:/project" -w /project/timer esp32c3-qemu idf.py build
   ```

3. **Run in QEMU** (press **`Ctrl+]`** to stop/exit the monitor):
   ```powershell
   docker run --rm -it -v "${PWD}:/project" -w /project/timer esp32c3-qemu idf.py qemu monitor
   ```

## Build & Run (WSL / Bash)

Run from `/mnt/f/ARM_EXP/ESP32_Docker`:

1. **First-time target setup + build:**
   ```bash
   docker run --rm -v "$(pwd):/project" -w /project/timer esp32c3-qemu bash -c "idf.py set-target esp32c3 && idf.py build"
   ```

2. **Rebuild after editing C files:**
   ```bash
   docker run --rm -v "$(pwd):/project" -w /project/timer esp32c3-qemu idf.py build
   ```

3. **Run in QEMU** (press **`Ctrl+]`** to stop/exit the monitor):
   ```bash
   docker run --rm -it -v "$(pwd):/project" -w /project/timer esp32c3-qemu idf.py qemu monitor
   ```
