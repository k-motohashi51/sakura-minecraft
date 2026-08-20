################################################################################
# Automatically-generated file. Do not edit!
################################################################################

# Add inputs and outputs from these tool invocations to the build variables 
CPP_SRCS += \
../arduino/rx63n/exception_handler.cpp \
../arduino/rx63n/hardware_setup.cpp 

S_UPPER_SRCS += \
../arduino/rx63n/reset_program.S 

C_SRCS += \
../arduino/rx63n/interrupt_handlers.c \
../arduino/rx63n/reboot.c \
../arduino/rx63n/util.c \
../arduino/rx63n/vector_table.c 

LST += \
exception_handler.lst \
hardware_setup.lst \
interrupt_handlers.lst \
reboot.lst \
reset_program.lst \
util.lst \
vector_table.lst 

C_DEPS += \
./arduino/rx63n/interrupt_handlers.d \
./arduino/rx63n/reboot.d \
./arduino/rx63n/util.d \
./arduino/rx63n/vector_table.d 

OBJS += \
./arduino/rx63n/exception_handler.o \
./arduino/rx63n/hardware_setup.o \
./arduino/rx63n/interrupt_handlers.o \
./arduino/rx63n/reboot.o \
./arduino/rx63n/reset_program.o \
./arduino/rx63n/util.o \
./arduino/rx63n/vector_table.o 

MAP += \
sakura_sketch.map 

S_UPPER_DEPS += \
./arduino/rx63n/reset_program.d 

CPP_DEPS += \
./arduino/rx63n/exception_handler.d \
./arduino/rx63n/hardware_setup.d 


# Each subdirectory must supply rules for building sources it contributes
arduino/rx63n/%.o: ../arduino/rx63n/%.cpp
	@echo 'Building file: $<'
	$(file > $@.in,-O2 -ffunction-sections -fdata-sections -fsigned-char -fno-function-cse -g2 -mcpu=rx600 -misa=v1 -mlittle-endian-data -std=gnu++11 -I"/Users/Koichi/dev/sakura-minecraft/platform/sakura" -I"/Users/Koichi/dev/sakura-minecraft/platform/sakura/arduino" -I"/Users/Koichi/dev/sakura-minecraft/platform/sakura/arduino/core" -I"/Users/Koichi/dev/sakura-minecraft/platform/sakura/arduino/rx63n" -I"/Users/Koichi/dev/sakura-minecraft/platform/sakura/arduino/lib/AdafruitGFX" -I"/Users/Koichi/dev/sakura-minecraft/platform/sakura/arduino/lib/ArduinoJson" -I"/Users/Koichi/dev/sakura-minecraft/platform/sakura/arduino/lib/postParser" -I"/Users/Koichi/dev/sakura-minecraft/platform/sakura/arduino/lib/PubSubClient" -I"/Users/Koichi/dev/sakura-minecraft/platform/sakura/arduino/lib/RTC" -I"/Users/Koichi/dev/sakura-minecraft/platform/sakura/arduino/lib/EEPROM" -I"/Users/Koichi/dev/sakura-minecraft/platform/sakura/arduino/lib/Ethernet" -I"/Users/Koichi/dev/sakura-minecraft/platform/sakura/arduino/lib/Ethernet/utility/driver" -I"/Users/Koichi/dev/sakura-minecraft/platform/sakura/arduino/lib/Ethernet/utility/r_config" -I"/Users/Koichi/dev/sakura-minecraft/platform/sakura/arduino/lib/Ethernet/utility/T4_src" -I"/Users/Koichi/dev/sakura-minecraft/platform/sakura/arduino/lib/Ethernet/utility/r_byteq_v1.30" -I"/Users/Koichi/dev/sakura-minecraft/platform/sakura/arduino/lib/Firmata" -I"/Users/Koichi/dev/sakura-minecraft/platform/sakura/arduino/lib/LiquidCrystal" -I"/Users/Koichi/dev/sakura-minecraft/platform/sakura/arduino/lib/SD" -I"/Users/Koichi/dev/sakura-minecraft/platform/sakura/arduino/lib/Servo" -I"/Users/Koichi/dev/sakura-minecraft/platform/sakura/arduino/lib/SoftwareSerial" -I"/Users/Koichi/dev/sakura-minecraft/platform/sakura/arduino/lib/SPI" -I"/Users/Koichi/dev/sakura-minecraft/platform/sakura/arduino/lib/Stepper" -I"/Users/Koichi/dev/sakura-minecraft/platform/sakura/arduino/lib/Wire" -I"/Users/Koichi/dev/sakura-minecraft/platform/sakura/arduino/lib/WavMp3p" -I"/Users/Koichi/dev/sakura-minecraft/platform/sakura/arduino/lib/WavMp3p/utility" -I"/Users/Koichi/dev/sakura-minecraft/platform/sakura/arduino/lib/WiFiEsp" -I"/Users/Koichi/dev/sakura-minecraft/platform/sakura/arduino/lib/WiFiEsp/utility" -I"/Users/Koichi/dev/sakura-minecraft/platform/sakura/arduino/lib/MsTimer2" -I"/Users/Koichi/toolchains/gcc-for-renesas-rx-macOS//lib/gcc/rx-elf//include" -I"/Users/Koichi/toolchains/gcc-for-renesas-rx-macOS//rx-elf/include" -DCPPAPP -DTESTING -DGRSAKURA -DARDUINO=100 -DCPPAPP -D__RX_LITTLE_ENDIAN__=1 -D__T4__ -MMD -MP -MF"$(@:%.o=%.d)" -MT"$@"  -c "$<" -o "$@")
	@rx-elf-gcc @"$@.in"
arduino/rx63n/%.o: ../arduino/rx63n/%.c
	@echo 'Building file: $<'
	$(file > $@.in,-O2 -ffunction-sections -fdata-sections -fsigned-char -fno-function-cse -g2 -mcpu=rx600 -misa=v1 -mlittle-endian-data -std=gnu++11 -I"/Users/Koichi/dev/sakura-minecraft/platform/sakura" -I"/Users/Koichi/dev/sakura-minecraft/platform/sakura/arduino" -I"/Users/Koichi/dev/sakura-minecraft/platform/sakura/arduino/core" -I"/Users/Koichi/dev/sakura-minecraft/platform/sakura/arduino/rx63n" -I"/Users/Koichi/dev/sakura-minecraft/platform/sakura/arduino/lib/AdafruitGFX" -I"/Users/Koichi/dev/sakura-minecraft/platform/sakura/arduino/lib/ArduinoJson" -I"/Users/Koichi/dev/sakura-minecraft/platform/sakura/arduino/lib/postParser" -I"/Users/Koichi/dev/sakura-minecraft/platform/sakura/arduino/lib/PubSubClient" -I"/Users/Koichi/dev/sakura-minecraft/platform/sakura/arduino/lib/RTC" -I"/Users/Koichi/dev/sakura-minecraft/platform/sakura/arduino/lib/EEPROM" -I"/Users/Koichi/dev/sakura-minecraft/platform/sakura/arduino/lib/Ethernet" -I"/Users/Koichi/dev/sakura-minecraft/platform/sakura/arduino/lib/Ethernet/utility/driver" -I"/Users/Koichi/dev/sakura-minecraft/platform/sakura/arduino/lib/Ethernet/utility/r_config" -I"/Users/Koichi/dev/sakura-minecraft/platform/sakura/arduino/lib/Ethernet/utility/T4_src" -I"/Users/Koichi/dev/sakura-minecraft/platform/sakura/arduino/lib/Ethernet/utility/r_byteq_v1.30" -I"/Users/Koichi/dev/sakura-minecraft/platform/sakura/arduino/lib/Firmata" -I"/Users/Koichi/dev/sakura-minecraft/platform/sakura/arduino/lib/LiquidCrystal" -I"/Users/Koichi/dev/sakura-minecraft/platform/sakura/arduino/lib/SD" -I"/Users/Koichi/dev/sakura-minecraft/platform/sakura/arduino/lib/Servo" -I"/Users/Koichi/dev/sakura-minecraft/platform/sakura/arduino/lib/SoftwareSerial" -I"/Users/Koichi/dev/sakura-minecraft/platform/sakura/arduino/lib/SPI" -I"/Users/Koichi/dev/sakura-minecraft/platform/sakura/arduino/lib/Stepper" -I"/Users/Koichi/dev/sakura-minecraft/platform/sakura/arduino/lib/Wire" -I"/Users/Koichi/dev/sakura-minecraft/platform/sakura/arduino/lib/WavMp3p" -I"/Users/Koichi/dev/sakura-minecraft/platform/sakura/arduino/lib/WavMp3p/utility" -I"/Users/Koichi/dev/sakura-minecraft/platform/sakura/arduino/lib/WiFiEsp" -I"/Users/Koichi/dev/sakura-minecraft/platform/sakura/arduino/lib/WiFiEsp/utility" -I"/Users/Koichi/dev/sakura-minecraft/platform/sakura/arduino/lib/MsTimer2" -I"/Users/Koichi/toolchains/gcc-for-renesas-rx-macOS//lib/gcc/rx-elf//include" -I"/Users/Koichi/toolchains/gcc-for-renesas-rx-macOS//rx-elf/include" -DCPPAPP -DTESTING -DGRSAKURA -DARDUINO=100 -DCPPAPP -D__RX_LITTLE_ENDIAN__=1 -D__T4__ -MMD -MP -MF"$(@:%.o=%.d)" -MT"$@"  -c "$<" -o "$@")
	@rx-elf-gcc @"$@.in"
arduino/rx63n/%.o: ../arduino/rx63n/%.S
	@echo 'Building file: $<'
	$(file > $@.in,-O2 -ffunction-sections -fdata-sections -fsigned-char -fno-function-cse -g2 -mcpu=rx600 -misa=v1 -mlittle-endian-data -x assembler-with-cpp -Wa,--gdwarf2 -DCPPAPP -MMD -MP -MF"$(@:%.o=%.d)" -MT"$@" -c "$<" -o "$@")
	@rx-elf-gcc @"$@.in"

