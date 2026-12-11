@echo off
setlocal

if not exist build mkdir build
arm-none-eabi-gcc -mcpu=cortex-m7 -mthumb -std=c99 -O0 -Wall -Wextra ^
    -ffreestanding -nostdlib -nostartfiles ^
    -ffunction-sections -fdata-sections -Wl,--gc-sections ^
    -T mcu/linker.ld mcu/startup.s mcu/main.c mcu/clock.c -o build/zonal_ecu.elf

exit /b %errorlevel%
