################################################################################
# Automatically-generated file. Do not edit!
################################################################################

# Add inputs and outputs from these tool invocations to the build variables 
CPP_SRCS += \
../framebuffer.cpp \
../main.cpp 

LINKER_SCRIPT += \
../linker_script.ld \
../linker_script_bin.ld 

LST += \
framebuffer.lst \
main.lst 

OBJS += \
./framebuffer.o \
./main.o 

MAP += \
sakura_sketch.map 

CPP_DEPS += \
./framebuffer.d \
./main.d 


# Each subdirectory must supply rules for building sources it contributes
%.o: ../%.cpp
	@echo 'Building file: $<'
	$(file > $@.in,-O2 -ffunction-sections -fdata-sections -fsigned-char -fno-function-cse -g2 -mcpu=rx600 -misa=v1 -mlittle-endian-data -std=gnu++11 -I"/Users/Koichi/dev/sakura-minecraft/platform/sakura" -I"/Users/Koichi/dev/sakura-minecraft/platform/sakura/arduino" -I"/Users/Koichi/dev/sakura-minecraft/platform/sakura/arduino/core" -I"/Users/Koichi/dev/sakura-minecraft/platform/sakura/arduino/rx63n" -I"/Users/Koichi/dev/sakura-minecraft/platform/sakura/arduino/lib/AdafruitGFX" -I"/Users/Koichi/dev/sakura-minecraft/platform/sakura/arduino/lib/ArduinoJson" -I"/Users/Koichi/dev/sakura-minecraft/platform/sakura/arduino/lib/postParser" -I"/Users/Koichi/dev/sakura-minecraft/platform/sakura/arduino/lib/PubSubClient" -I"/Users/Koichi/dev/sakura-minecraft/platform/sakura/arduino/lib/RTC" -I"/Users/Koichi/dev/sakura-minecraft/platform/sakura/arduino/lib/EEPROM" -I"/Users/Koichi/dev/sakura-minecraft/platform/sakura/arduino/lib/Ethernet" -I"/Users/Koichi/dev/sakura-minecraft/platform/sakura/arduino/lib/Ethernet/utility/driver" -I"/Users/Koichi/dev/sakura-minecraft/platform/sakura/arduino/lib/Ethernet/utility/r_config" -I"/Users/Koichi/dev/sakura-minecraft/platform/sakura/arduino/lib/Ethernet/utility/T4_src" -I"/Users/Koichi/dev/sakura-minecraft/platform/sakura/arduino/lib/Ethernet/utility/r_byteq_v1.30" -I"/Users/Koichi/dev/sakura-minecraft/platform/sakura/arduino/lib/Firmata" -I"/Users/Koichi/dev/sakura-minecraft/platform/sakura/arduino/lib/LiquidCrystal" -I"/Users/Koichi/dev/sakura-minecraft/platform/sakura/arduino/lib/SD" -I"/Users/Koichi/dev/sakura-minecraft/platform/sakura/arduino/lib/Servo" -I"/Users/Koichi/dev/sakura-minecraft/platform/sakura/arduino/lib/SoftwareSerial" -I"/Users/Koichi/dev/sakura-minecraft/platform/sakura/arduino/lib/SPI" -I"/Users/Koichi/dev/sakura-minecraft/platform/sakura/arduino/lib/Stepper" -I"/Users/Koichi/dev/sakura-minecraft/platform/sakura/arduino/lib/Wire" -I"/Users/Koichi/dev/sakura-minecraft/platform/sakura/arduino/lib/WavMp3p" -I"/Users/Koichi/dev/sakura-minecraft/platform/sakura/arduino/lib/WavMp3p/utility" -I"/Users/Koichi/dev/sakura-minecraft/platform/sakura/arduino/lib/WiFiEsp" -I"/Users/Koichi/dev/sakura-minecraft/platform/sakura/arduino/lib/WiFiEsp/utility" -I"/Users/Koichi/dev/sakura-minecraft/platform/sakura/arduino/lib/MsTimer2" -I"/Users/Koichi/toolchains/gcc-for-renesas-rx-macOS//lib/gcc/rx-elf//include" -I"/Users/Koichi/toolchains/gcc-for-renesas-rx-macOS//rx-elf/include" -DCPPAPP -DTESTING -DGRSAKURA -DARDUINO=100 -DCPPAPP -D__RX_LITTLE_ENDIAN__=1 -D__T4__ -MMD -MP -MF"$(@:%.o=%.d)" -MT"$@"  -c "$<" -o "$@")
	@rx-elf-gcc @"$@.in"

