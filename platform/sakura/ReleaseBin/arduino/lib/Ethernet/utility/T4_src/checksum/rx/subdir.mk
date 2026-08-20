################################################################################
# Automatically-generated file. Do not edit!
################################################################################

# Add inputs and outputs from these tool invocations to the build variables 
S_UPPER_SRCS += \
../arduino/lib/Ethernet/utility/T4_src/checksum/rx/cksum_rx_little.S 

LST += \
cksum_rx_little.lst 

OBJS += \
./arduino/lib/Ethernet/utility/T4_src/checksum/rx/cksum_rx_little.o 

MAP += \
sakura_sketch.map 

S_UPPER_DEPS += \
./arduino/lib/Ethernet/utility/T4_src/checksum/rx/cksum_rx_little.d 


# Each subdirectory must supply rules for building sources it contributes
arduino/lib/Ethernet/utility/T4_src/checksum/rx/%.o: ../arduino/lib/Ethernet/utility/T4_src/checksum/rx/%.S
	@echo 'Building file: $<'
	$(file > $@.in,-O2 -ffunction-sections -fdata-sections -fsigned-char -fno-function-cse -g2 -mcpu=rx600 -misa=v1 -mlittle-endian-data -x assembler-with-cpp -Wa,--gdwarf2 -DCPPAPP -MMD -MP -MF"$(@:%.o=%.d)" -MT"$@" -c "$<" -o "$@")
	@rx-elf-gcc @"$@.in"

