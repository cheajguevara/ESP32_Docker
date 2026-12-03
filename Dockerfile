FROM espressif/idf:latest

# Install Espressif's pre-built RISC-V QEMU binary
RUN $IDF_PATH/tools/idf_tools.py install qemu-riscv32

ENTRYPOINT ["/bin/bash", "-c", "source /opt/esp/idf/export.sh && exec \"$@\"", "--"]
