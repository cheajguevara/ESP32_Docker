ESP32-C3 Docker + QEMU Setup
============================

1. Build the Docker Image
-------------------------
Run this once from the repository root (PowerShell or WSL):

    docker build -t esp32c3-qemu .


2. Running from Windows PowerShell
----------------------------------
Open PowerShell in this directory (F:\ARM_EXP\ESP32_Docker):

  Check ESP-IDF version:
    docker run --rm -v "${PWD}:/project" -w /project/hello_world esp32c3-qemu idf.py --version

  First-time target setup + build (for a new project, e.g. my_app or timer):
    docker run --rm -v "${PWD}:/project" -w /project/<project name> esp32c3-qemu bash -c "idf.py set-target esp32c3 && idf.py build"

  Rebuild the project (do not copy build/ or sdkconfig from another project;
  if you did, run idf.py fullclean first):
    docker run --rm -v "${PWD}:/project" -w /project/<project name> esp32c3-qemu idf.py build

  Check <project name>/main/CMakeLists.txt:
    - List your .c file(s) in SRCS.
    - Because MINIMAL_BUILD ON is set in CMakeLists.txt, any extra ESP-IDF
      driver headers you include must be listed in PRIV_REQUIRES.
      For example, timer_main.c includes driver/gptimer.h (from the
      esp_driver_gptimer component), so timer/main/CMakeLists.txt requires:
        PRIV_REQUIRES esp_driver_gptimer

  Run in QEMU (hello_world restarts every 10s; press Ctrl+] to stop/exit):
    docker run --rm -it -v "${PWD}:/project" -w /project/<project name> esp32c3-qemu idf.py qemu monitor

  Open an interactive bash shell inside the container:
    docker run --rm -it -v "${PWD}:/project" -w /project/<project name> esp32c3-qemu bash

Note: Building and QEMU emulation work directly from Windows PowerShell.
Flashing a physical ESP32 over USB (idf.py flash) from Docker on Windows
requires USB-over-IP passthrough (e.g., usbipd-win with WSL 2) since Docker
containers on Windows cannot access host COM ports directly.


3. Running from WSL (Ubuntu / Bash)
-----------------------------------
Open WSL and navigate to the project directory:

    cd /mnt/f/ARM_EXP/ESP32_Docker

  Check ESP-IDF version:
    docker run --rm -v "$(pwd):/project" -w /project/<project name> esp32c3-qemu idf.py --version

  First-time target setup + build (for a new project):
    docker run --rm -v "$(pwd):/project" -w /project/<project name> esp32c3-qemu bash -c "idf.py set-target esp32c3 && idf.py build"

  Rebuild the project:
    docker run --rm -v "$(pwd):/project" -w /project/<project name> esp32c3-qemu idf.py build

  Run in QEMU (hello_world restarts every 10s; press Ctrl+] to stop/exit):
    docker run --rm -it -v "$(pwd):/project" -w /project/<project name> esp32c3-qemu idf.py qemu monitor

  Open an interactive bash shell inside the container:
    docker run --rm -it -v "$(pwd):/project" -w /project/<project name> esp32c3-qemu bash

  If flashing a physical device attached via usbipd-win in WSL:
    docker run --rm -it --device=/dev/ttyACM0 -v "$(pwd):/project" -w /project/<project name> esp32c3-qemu idf.py -p /dev/ttyACM0 flash monitor
