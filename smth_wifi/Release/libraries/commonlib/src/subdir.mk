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
	"C:\eclipse\eclipse\arduinoPlugin\packages\esp8266\tools\xtensa-lx106-elf-gcc\3.1.0-gcc10.3-e5f9fec/bin/xtensa-lx106-elf-g++" -D__ets__ -DICACHE_FLASH -U__STRICT_ANSI__ -D_GNU_SOURCE -DESP8266  "-IC:\eclipse\eclipse\arduinoPlugin\packages\esp8266\hardware\esp8266\3.1.2/tools/sdk/include" "-IC:\eclipse\eclipse\arduinoPlugin\packages\esp8266\hardware\esp8266\3.1.2/tools/sdk/lwip2/include" "-IC:\eclipse\eclipse\arduinoPlugin\packages\esp8266\hardware\esp8266\3.1.2/tools/sdk/libc/xtensa-lx106-elf/include" "-ID:\Proj\IOT\smth_wifi\Release/core" -c "@C:\eclipse\eclipse\arduinoPlugin\packages\esp8266\hardware\esp8266\3.1.2/tools/warnings/none-cppflags"  -Os -g -free -fipa-pta -Werror=return-type -mlongcalls -mtext-section-literals -fno-rtti -falign-functions=4 -std=gnu++17 -MMD -ffunction-sections -fdata-sections -fno-exceptions  -DMMU_IRAM_SIZE=0x8000 -DMMU_ICACHE_SIZE=0x8000  -DNONOSDK22x_190703=1 -DF_CPU=80000000L -DLWIP_OPEN_SRC -DTCP_MSS=536 -DLWIP_FEATURES=1 -DLWIP_IPV6=0   -DARDUINO=10812 -DARDUINO_ESP8266_GENERIC -DARDUINO_ARCH_ESP8266 "-DARDUINO_BOARD=\"ESP8266_GENERIC\"" -DARDUINO_BOARD_ID="" -DLED_BUILTIN=2 -DFLASHMODE_DOUT   -I"C:\eclipse\eclipse\arduinoPlugin\packages\esp8266\hardware\esp8266\3.1.2\variants\generic" -I"C:\eclipse\eclipse\arduinoPlugin\packages\esp8266\hardware\esp8266\3.1.2\cores\esp8266" -I"C:\eclipse\eclipse\arduinoPlugin\libraries\LiquidCrystal\1.0.7\src" -I"C:\eclipse\eclipse\arduinoPlugin\packages\esp8266\hardware\esp8266\3.1.2\libraries\ESP8266WiFi\src" -I"C:\eclipse\eclipse\arduinoPlugin\packages\esp8266\hardware\esp8266\3.1.2\libraries\ESP8266HTTPClient\src" -I"D:\Proj\IOT\lib\commonlib\src" -I"C:\Users\nrajp\Documents\Arduino\libraries\ArduinoJson\src" -MMD -MP -MF"$(@:%.o=%.d)" -MT"$@" -D__IN_ECLIPSE__=1 "$<" -o "$@"
	@echo 'Finished building: $<'
	@echo ' '

libraries\commonlib\src\EventBus.cpp.o: D:\Proj\IOT\lib\commonlib\src\EventBus.cpp
	@echo 'Building file: $<'
	@echo 'Starting C++ compile'
	"C:\eclipse\eclipse\arduinoPlugin\packages\esp8266\tools\xtensa-lx106-elf-gcc\3.1.0-gcc10.3-e5f9fec/bin/xtensa-lx106-elf-g++" -D__ets__ -DICACHE_FLASH -U__STRICT_ANSI__ -D_GNU_SOURCE -DESP8266  "-IC:\eclipse\eclipse\arduinoPlugin\packages\esp8266\hardware\esp8266\3.1.2/tools/sdk/include" "-IC:\eclipse\eclipse\arduinoPlugin\packages\esp8266\hardware\esp8266\3.1.2/tools/sdk/lwip2/include" "-IC:\eclipse\eclipse\arduinoPlugin\packages\esp8266\hardware\esp8266\3.1.2/tools/sdk/libc/xtensa-lx106-elf/include" "-ID:\Proj\IOT\smth_wifi\Release/core" -c "@C:\eclipse\eclipse\arduinoPlugin\packages\esp8266\hardware\esp8266\3.1.2/tools/warnings/none-cppflags"  -Os -g -free -fipa-pta -Werror=return-type -mlongcalls -mtext-section-literals -fno-rtti -falign-functions=4 -std=gnu++17 -MMD -ffunction-sections -fdata-sections -fno-exceptions  -DMMU_IRAM_SIZE=0x8000 -DMMU_ICACHE_SIZE=0x8000  -DNONOSDK22x_190703=1 -DF_CPU=80000000L -DLWIP_OPEN_SRC -DTCP_MSS=536 -DLWIP_FEATURES=1 -DLWIP_IPV6=0   -DARDUINO=10812 -DARDUINO_ESP8266_GENERIC -DARDUINO_ARCH_ESP8266 "-DARDUINO_BOARD=\"ESP8266_GENERIC\"" -DARDUINO_BOARD_ID="" -DLED_BUILTIN=2 -DFLASHMODE_DOUT   -I"C:\eclipse\eclipse\arduinoPlugin\packages\esp8266\hardware\esp8266\3.1.2\variants\generic" -I"C:\eclipse\eclipse\arduinoPlugin\packages\esp8266\hardware\esp8266\3.1.2\cores\esp8266" -I"C:\eclipse\eclipse\arduinoPlugin\libraries\LiquidCrystal\1.0.7\src" -I"C:\eclipse\eclipse\arduinoPlugin\packages\esp8266\hardware\esp8266\3.1.2\libraries\ESP8266WiFi\src" -I"C:\eclipse\eclipse\arduinoPlugin\packages\esp8266\hardware\esp8266\3.1.2\libraries\ESP8266HTTPClient\src" -I"D:\Proj\IOT\lib\commonlib\src" -I"C:\Users\nrajp\Documents\Arduino\libraries\ArduinoJson\src" -MMD -MP -MF"$(@:%.o=%.d)" -MT"$@" -D__IN_ECLIPSE__=1 "$<" -o "$@"
	@echo 'Finished building: $<'
	@echo ' '

libraries\commonlib\src\TimerBus.cpp.o: D:\Proj\IOT\lib\commonlib\src\TimerBus.cpp
	@echo 'Building file: $<'
	@echo 'Starting C++ compile'
	"C:\eclipse\eclipse\arduinoPlugin\packages\esp8266\tools\xtensa-lx106-elf-gcc\3.1.0-gcc10.3-e5f9fec/bin/xtensa-lx106-elf-g++" -D__ets__ -DICACHE_FLASH -U__STRICT_ANSI__ -D_GNU_SOURCE -DESP8266  "-IC:\eclipse\eclipse\arduinoPlugin\packages\esp8266\hardware\esp8266\3.1.2/tools/sdk/include" "-IC:\eclipse\eclipse\arduinoPlugin\packages\esp8266\hardware\esp8266\3.1.2/tools/sdk/lwip2/include" "-IC:\eclipse\eclipse\arduinoPlugin\packages\esp8266\hardware\esp8266\3.1.2/tools/sdk/libc/xtensa-lx106-elf/include" "-ID:\Proj\IOT\smth_wifi\Release/core" -c "@C:\eclipse\eclipse\arduinoPlugin\packages\esp8266\hardware\esp8266\3.1.2/tools/warnings/none-cppflags"  -Os -g -free -fipa-pta -Werror=return-type -mlongcalls -mtext-section-literals -fno-rtti -falign-functions=4 -std=gnu++17 -MMD -ffunction-sections -fdata-sections -fno-exceptions  -DMMU_IRAM_SIZE=0x8000 -DMMU_ICACHE_SIZE=0x8000  -DNONOSDK22x_190703=1 -DF_CPU=80000000L -DLWIP_OPEN_SRC -DTCP_MSS=536 -DLWIP_FEATURES=1 -DLWIP_IPV6=0   -DARDUINO=10812 -DARDUINO_ESP8266_GENERIC -DARDUINO_ARCH_ESP8266 "-DARDUINO_BOARD=\"ESP8266_GENERIC\"" -DARDUINO_BOARD_ID="" -DLED_BUILTIN=2 -DFLASHMODE_DOUT   -I"C:\eclipse\eclipse\arduinoPlugin\packages\esp8266\hardware\esp8266\3.1.2\variants\generic" -I"C:\eclipse\eclipse\arduinoPlugin\packages\esp8266\hardware\esp8266\3.1.2\cores\esp8266" -I"C:\eclipse\eclipse\arduinoPlugin\libraries\LiquidCrystal\1.0.7\src" -I"C:\eclipse\eclipse\arduinoPlugin\packages\esp8266\hardware\esp8266\3.1.2\libraries\ESP8266WiFi\src" -I"C:\eclipse\eclipse\arduinoPlugin\packages\esp8266\hardware\esp8266\3.1.2\libraries\ESP8266HTTPClient\src" -I"D:\Proj\IOT\lib\commonlib\src" -I"C:\Users\nrajp\Documents\Arduino\libraries\ArduinoJson\src" -MMD -MP -MF"$(@:%.o=%.d)" -MT"$@" -D__IN_ECLIPSE__=1 "$<" -o "$@"
	@echo 'Finished building: $<'
	@echo ' '


