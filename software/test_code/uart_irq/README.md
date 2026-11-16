# UART IRQ

This project introduces the ideas of UART Interrupts and running an Interrupt Service Routine (ISR). This project will trigger an interrupt when a UART byte is received, add the byte to a circular buffer and periodically read this buffer. 

This is in an effort to handle incoming GPS uart data without slowing down the rest of the program.

The hardware for this project has a GPS connection on UART0 pins 0 and 1.




## Compile the code
Make a build directory
```bash
mkdir build
cd build
```
Run Cmake
```bash
cmake ..
```
Then make
```bash
make -j4
```
## RP2040
Copy into the project the pico C SDK cmake file:
```bash
cp ~/pico-sdk/external/pico_sdk_import.cmake .
```

Make a build directory
```bash
mkdir build
cd build
```
Export your local path to the installed C SDK, replace `PATH-TO`.
```bash
export PICO_SDK_PATH=PATH-TO/pico-sdk
```
Run Cmake
```bash
cmake ..
```
Then make
```bash
make -j4
```

Put the RP2040 into boot mode and then upload with: replace `USERNAME`
```bash
cp PROJECT_NAME.uf2 /media/USERNAME/RPI-RP2/
```


## clang Formatter
Run:
```bash
clang-format -i FILENAME.c
```
