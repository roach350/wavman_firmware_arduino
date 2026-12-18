# WAVMAN Arduino Firmware
This repo contains Arduino based firmware for the WAVMAN PCM audio player.

## Overview
This firmware supports all core hardware features of WAVMAN and is much more functional than the bare metal `wavman_firmware` code.

## Flashing
You must first install a UF2 bootloader via the Serial Wire Debug interface.<br>
This firmware is based around the Arduino Zero core and provides modified `boards.txt`, `variants.cpp` and `variants.h` files necessary for the custom WAVMAN hardware. You will have to instal these files in their respective directories so hopefully you don't have an actual Arduino Zero. A more streamlined installation process will become avaliable sometime in the future.

### In the Arduino IDE
- Load the `wavman.ino`
- Click `Sketch` > `Export Compiled Binary`
- Find the `wavman.ino.bin` and flash it with `uf2conv.py`



## Useful References
- https://forum.arduino.cc/t/how-to-write-programs-for-a-custom-samd21-board-using-arduino-ide/914110/9
