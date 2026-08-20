################################################################################
# Automatically-generated file. Do not edit!
################################################################################

# Add inputs and outputs from these tool invocations to the build variables 
C_SRCS += \
../arduino/lib/Ethernet/utility/driver/phy.c \
../arduino/lib/Ethernet/utility/driver/r_ether.c \
../arduino/lib/Ethernet/utility/driver/t4_driver.c \
../arduino/lib/Ethernet/utility/driver/timer.c 

LST += \
phy.lst \
r_ether.lst \
t4_driver.lst \
timer.lst 

C_DEPS += \
./arduino/lib/Ethernet/utility/driver/phy.d \
./arduino/lib/Ethernet/utility/driver/r_ether.d \
./arduino/lib/Ethernet/utility/driver/t4_driver.d \
./arduino/lib/Ethernet/utility/driver/timer.d 

OBJS += \
./arduino/lib/Ethernet/utility/driver/phy.o \
./arduino/lib/Ethernet/utility/driver/r_ether.o \
./arduino/lib/Ethernet/utility/driver/t4_driver.o \
./arduino/lib/Ethernet/utility/driver/timer.o 

MAP += \
sakura_sketch.map 


# Each subdirectory must supply rules for building sources it contributes
arduino/lib/Ethernet/utility/driver/%.o: ../arduino/lib/Ethernet/utility/driver/%.c
	@echo 'Building file: $<'
	$(file > $@.in,-O2 -ffunction-sections -fdata-sections -fsigned-char -fno-function-cse -g2 -mcpu=rx600 -misa=v1 -mlittle-endian-data -std=gnu++11 -I"/Users/Koichi/Downloads/sakura_sketch" -I"/Users/Koichi/Downloads/sakura_sketch/arduino" -I"/Users/Koichi/Downloads/sakura_sketch/arduino/core" -I"/Users/Koichi/Downloads/sakura_sketch/arduino/rx63n" -I"/Users/Koichi/Downloads/sakura_sketch/arduino/lib/AdafruitGFX" -I"/Users/Koichi/Downloads/sakura_sketch/arduino/lib/ArduinoJson" -I"/Users/Koichi/Downloads/sakura_sketch/arduino/lib/postParser" -I"/Users/Koichi/Downloads/sakura_sketch/arduino/lib/PubSubClient" -I"/Users/Koichi/Downloads/sakura_sketch/arduino/lib/RTC" -I"/Users/Koichi/Downloads/sakura_sketch/arduino/lib/EEPROM" -I"/Users/Koichi/Downloads/sakura_sketch/arduino/lib/Ethernet" -I"/Users/Koichi/Downloads/sakura_sketch/arduino/lib/Ethernet/utility/driver" -I"/Users/Koichi/Downloads/sakura_sketch/arduino/lib/Ethernet/utility/r_config" -I"/Users/Koichi/Downloads/sakura_sketch/arduino/lib/Ethernet/utility/T4_src" -I"/Users/Koichi/Downloads/sakura_sketch/arduino/lib/Ethernet/utility/r_byteq_v1.30" -I"/Users/Koichi/Downloads/sakura_sketch/arduino/lib/Firmata" -I"/Users/Koichi/Downloads/sakura_sketch/arduino/lib/LiquidCrystal" -I"/Users/Koichi/Downloads/sakura_sketch/arduino/lib/SD" -I"/Users/Koichi/Downloads/sakura_sketch/arduino/lib/Servo" -I"/Users/Koichi/Downloads/sakura_sketch/arduino/lib/SoftwareSerial" -I"/Users/Koichi/Downloads/sakura_sketch/arduino/lib/SPI" -I"/Users/Koichi/Downloads/sakura_sketch/arduino/lib/Stepper" -I"/Users/Koichi/Downloads/sakura_sketch/arduino/lib/Wire" -I"/Users/Koichi/Downloads/sakura_sketch/arduino/lib/WavMp3p" -I"/Users/Koichi/Downloads/sakura_sketch/arduino/lib/WavMp3p/utility" -I"/Users/Koichi/Downloads/sakura_sketch/arduino/lib/WiFiEsp" -I"/Users/Koichi/Downloads/sakura_sketch/arduino/lib/WiFiEsp/utility" -I"/Users/Koichi/Downloads/sakura_sketch/arduino/lib/MsTimer2" -I"/Users/Koichi/toolchains/gcc-for-renesas-rx-macOS//lib/gcc/rx-elf//include" -I"/Users/Koichi/toolchains/gcc-for-renesas-rx-macOS//rx-elf/include" -DCPPAPP -DTESTING -DGRSAKURA -DARDUINO=100 -DCPPAPP -D__RX_LITTLE_ENDIAN__=1 -D__T4__ -MMD -MP -MF"$(@:%.o=%.d)" -MT"$@"  -c "$<" -o "$@")
	@rx-elf-gcc @"$@.in"

