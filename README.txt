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

  Build the project:
    docker run --rm -v "${PWD}:/project" -w /project/hello_world esp32c3-qemu idf.py build

  Run in QEMU (hello_world restarts every 10s; press Ctrl+] to stop/exit):
    docker run --rm -it -v "${PWD}:/project" -w /project/hello_world esp32c3-qemu idf.py qemu monitor

  Open an interactive bash shell inside the container:
    docker run --rm -it -v "${PWD}:/project" -w /project/hello_world esp32c3-qemu bash

Note: Building and QEMU emulation work directly from Windows PowerShell.
Flashing a physical ESP32 over USB (idf.py flash) from Docker on Windows
requires USB-over-IP passthrough (e.g., usbipd-win with WSL 2) since Docker
containers on Windows cannot access host COM ports directly.


3. Running from WSL (Ubuntu / Bash)
-----------------------------------
Open WSL and navigate to the project directory:

    cd /mnt/f/ARM_EXP/ESP32_Docker

  Check ESP-IDF version:
    docker run --rm -v "$(pwd):/project" -w /project/hello_world esp32c3-qemu idf.py --version

  Build the project:
    docker run --rm -v "$(pwd):/project" -w /project/hello_world esp32c3-qemu idf.py build

  Run in QEMU (hello_world restarts every 10s; press Ctrl+] to stop/exit):
    docker run --rm -it -v "$(pwd):/project" -w /project/hello_world esp32c3-qemu idf.py qemu monitor

  Open an interactive bash shell inside the container:
    docker run --rm -it -v "$(pwd):/project" -w /project/hello_world esp32c3-qemu bash

  If flashing a physical device attached via usbipd-win in WSL:
    docker run --rm -it --device=/dev/ttyACM0 -v "$(pwd):/project" -w /project/hello_world esp32c3-qemu idf.py -p /dev/ttyACM0 flash monitor
