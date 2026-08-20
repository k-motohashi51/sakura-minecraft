################################################################################
# Automatically-generated file. Do not edit!
################################################################################

# Add inputs and outputs from these tool invocations to the build variables 
CPP_SRCS += \
../arduino/lib/WavMp3p/utility/wavmp3p_play.cpp 

C_SRCS += \
../arduino/lib/WavMp3p/utility/bit.c \
../arduino/lib/WavMp3p/utility/decoder.c \
../arduino/lib/WavMp3p/utility/fixed.c \
../arduino/lib/WavMp3p/utility/frame.c \
../arduino/lib/WavMp3p/utility/huffman.c \
../arduino/lib/WavMp3p/utility/layer12.c \
../arduino/lib/WavMp3p/utility/layer3.c \
../arduino/lib/WavMp3p/utility/minimad.c \
../arduino/lib/WavMp3p/utility/stream.c \
../arduino/lib/WavMp3p/utility/synth.c \
../arduino/lib/WavMp3p/utility/timer.c \
../arduino/lib/WavMp3p/utility/version.c \
../arduino/lib/WavMp3p/utility/wavmp3p_audio.c \
../arduino/lib/WavMp3p/utility/wavmp3p_ctrl.c \
../arduino/lib/WavMp3p/utility/wavmp3p_dma.c \
../arduino/lib/WavMp3p/utility/wavmp3p_gpio.c \
../arduino/lib/WavMp3p/utility/wavmp3p_icu.c \
../arduino/lib/WavMp3p/utility/wavmp3p_init.c \
../arduino/lib/WavMp3p/utility/wavmp3p_play_mp3.c \
../arduino/lib/WavMp3p/utility/wavmp3p_play_wav.c \
../arduino/lib/WavMp3p/utility/wavmp3p_pwm.c 

LST += \
bit.lst \
decoder.lst \
fixed.lst \
frame.lst \
huffman.lst \
layer12.lst \
layer3.lst \
minimad.lst \
stream.lst \
synth.lst \
timer.lst \
version.lst \
wavmp3p_audio.lst \
wavmp3p_ctrl.lst \
wavmp3p_dma.lst \
wavmp3p_gpio.lst \
wavmp3p_icu.lst \
wavmp3p_init.lst \
wavmp3p_play.lst \
wavmp3p_play_mp3.lst \
wavmp3p_play_wav.lst \
wavmp3p_pwm.lst 

C_DEPS += \
./arduino/lib/WavMp3p/utility/bit.d \
./arduino/lib/WavMp3p/utility/decoder.d \
./arduino/lib/WavMp3p/utility/fixed.d \
./arduino/lib/WavMp3p/utility/frame.d \
./arduino/lib/WavMp3p/utility/huffman.d \
./arduino/lib/WavMp3p/utility/layer12.d \
./arduino/lib/WavMp3p/utility/layer3.d \
./arduino/lib/WavMp3p/utility/minimad.d \
./arduino/lib/WavMp3p/utility/stream.d \
./arduino/lib/WavMp3p/utility/synth.d \
./arduino/lib/WavMp3p/utility/timer.d \
./arduino/lib/WavMp3p/utility/version.d \
./arduino/lib/WavMp3p/utility/wavmp3p_audio.d \
./arduino/lib/WavMp3p/utility/wavmp3p_ctrl.d \
./arduino/lib/WavMp3p/utility/wavmp3p_dma.d \
./arduino/lib/WavMp3p/utility/wavmp3p_gpio.d \
./arduino/lib/WavMp3p/utility/wavmp3p_icu.d \
./arduino/lib/WavMp3p/utility/wavmp3p_init.d \
./arduino/lib/WavMp3p/utility/wavmp3p_play_mp3.d \
./arduino/lib/WavMp3p/utility/wavmp3p_play_wav.d \
./arduino/lib/WavMp3p/utility/wavmp3p_pwm.d 

OBJS += \
./arduino/lib/WavMp3p/utility/bit.o \
./arduino/lib/WavMp3p/utility/decoder.o \
./arduino/lib/WavMp3p/utility/fixed.o \
./arduino/lib/WavMp3p/utility/frame.o \
./arduino/lib/WavMp3p/utility/huffman.o \
./arduino/lib/WavMp3p/utility/layer12.o \
./arduino/lib/WavMp3p/utility/layer3.o \
./arduino/lib/WavMp3p/utility/minimad.o \
./arduino/lib/WavMp3p/utility/stream.o \
./arduino/lib/WavMp3p/utility/synth.o \
./arduino/lib/WavMp3p/utility/timer.o \
./arduino/lib/WavMp3p/utility/version.o \
./arduino/lib/WavMp3p/utility/wavmp3p_audio.o \
./arduino/lib/WavMp3p/utility/wavmp3p_ctrl.o \
./arduino/lib/WavMp3p/utility/wavmp3p_dma.o \
./arduino/lib/WavMp3p/utility/wavmp3p_gpio.o \
./arduino/lib/WavMp3p/utility/wavmp3p_icu.o \
./arduino/lib/WavMp3p/utility/wavmp3p_init.o \
./arduino/lib/WavMp3p/utility/wavmp3p_play.o \
./arduino/lib/WavMp3p/utility/wavmp3p_play_mp3.o \
./arduino/lib/WavMp3p/utility/wavmp3p_play_wav.o \
./arduino/lib/WavMp3p/utility/wavmp3p_pwm.o 

MAP += \
sakura_sketch.map 

CPP_DEPS += \
./arduino/lib/WavMp3p/utility/wavmp3p_play.d 


# Each subdirectory must supply rules for building sources it contributes
arduino/lib/WavMp3p/utility/%.o: ../arduino/lib/WavMp3p/utility/%.c
	@echo 'Building file: $<'
	$(file > $@.in,-O2 -ffunction-sections -fdata-sections -fsigned-char -fno-function-cse -g2 -mcpu=rx600 -misa=v1 -mlittle-endian-data -std=gnu++11 -I"/Users/Koichi/Downloads/sakura_sketch" -I"/Users/Koichi/Downloads/sakura_sketch/arduino" -I"/Users/Koichi/Downloads/sakura_sketch/arduino/core" -I"/Users/Koichi/Downloads/sakura_sketch/arduino/rx63n" -I"/Users/Koichi/Downloads/sakura_sketch/arduino/lib/AdafruitGFX" -I"/Users/Koichi/Downloads/sakura_sketch/arduino/lib/ArduinoJson" -I"/Users/Koichi/Downloads/sakura_sketch/arduino/lib/postParser" -I"/Users/Koichi/Downloads/sakura_sketch/arduino/lib/PubSubClient" -I"/Users/Koichi/Downloads/sakura_sketch/arduino/lib/RTC" -I"/Users/Koichi/Downloads/sakura_sketch/arduino/lib/EEPROM" -I"/Users/Koichi/Downloads/sakura_sketch/arduino/lib/Ethernet" -I"/Users/Koichi/Downloads/sakura_sketch/arduino/lib/Ethernet/utility/driver" -I"/Users/Koichi/Downloads/sakura_sketch/arduino/lib/Ethernet/utility/r_config" -I"/Users/Koichi/Downloads/sakura_sketch/arduino/lib/Ethernet/utility/T4_src" -I"/Users/Koichi/Downloads/sakura_sketch/arduino/lib/Ethernet/utility/r_byteq_v1.30" -I"/Users/Koichi/Downloads/sakura_sketch/arduino/lib/Firmata" -I"/Users/Koichi/Downloads/sakura_sketch/arduino/lib/LiquidCrystal" -I"/Users/Koichi/Downloads/sakura_sketch/arduino/lib/SD" -I"/Users/Koichi/Downloads/sakura_sketch/arduino/lib/Servo" -I"/Users/Koichi/Downloads/sakura_sketch/arduino/lib/SoftwareSerial" -I"/Users/Koichi/Downloads/sakura_sketch/arduino/lib/SPI" -I"/Users/Koichi/Downloads/sakura_sketch/arduino/lib/Stepper" -I"/Users/Koichi/Downloads/sakura_sketch/arduino/lib/Wire" -I"/Users/Koichi/Downloads/sakura_sketch/arduino/lib/WavMp3p" -I"/Users/Koichi/Downloads/sakura_sketch/arduino/lib/WavMp3p/utility" -I"/Users/Koichi/Downloads/sakura_sketch/arduino/lib/WiFiEsp" -I"/Users/Koichi/Downloads/sakura_sketch/arduino/lib/WiFiEsp/utility" -I"/Users/Koichi/Downloads/sakura_sketch/arduino/lib/MsTimer2" -I"/Users/Koichi/toolchains/gcc-for-renesas-rx-macOS//lib/gcc/rx-elf//include" -I"/Users/Koichi/toolchains/gcc-for-renesas-rx-macOS//rx-elf/include" -DCPPAPP -DTESTING -DGRSAKURA -DARDUINO=100 -DCPPAPP -D__RX_LITTLE_ENDIAN__=1 -D__T4__ -MMD -MP -MF"$(@:%.o=%.d)" -MT"$@"  -c "$<" -o "$@")
	@rx-elf-gcc @"$@.in"
arduino/lib/WavMp3p/utility/%.o: ../arduino/lib/WavMp3p/utility/%.cpp
	@echo 'Building file: $<'
	$(file > $@.in,-O2 -ffunction-sections -fdata-sections -fsigned-char -fno-function-cse -g2 -mcpu=rx600 -misa=v1 -mlittle-endian-data -std=gnu++11 -I"/Users/Koichi/Downloads/sakura_sketch" -I"/Users/Koichi/Downloads/sakura_sketch/arduino" -I"/Users/Koichi/Downloads/sakura_sketch/arduino/core" -I"/Users/Koichi/Downloads/sakura_sketch/arduino/rx63n" -I"/Users/Koichi/Downloads/sakura_sketch/arduino/lib/AdafruitGFX" -I"/Users/Koichi/Downloads/sakura_sketch/arduino/lib/ArduinoJson" -I"/Users/Koichi/Downloads/sakura_sketch/arduino/lib/postParser" -I"/Users/Koichi/Downloads/sakura_sketch/arduino/lib/PubSubClient" -I"/Users/Koichi/Downloads/sakura_sketch/arduino/lib/RTC" -I"/Users/Koichi/Downloads/sakura_sketch/arduino/lib/EEPROM" -I"/Users/Koichi/Downloads/sakura_sketch/arduino/lib/Ethernet" -I"/Users/Koichi/Downloads/sakura_sketch/arduino/lib/Ethernet/utility/driver" -I"/Users/Koichi/Downloads/sakura_sketch/arduino/lib/Ethernet/utility/r_config" -I"/Users/Koichi/Downloads/sakura_sketch/arduino/lib/Ethernet/utility/T4_src" -I"/Users/Koichi/Downloads/sakura_sketch/arduino/lib/Ethernet/utility/r_byteq_v1.30" -I"/Users/Koichi/Downloads/sakura_sketch/arduino/lib/Firmata" -I"/Users/Koichi/Downloads/sakura_sketch/arduino/lib/LiquidCrystal" -I"/Users/Koichi/Downloads/sakura_sketch/arduino/lib/SD" -I"/Users/Koichi/Downloads/sakura_sketch/arduino/lib/Servo" -I"/Users/Koichi/Downloads/sakura_sketch/arduino/lib/SoftwareSerial" -I"/Users/Koichi/Downloads/sakura_sketch/arduino/lib/SPI" -I"/Users/Koichi/Downloads/sakura_sketch/arduino/lib/Stepper" -I"/Users/Koichi/Downloads/sakura_sketch/arduino/lib/Wire" -I"/Users/Koichi/Downloads/sakura_sketch/arduino/lib/WavMp3p" -I"/Users/Koichi/Downloads/sakura_sketch/arduino/lib/WavMp3p/utility" -I"/Users/Koichi/Downloads/sakura_sketch/arduino/lib/WiFiEsp" -I"/Users/Koichi/Downloads/sakura_sketch/arduino/lib/WiFiEsp/utility" -I"/Users/Koichi/Downloads/sakura_sketch/arduino/lib/MsTimer2" -I"/Users/Koichi/toolchains/gcc-for-renesas-rx-macOS//lib/gcc/rx-elf//include" -I"/Users/Koichi/toolchains/gcc-for-renesas-rx-macOS//rx-elf/include" -DCPPAPP -DTESTING -DGRSAKURA -DARDUINO=100 -DCPPAPP -D__RX_LITTLE_ENDIAN__=1 -D__T4__ -MMD -MP -MF"$(@:%.o=%.d)" -MT"$@"  -c "$<" -o "$@")
	@rx-elf-gcc @"$@.in"

