# my_app (ESP32-C3 Docker + QEMU Template)

A minimal ESP-IDF C application configured for **ESP32-C3** and tested with QEMU inside the `esp32c3-qemu` Docker image.

## Project Structure

```text
my_app/
├── CMakeLists.txt          # Top-level ESP-IDF project config
├── main/
│   ├── CMakeLists.txt      # Component registration (lists .c source files)
│   └── my_app_main.c       # Application entry point (app_main)
└── README.md               # This file
```

## Build & Run (Windows PowerShell)

Run from the repository root (`F:\ARM_EXP\ESP32_Docker`):

1. **First-time target setup + build** (only needed once per new project):
   ```powershell
   docker run --rm -v "${PWD}:/project" -w /project/my_app esp32c3-qemu bash -c "idf.py set-target esp32c3 && idf.py build"
   ```

2. **Rebuild after editing C files:**
   ```powershell
   docker run --rm -v "${PWD}:/project" -w /project/my_app esp32c3-qemu idf.py build
   ```

3. **Run in QEMU** (press **`Ctrl+]`** to stop/exit the monitor):
   ```powershell
   docker run --rm -it -v "${PWD}:/project" -w /project/my_app esp32c3-qemu idf.py qemu monitor
   ```

## Build & Run (WSL / Bash)

Run from `/mnt/f/ARM_EXP/ESP32_Docker`:

1. **First-time target setup + build:**
   ```bash
   docker run --rm -v "$(pwd):/project" -w /project/my_app esp32c3-qemu bash -c "idf.py set-target esp32c3 && idf.py build"
   ```

2. **Rebuild after editing C files:**
   ```bash
   docker run --rm -v "$(pwd):/project" -w /project/my_app esp32c3-qemu idf.py build
   ```

3. **Run in QEMU** (press **`Ctrl+]`** to stop/exit the monitor):
   ```bash
   docker run --rm -it -v "$(pwd):/project" -w /project/my_app esp32c3-qemu idf.py qemu monitor
   ```

## Adding More C Files & Driver Dependencies

If you add another source file (e.g. `main/helper.c`), add it to `SRCS` in `main/CMakeLists.txt`.

Because `MINIMAL_BUILD ON` is enabled in `CMakeLists.txt`, if your code includes extra ESP-IDF driver headers (such as `driver/gptimer.h` or `driver/gpio.h`), add their component names to `PRIV_REQUIRES`:

```cmake
idf_component_register(SRCS "my_app_main.c" "helper.c"
                       PRIV_REQUIRES esp_driver_gptimer esp_driver_gpio
                       INCLUDE_DIRS "")
```

## Creating Another New App

To create a new app (e.g. `new_app`) parallel to `hello_world` and `my_app`:

1. Copy `my_app/` (**excluding** `build/` and `sdkconfig`) to `new_app/`.
2. Update `project(new_app)` in `new_app/CMakeLists.txt`.
3. Update `SRCS` (and `PRIV_REQUIRES` if needed) in `new_app/main/CMakeLists.txt`.
4. Run the first-time `idf.py set-target esp32c3 && idf.py build` command with `-w /project/new_app`.
