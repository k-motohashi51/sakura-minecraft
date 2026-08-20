################################################################################
# Automatically-generated file. Do not edit!
################################################################################

# Add inputs and outputs from these tool invocations to the build variables 
C_SRCS += \
../arduino/lib/Ethernet/utility/T4_src/T4_Version.c \
../arduino/lib/Ethernet/utility/T4_src/config_tcpudp.c \
../arduino/lib/Ethernet/utility/T4_src/ether.c \
../arduino/lib/Ethernet/utility/T4_src/ip.c \
../arduino/lib/Ethernet/utility/T4_src/r_dhcp_client.c \
../arduino/lib/Ethernet/utility/T4_src/r_dns_client.c \
../arduino/lib/Ethernet/utility/T4_src/tcp.c \
../arduino/lib/Ethernet/utility/T4_src/tcp_api.c \
../arduino/lib/Ethernet/utility/T4_src/udp.c 

LST += \
T4_Version.lst \
config_tcpudp.lst \
ether.lst \
ip.lst \
r_dhcp_client.lst \
r_dns_client.lst \
tcp.lst \
tcp_api.lst \
udp.lst 

C_DEPS += \
./arduino/lib/Ethernet/utility/T4_src/T4_Version.d \
./arduino/lib/Ethernet/utility/T4_src/config_tcpudp.d \
./arduino/lib/Ethernet/utility/T4_src/ether.d \
./arduino/lib/Ethernet/utility/T4_src/ip.d \
./arduino/lib/Ethernet/utility/T4_src/r_dhcp_client.d \
./arduino/lib/Ethernet/utility/T4_src/r_dns_client.d \
./arduino/lib/Ethernet/utility/T4_src/tcp.d \
./arduino/lib/Ethernet/utility/T4_src/tcp_api.d \
./arduino/lib/Ethernet/utility/T4_src/udp.d 

OBJS += \
./arduino/lib/Ethernet/utility/T4_src/T4_Version.o \
./arduino/lib/Ethernet/utility/T4_src/config_tcpudp.o \
./arduino/lib/Ethernet/utility/T4_src/ether.o \
./arduino/lib/Ethernet/utility/T4_src/ip.o \
./arduino/lib/Ethernet/utility/T4_src/r_dhcp_client.o \
./arduino/lib/Ethernet/utility/T4_src/r_dns_client.o \
./arduino/lib/Ethernet/utility/T4_src/tcp.o \
./arduino/lib/Ethernet/utility/T4_src/tcp_api.o \
./arduino/lib/Ethernet/utility/T4_src/udp.o 

MAP += \
sakura_sketch.map 


# Each subdirectory must supply rules for building sources it contributes
arduino/lib/Ethernet/utility/T4_src/%.o: ../arduino/lib/Ethernet/utility/T4_src/%.c
	@echo 'Building file: $<'
	$(file > $@.in,-O2 -ffunction-sections -fdata-sections -fsigned-char -fno-function-cse -g2 -mcpu=rx600 -misa=v1 -mlittle-endian-data -std=gnu++11 -I"/Users/Koichi/Downloads/sakura_sketch" -I"/Users/Koichi/Downloads/sakura_sketch/arduino" -I"/Users/Koichi/Downloads/sakura_sketch/arduino/core" -I"/Users/Koichi/Downloads/sakura_sketch/arduino/rx63n" -I"/Users/Koichi/Downloads/sakura_sketch/arduino/lib/AdafruitGFX" -I"/Users/Koichi/Downloads/sakura_sketch/arduino/lib/ArduinoJson" -I"/Users/Koichi/Downloads/sakura_sketch/arduino/lib/postParser" -I"/Users/Koichi/Downloads/sakura_sketch/arduino/lib/PubSubClient" -I"/Users/Koichi/Downloads/sakura_sketch/arduino/lib/RTC" -I"/Users/Koichi/Downloads/sakura_sketch/arduino/lib/EEPROM" -I"/Users/Koichi/Downloads/sakura_sketch/arduino/lib/Ethernet" -I"/Users/Koichi/Downloads/sakura_sketch/arduino/lib/Ethernet/utility/driver" -I"/Users/Koichi/Downloads/sakura_sketch/arduino/lib/Ethernet/utility/r_config" -I"/Users/Koichi/Downloads/sakura_sketch/arduino/lib/Ethernet/utility/T4_src" -I"/Users/Koichi/Downloads/sakura_sketch/arduino/lib/Ethernet/utility/r_byteq_v1.30" -I"/Users/Koichi/Downloads/sakura_sketch/arduino/lib/Firmata" -I"/Users/Koichi/Downloads/sakura_sketch/arduino/lib/LiquidCrystal" -I"/Users/Koichi/Downloads/sakura_sketch/arduino/lib/SD" -I"/Users/Koichi/Downloads/sakura_sketch/arduino/lib/Servo" -I"/Users/Koichi/Downloads/sakura_sketch/arduino/lib/SoftwareSerial" -I"/Users/Koichi/Downloads/sakura_sketch/arduino/lib/SPI" -I"/Users/Koichi/Downloads/sakura_sketch/arduino/lib/Stepper" -I"/Users/Koichi/Downloads/sakura_sketch/arduino/lib/Wire" -I"/Users/Koichi/Downloads/sakura_sketch/arduino/lib/WavMp3p" -I"/Users/Koichi/Downloads/sakura_sketch/arduino/lib/WavMp3p/utility" -I"/Users/Koichi/Downloads/sakura_sketch/arduino/lib/WiFiEsp" -I"/Users/Koichi/Downloads/sakura_sketch/arduino/lib/WiFiEsp/utility" -I"/Users/Koichi/Downloads/sakura_sketch/arduino/lib/MsTimer2" -I"/Users/Koichi/toolchains/gcc-for-renesas-rx-macOS//lib/gcc/rx-elf//include" -I"/Users/Koichi/toolchains/gcc-for-renesas-rx-macOS//rx-elf/include" -DCPPAPP -DTESTING -DGRSAKURA -DARDUINO=100 -DCPPAPP -D__RX_LITTLE_ENDIAN__=1 -D__T4__ -MMD -MP -MF"$(@:%.o=%.d)" -MT"$@"  -c "$<" -o "$@")
	@rx-elf-gcc @"$@.in"

