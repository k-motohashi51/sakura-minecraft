################################################################################
# Automatically-generated file. Do not edit!
################################################################################

# Add inputs and outputs from these tool invocations to the build variables 
CPP_SRCS += \
../arduino/core/HardwareSerial.cpp \
../arduino/core/IPAddress.cpp \
../arduino/core/Print.cpp \
../arduino/core/Stream.cpp \
../arduino/core/Tone.cpp \
../arduino/core/WMath.cpp \
../arduino/core/WString.cpp \
../arduino/core/main.cpp \
../arduino/core/new.cpp \
../arduino/core/utilities.cpp 

C_SRCS += \
../arduino/core/WInterrupts.c \
../arduino/core/hooks.c \
../arduino/core/usb_cdc.c \
../arduino/core/usb_core.c \
../arduino/core/usb_hal.c \
../arduino/core/usbdescriptors.c \
../arduino/core/wiring.c \
../arduino/core/wiring_analog.c \
../arduino/core/wiring_digital.c \
../arduino/core/wiring_pulse.c \
../arduino/core/wiring_shift.c 

LST += \
HardwareSerial.lst \
IPAddress.lst \
Print.lst \
Stream.lst \
Tone.lst \
WInterrupts.lst \
WMath.lst \
WString.lst \
hooks.lst \
main.lst \
new.lst \
usb_cdc.lst \
usb_core.lst \
usb_hal.lst \
usbdescriptors.lst \
utilities.lst \
wiring.lst \
wiring_analog.lst \
wiring_digital.lst \
wiring_pulse.lst \
wiring_shift.lst 

C_DEPS += \
./arduino/core/WInterrupts.d \
./arduino/core/hooks.d \
./arduino/core/usb_cdc.d \
./arduino/core/usb_core.d \
./arduino/core/usb_hal.d \
./arduino/core/usbdescriptors.d \
./arduino/core/wiring.d \
./arduino/core/wiring_analog.d \
./arduino/core/wiring_digital.d \
./arduino/core/wiring_pulse.d \
./arduino/core/wiring_shift.d 

OBJS += \
./arduino/core/HardwareSerial.o \
./arduino/core/IPAddress.o \
./arduino/core/Print.o \
./arduino/core/Stream.o \
./arduino/core/Tone.o \
./arduino/core/WInterrupts.o \
./arduino/core/WMath.o \
./arduino/core/WString.o \
./arduino/core/hooks.o \
./arduino/core/main.o \
./arduino/core/new.o \
./arduino/core/usb_cdc.o \
./arduino/core/usb_core.o \
./arduino/core/usb_hal.o \
./arduino/core/usbdescriptors.o \
./arduino/core/utilities.o \
./arduino/core/wiring.o \
./arduino/core/wiring_analog.o \
./arduino/core/wiring_digital.o \
./arduino/core/wiring_pulse.o \
./arduino/core/wiring_shift.o 

MAP += \
sakura_sketch.map 

CPP_DEPS += \
./arduino/core/HardwareSerial.d \
./arduino/core/IPAddress.d \
./arduino/core/Print.d \
./arduino/core/Stream.d \
./arduino/core/Tone.d \
./arduino/core/WMath.d \
./arduino/core/WString.d \
./arduino/core/main.d \
./arduino/core/new.d \
./arduino/core/utilities.d 


# Each subdirectory must supply rules for building sources it contributes
arduino/core/%.o: ../arduino/core/%.cpp
	@echo 'Building file: $<'
	$(file > $@.in,-O2 -ffunction-sections -fdata-sections -fsigned-char -fno-function-cse -g2 -mcpu=rx600 -misa=v1 -mlittle-endian-data -std=gnu++11 -I"/Users/Koichi/dev/sakura-minecraft/platform/sakura" -I"/Users/Koichi/dev/sakura-minecraft/platform/sakura/arduino" -I"/Users/Koichi/dev/sakura-minecraft/platform/sakura/arduino/core" -I"/Users/Koichi/dev/sakura-minecraft/platform/sakura/arduino/rx63n" -I"/Users/Koichi/dev/sakura-minecraft/platform/sakura/arduino/lib/AdafruitGFX" -I"/Users/Koichi/dev/sakura-minecraft/platform/sakura/arduino/lib/ArduinoJson" -I"/Users/Koichi/dev/sakura-minecraft/platform/sakura/arduino/lib/postParser" -I"/Users/Koichi/dev/sakura-minecraft/platform/sakura/arduino/lib/PubSubClient" -I"/Users/Koichi/dev/sakura-minecraft/platform/sakura/arduino/lib/RTC" -I"/Users/Koichi/dev/sakura-minecraft/platform/sakura/arduino/lib/EEPROM" -I"/Users/Koichi/dev/sakura-minecraft/platform/sakura/arduino/lib/Ethernet" -I"/Users/Koichi/dev/sakura-minecraft/platform/sakura/arduino/lib/Ethernet/utility/driver" -I"/Users/Koichi/dev/sakura-minecraft/platform/sakura/arduino/lib/Ethernet/utility/r_config" -I"/Users/Koichi/dev/sakura-minecraft/platform/sakura/arduino/lib/Ethernet/utility/T4_src" -I"/Users/Koichi/dev/sakura-minecraft/platform/sakura/arduino/lib/Ethernet/utility/r_byteq_v1.30" -I"/Users/Koichi/dev/sakura-minecraft/platform/sakura/arduino/lib/Firmata" -I"/Users/Koichi/dev/sakura-minecraft/platform/sakura/arduino/lib/LiquidCrystal" -I"/Users/Koichi/dev/sakura-minecraft/platform/sakura/arduino/lib/SD" -I"/Users/Koichi/dev/sakura-minecraft/platform/sakura/arduino/lib/Servo" -I"/Users/Koichi/dev/sakura-minecraft/platform/sakura/arduino/lib/SoftwareSerial" -I"/Users/Koichi/dev/sakura-minecraft/platform/sakura/arduino/lib/SPI" -I"/Users/Koichi/dev/sakura-minecraft/platform/sakura/arduino/lib/Stepper" -I"/Users/Koichi/dev/sakura-minecraft/platform/sakura/arduino/lib/Wire" -I"/Users/Koichi/dev/sakura-minecraft/platform/sakura/arduino/lib/WavMp3p" -I"/Users/Koichi/dev/sakura-minecraft/platform/sakura/arduino/lib/WavMp3p/utility" -I"/Users/Koichi/dev/sakura-minecraft/platform/sakura/arduino/lib/WiFiEsp" -I"/Users/Koichi/dev/sakura-minecraft/platform/sakura/arduino/lib/WiFiEsp/utility" -I"/Users/Koichi/dev/sakura-minecraft/platform/sakura/arduino/lib/MsTimer2" -I"/Users/Koichi/toolchains/gcc-for-renesas-rx-macOS//lib/gcc/rx-elf//include" -I"/Users/Koichi/toolchains/gcc-for-renesas-rx-macOS//rx-elf/include" -DCPPAPP -DTESTING -DGRSAKURA -DARDUINO=100 -DCPPAPP -D__RX_LITTLE_ENDIAN__=1 -D__T4__ -MMD -MP -MF"$(@:%.o=%.d)" -MT"$@"  -c "$<" -o "$@")
	@rx-elf-gcc @"$@.in"
arduino/core/%.o: ../arduino/core/%.c
	@echo 'Building file: $<'
	$(file > $@.in,-O2 -ffunction-sections -fdata-sections -fsigned-char -fno-function-cse -g2 -mcpu=rx600 -misa=v1 -mlittle-endian-data -std=gnu++11 -I"/Users/Koichi/dev/sakura-minecraft/platform/sakura" -I"/Users/Koichi/dev/sakura-minecraft/platform/sakura/arduino" -I"/Users/Koichi/dev/sakura-minecraft/platform/sakura/arduino/core" -I"/Users/Koichi/dev/sakura-minecraft/platform/sakura/arduino/rx63n" -I"/Users/Koichi/dev/sakura-minecraft/platform/sakura/arduino/lib/AdafruitGFX" -I"/Users/Koichi/dev/sakura-minecraft/platform/sakura/arduino/lib/ArduinoJson" -I"/Users/Koichi/dev/sakura-minecraft/platform/sakura/arduino/lib/postParser" -I"/Users/Koichi/dev/sakura-minecraft/platform/sakura/arduino/lib/PubSubClient" -I"/Users/Koichi/dev/sakura-minecraft/platform/sakura/arduino/lib/RTC" -I"/Users/Koichi/dev/sakura-minecraft/platform/sakura/arduino/lib/EEPROM" -I"/Users/Koichi/dev/sakura-minecraft/platform/sakura/arduino/lib/Ethernet" -I"/Users/Koichi/dev/sakura-minecraft/platform/sakura/arduino/lib/Ethernet/utility/driver" -I"/Users/Koichi/dev/sakura-minecraft/platform/sakura/arduino/lib/Ethernet/utility/r_config" -I"/Users/Koichi/dev/sakura-minecraft/platform/sakura/arduino/lib/Ethernet/utility/T4_src" -I"/Users/Koichi/dev/sakura-minecraft/platform/sakura/arduino/lib/Ethernet/utility/r_byteq_v1.30" -I"/Users/Koichi/dev/sakura-minecraft/platform/sakura/arduino/lib/Firmata" -I"/Users/Koichi/dev/sakura-minecraft/platform/sakura/arduino/lib/LiquidCrystal" -I"/Users/Koichi/dev/sakura-minecraft/platform/sakura/arduino/lib/SD" -I"/Users/Koichi/dev/sakura-minecraft/platform/sakura/arduino/lib/Servo" -I"/Users/Koichi/dev/sakura-minecraft/platform/sakura/arduino/lib/SoftwareSerial" -I"/Users/Koichi/dev/sakura-minecraft/platform/sakura/arduino/lib/SPI" -I"/Users/Koichi/dev/sakura-minecraft/platform/sakura/arduino/lib/Stepper" -I"/Users/Koichi/dev/sakura-minecraft/platform/sakura/arduino/lib/Wire" -I"/Users/Koichi/dev/sakura-minecraft/platform/sakura/arduino/lib/WavMp3p" -I"/Users/Koichi/dev/sakura-minecraft/platform/sakura/arduino/lib/WavMp3p/utility" -I"/Users/Koichi/dev/sakura-minecraft/platform/sakura/arduino/lib/WiFiEsp" -I"/Users/Koichi/dev/sakura-minecraft/platform/sakura/arduino/lib/WiFiEsp/utility" -I"/Users/Koichi/dev/sakura-minecraft/platform/sakura/arduino/lib/MsTimer2" -I"/Users/Koichi/toolchains/gcc-for-renesas-rx-macOS//lib/gcc/rx-elf//include" -I"/Users/Koichi/toolchains/gcc-for-renesas-rx-macOS//rx-elf/include" -DCPPAPP -DTESTING -DGRSAKURA -DARDUINO=100 -DCPPAPP -D__RX_LITTLE_ENDIAN__=1 -D__T4__ -MMD -MP -MF"$(@:%.o=%.d)" -MT"$@"  -c "$<" -o "$@")
	@rx-elf-gcc @"$@.in"

