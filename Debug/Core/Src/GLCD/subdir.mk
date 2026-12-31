################################################################################
# Automatically-generated file. Do not edit!
# Toolchain: GNU Tools for STM32 (14.3.rel1)
################################################################################

# Add inputs and outputs from these tool invocations to the build variables 
C_SRCS += \
../Core/Src/GLCD/Font.c \
../Core/Src/GLCD/KS108.c 

OBJS += \
./Core/Src/GLCD/Font.o \
./Core/Src/GLCD/KS108.o 

C_DEPS += \
./Core/Src/GLCD/Font.d \
./Core/Src/GLCD/KS108.d 


# Each subdirectory must supply rules for building sources it contributes
Core/Src/GLCD/%.o Core/Src/GLCD/%.su Core/Src/GLCD/%.cyclo: ../Core/Src/GLCD/%.c Core/Src/GLCD/subdir.mk
	arm-none-eabi-gcc "$<" -mcpu=cortex-m4 -std=gnu11 -g3 -DDEBUG -DUSE_HAL_DRIVER -DSTM32F407xx -c -I../Core/Inc -I../Drivers/STM32F4xx_HAL_Driver/Inc -I../Drivers/STM32F4xx_HAL_Driver/Inc/Legacy -I../Drivers/CMSIS/Device/ST/STM32F4xx/Include -I../Drivers/CMSIS/Include -O0 -ffunction-sections -fdata-sections -Wall -fstack-usage -fcyclomatic-complexity -ftls-model=local-exec -MMD -MP -MF"$(@:%.o=%.d)" -MT"$@" --specs=nano.specs -mfpu=fpv4-sp-d16 -mfloat-abi=hard -mthumb -o "$@"

clean: clean-Core-2f-Src-2f-GLCD

clean-Core-2f-Src-2f-GLCD:
	-$(RM) ./Core/Src/GLCD/Font.cyclo ./Core/Src/GLCD/Font.d ./Core/Src/GLCD/Font.o ./Core/Src/GLCD/Font.su ./Core/Src/GLCD/KS108.cyclo ./Core/Src/GLCD/KS108.d ./Core/Src/GLCD/KS108.o ./Core/Src/GLCD/KS108.su

.PHONY: clean-Core-2f-Src-2f-GLCD

