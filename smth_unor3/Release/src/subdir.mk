################################################################################
# Automatically-generated file. Do not edit!
################################################################################

# Add inputs and outputs from these tool invocations to the build variables 
CPP_SRCS += \
..\src\AirQuality.cpp \
..\src\Display.cpp 

LINK_OBJ += \
.\src\AirQuality.cpp.o \
.\src\Display.cpp.o 

CPP_DEPS += \
.\src\AirQuality.cpp.d \
.\src\Display.cpp.d 


# Each subdirectory must supply rules for building sources it contributes
src\AirQuality.cpp.o: ..\src\AirQuality.cpp
	@echo 'Building file: $<'
	@echo 'Starting C++ compile'
	"C:\eclipse\eclipse\arduinoPlugin\packages\arduino\tools\avr-gcc\7.3.0-atmel3.6.1-arduino7/bin/avr-g++" -c -g -Os -w -std=gnu++11 -fpermissive -fno-exceptions -ffunction-sections -fdata-sections -fno-threadsafe-statics -Wno-error=narrowing -MMD -flto -mmcu=atmega328p -DF_CPU=16000000L -DARDUINO=10812 -DARDUINO_AVR_UNO -DARDUINO_ARCH_AVR   -I"C:\eclipse\eclipse\arduinoPlugin\packages\arduino\hardware\avr\1.8.6\variants\standard" -I"C:\eclipse\eclipse\arduinoPlugin\packages\arduino\hardware\avr\1.8.6\cores\arduino" -I"C:\Users\nrajp\Documents\Arduino\libraries\PMS_Library\src" -I"C:\Users\nrajp\Documents\Arduino\libraries\ArduinoJson\src" -I"C:\eclipse\eclipse\arduinoPlugin\libraries\LiquidCrystal\1.0.7\src" -I"C:\eclipse\eclipse\arduinoPlugin\libraries\NeoSWSerial\3.0.5\src" -I"C:\Users\nrajp\Documents\Arduino\libraries\DHT11\src" -I"D:\Proj\IOT\lib\commonlib\src" -MMD -MP -MF"$(@:%.o=%.d)" -MT"$@" -D__IN_ECLIPSE__=1 "$<" -o "$@"
	@echo 'Finished building: $<'
	@echo ' '

src\Display.cpp.o: ..\src\Display.cpp
	@echo 'Building file: $<'
	@echo 'Starting C++ compile'
	"C:\eclipse\eclipse\arduinoPlugin\packages\arduino\tools\avr-gcc\7.3.0-atmel3.6.1-arduino7/bin/avr-g++" -c -g -Os -w -std=gnu++11 -fpermissive -fno-exceptions -ffunction-sections -fdata-sections -fno-threadsafe-statics -Wno-error=narrowing -MMD -flto -mmcu=atmega328p -DF_CPU=16000000L -DARDUINO=10812 -DARDUINO_AVR_UNO -DARDUINO_ARCH_AVR   -I"C:\eclipse\eclipse\arduinoPlugin\packages\arduino\hardware\avr\1.8.6\variants\standard" -I"C:\eclipse\eclipse\arduinoPlugin\packages\arduino\hardware\avr\1.8.6\cores\arduino" -I"C:\Users\nrajp\Documents\Arduino\libraries\PMS_Library\src" -I"C:\Users\nrajp\Documents\Arduino\libraries\ArduinoJson\src" -I"C:\eclipse\eclipse\arduinoPlugin\libraries\LiquidCrystal\1.0.7\src" -I"C:\eclipse\eclipse\arduinoPlugin\libraries\NeoSWSerial\3.0.5\src" -I"C:\Users\nrajp\Documents\Arduino\libraries\DHT11\src" -I"D:\Proj\IOT\lib\commonlib\src" -MMD -MP -MF"$(@:%.o=%.d)" -MT"$@" -D__IN_ECLIPSE__=1 "$<" -o "$@"
	@echo 'Finished building: $<'
	@echo ' '


