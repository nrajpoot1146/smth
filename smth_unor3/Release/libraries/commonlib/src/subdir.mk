################################################################################
# Automatically-generated file. Do not edit!
################################################################################

# Add inputs and outputs from these tool invocations to the build variables 
CPP_SRCS += \
D:\Proj\IOT\lib\commonlib\src\EventArgs.cpp \
D:\Proj\IOT\lib\commonlib\src\EventBus.cpp \
D:\Proj\IOT\lib\commonlib\src\TimerBus.cpp 

LINK_OBJ += \
.\libraries\commonlib\src\EventArgs.cpp.o \
.\libraries\commonlib\src\EventBus.cpp.o \
.\libraries\commonlib\src\TimerBus.cpp.o 

CPP_DEPS += \
.\libraries\commonlib\src\EventArgs.cpp.d \
.\libraries\commonlib\src\EventBus.cpp.d \
.\libraries\commonlib\src\TimerBus.cpp.d 


# Each subdirectory must supply rules for building sources it contributes
libraries\commonlib\src\EventArgs.cpp.o: D:\Proj\IOT\lib\commonlib\src\EventArgs.cpp
	@echo 'Building file: $<'
	@echo 'Starting C++ compile'
	"C:\eclipse\eclipse\arduinoPlugin\packages\arduino\tools\avr-gcc\7.3.0-atmel3.6.1-arduino7/bin/avr-g++" -c -g -Os -w -std=gnu++11 -fpermissive -fno-exceptions -ffunction-sections -fdata-sections -fno-threadsafe-statics -Wno-error=narrowing -MMD -flto -mmcu=atmega328p -DF_CPU=16000000L -DARDUINO=10812 -DARDUINO_AVR_UNO -DARDUINO_ARCH_AVR   -I"C:\eclipse\eclipse\arduinoPlugin\packages\arduino\hardware\avr\1.8.6\variants\standard" -I"C:\eclipse\eclipse\arduinoPlugin\packages\arduino\hardware\avr\1.8.6\cores\arduino" -I"C:\Users\nrajp\Documents\Arduino\libraries\PMS_Library\src" -I"C:\Users\nrajp\Documents\Arduino\libraries\ArduinoJson\src" -I"C:\eclipse\eclipse\arduinoPlugin\libraries\LiquidCrystal\1.0.7\src" -I"C:\eclipse\eclipse\arduinoPlugin\libraries\NeoSWSerial\3.0.5\src" -I"C:\Users\nrajp\Documents\Arduino\libraries\DHT11\src" -I"D:\Proj\IOT\lib\commonlib\src" -MMD -MP -MF"$(@:%.o=%.d)" -MT"$@" -D__IN_ECLIPSE__=1 "$<" -o "$@"
	@echo 'Finished building: $<'
	@echo ' '

libraries\commonlib\src\EventBus.cpp.o: D:\Proj\IOT\lib\commonlib\src\EventBus.cpp
	@echo 'Building file: $<'
	@echo 'Starting C++ compile'
	"C:\eclipse\eclipse\arduinoPlugin\packages\arduino\tools\avr-gcc\7.3.0-atmel3.6.1-arduino7/bin/avr-g++" -c -g -Os -w -std=gnu++11 -fpermissive -fno-exceptions -ffunction-sections -fdata-sections -fno-threadsafe-statics -Wno-error=narrowing -MMD -flto -mmcu=atmega328p -DF_CPU=16000000L -DARDUINO=10812 -DARDUINO_AVR_UNO -DARDUINO_ARCH_AVR   -I"C:\eclipse\eclipse\arduinoPlugin\packages\arduino\hardware\avr\1.8.6\variants\standard" -I"C:\eclipse\eclipse\arduinoPlugin\packages\arduino\hardware\avr\1.8.6\cores\arduino" -I"C:\Users\nrajp\Documents\Arduino\libraries\PMS_Library\src" -I"C:\Users\nrajp\Documents\Arduino\libraries\ArduinoJson\src" -I"C:\eclipse\eclipse\arduinoPlugin\libraries\LiquidCrystal\1.0.7\src" -I"C:\eclipse\eclipse\arduinoPlugin\libraries\NeoSWSerial\3.0.5\src" -I"C:\Users\nrajp\Documents\Arduino\libraries\DHT11\src" -I"D:\Proj\IOT\lib\commonlib\src" -MMD -MP -MF"$(@:%.o=%.d)" -MT"$@" -D__IN_ECLIPSE__=1 "$<" -o "$@"
	@echo 'Finished building: $<'
	@echo ' '

libraries\commonlib\src\TimerBus.cpp.o: D:\Proj\IOT\lib\commonlib\src\TimerBus.cpp
	@echo 'Building file: $<'
	@echo 'Starting C++ compile'
	"C:\eclipse\eclipse\arduinoPlugin\packages\arduino\tools\avr-gcc\7.3.0-atmel3.6.1-arduino7/bin/avr-g++" -c -g -Os -w -std=gnu++11 -fpermissive -fno-exceptions -ffunction-sections -fdata-sections -fno-threadsafe-statics -Wno-error=narrowing -MMD -flto -mmcu=atmega328p -DF_CPU=16000000L -DARDUINO=10812 -DARDUINO_AVR_UNO -DARDUINO_ARCH_AVR   -I"C:\eclipse\eclipse\arduinoPlugin\packages\arduino\hardware\avr\1.8.6\variants\standard" -I"C:\eclipse\eclipse\arduinoPlugin\packages\arduino\hardware\avr\1.8.6\cores\arduino" -I"C:\Users\nrajp\Documents\Arduino\libraries\PMS_Library\src" -I"C:\Users\nrajp\Documents\Arduino\libraries\ArduinoJson\src" -I"C:\eclipse\eclipse\arduinoPlugin\libraries\LiquidCrystal\1.0.7\src" -I"C:\eclipse\eclipse\arduinoPlugin\libraries\NeoSWSerial\3.0.5\src" -I"C:\Users\nrajp\Documents\Arduino\libraries\DHT11\src" -I"D:\Proj\IOT\lib\commonlib\src" -MMD -MP -MF"$(@:%.o=%.d)" -MT"$@" -D__IN_ECLIPSE__=1 "$<" -o "$@"
	@echo 'Finished building: $<'
	@echo ' '


