
@echo off                                                                                               
echo                                             .^!YPPY7^.                                             
echo                                            ^JGBGGGGBGJ^                                            
echo                                      .^7Y5?~^^7YPPY7^^~?5Y7^.                                      
echo                                   :!JPGGGGGBGY~ .. ~YPBGGGGGPJ!:                                   
echo                               :~7^:~?5GGGGPJ!^:^!!^:^!J5GGGG5?~:^7~:                               
echo                           .^7YPGGG5J!^:!7^...^YGBBGY~...^!!:^!J5GGGPY7~.                           
echo                       .. :?PGBGGGGG5J~ .~?5P5?^^77^^?5P5?~. ~?5GGGGGBGP?: ..                       
echo                    :~?5PY7~^~7Y5Y!:.:!!~?YJ7!~~~~~~~~!7JY?~!!:.:!J5Y7~^~7YP5J!:                    
echo                 :7Y5PPPPPPPY!. . :7YPPPJ^^~~~~~~~~~~~~~~^^?PPPY7: . .!YPPPPPPP5Y7:                 
echo            .:~!^:^!?JYYYJ7~::^!??!!!77^^~!!~~~~~~~~~~~~!!~^^77!!!??!^::~7JYYYJ?!^:^!~:.            
echo         :^!?JJJJ?!~:.^~:.  :7JJJJ?!.    .::^^^^^^^^^^^^::.    .~?JJJJ7:   :~^.:~!?JJJJ?!^:         
echo        .~77??77?77~:         .::.            .::::::.            .::.         :~77?77??77~.        
echo           .:^~^:.                               ..                               .:^~^:.           
echo.                                                                                                   
echo.                                                                                                   
echo ^GGG7       .5BBY     .:^^:  .:.     .:^^.  ::   .:: .:^:.     ::::::::.           ^777!.     .77: 
echo ^GGPG7     .YGPGY   ^JPP5555J5G7   ~YPP555YJPG^  !GPY555PPY!  .J5YYYPPG~          :7!:~7~     .!7: 
echo ^GG7YG!   .YG7JGY  ~GG?:  .^YGG?  ?GP!.  .~5GG^  !GG?.  .!GG!      7GG7.         .!7: .!7^    .!7: 
echo ^GG~.5G! .JB? JGY  YBY      .PG? :PG7      ~GG^  !GG:     5G?    :YG5^          .!7~   ^7!.   .!7: 
echo ^GG~ :5G!JB?  JGY  ?BP^     ~GG? .5BY.     ?GG^  !GP:     5G?   !PG7            ~77!~~~!!7!.  .!7: 
echo ^GG~  :PBBJ   YBY  .?GGJ7!7YPGB?  :YGP?!!?5PGB^  !BG:    .PB?  JBBY!!!7:       ^7!:......!7~  .77: 
echo .77:   :?7.   ~?!    :!?JJ?~:!?~    ^7JJJ7^:7?:  ^?7.     7?~ .7777????^        ^^:       .^^.     .^^.     
                                   
set TOOL_PATH=C:\PROGRA~2\GNUARM~1\102021~1.10\bin
set BUILDS_PATH=D:\Git\LinDriverDevelopment\builds
set SRC_PATH=D:\Git\LinDriverDevelopment\ssc\src
set SCRIPTS_PATH=D:\Git\LinDriverDevelopment\platform
set INCLUDE_PATH=D:\Git\LinDriverDevelopment\ssc\inc
set IRQ_PATH=D:\Git\LinDriverDevelopment\platform

set CC=%TOOL_PATH%\arm-none-eabi-gcc
set AS=%TOOL_PATH%\arm-none-eabi-as
set LD=%TOOL_PATH%\arm-none-eabi-ld
set UTIL=%TOOL_PATH%\arm-none-eabi-objcopy
set LIBGCC_PATH=C:\PROGRA~2\GNUARM~1\102021~1.10\lib\gcc\ARM-NO~1\103~1.1\thumb\v6-m\nofp\

set CC_FLAGS=-c -I%INCLUDE_PATH% -g -mcpu=cortex-m0plus -mthumb -Wall -O0
set AS_FLAGS=-g 
set LD_FLAGS= -lgcc -nostdlib -L %LIBGCC_PATH% -g -Map %BUILDS_PATH%\startup.map -T %SCRIPTS_PATH%\linkerScript.ld
set UTIL_FLAGS=-O ihex "%BUILDS_PATH%\startup.axf" "%BUILDS_PATH%\startup.hex"

mkdir "D:\Git\LinDriverDevelopment\builds\out"

%CC% %CC_FLAGS% %SRC_PATH%\main.c -o %BUILDS_PATH%\out\main.o
%CC% %CC_FLAGS% %SRC_PATH%\gpio.c -o %BUILDS_PATH%\out\gpio.o
%CC% %CC_FLAGS% %SRC_PATH%\clock.c -o %BUILDS_PATH%\out\clock.o
%CC% %CC_FLAGS% %SRC_PATH%\timer.c -o %BUILDS_PATH%\out\timer.o
%CC% %CC_FLAGS% %SRC_PATH%\nvic.c -o %BUILDS_PATH%\out\nvic.o
%CC% %CC_FLAGS% %SRC_PATH%\uart.c -o %BUILDS_PATH%\out\uart.o
%CC% %CC_FLAGS% %SRC_PATH%\lin.c -o %BUILDS_PATH%\out\lin.o
%CC% %CC_FLAGS% %IRQ_PATH%\irq.c -o %BUILDS_PATH%\out\irq.o


%AS% %AS_FLAGS% %SCRIPTS_PATH%\startup.s -o %BUILDS_PATH%\out\startup.o
%LD% %BUILDS_PATH%\out\startup.o ^
                %BUILDS_PATH%\out\main.o ^
                %BUILDS_PATH%\out\gpio.o ^
                %BUILDS_PATH%\out\clock.o ^
                %BUILDS_PATH%\out\timer.o ^
                %BUILDS_PATH%\out\irq.o ^
                %BUILDS_PATH%\out\nvic.o ^
                %BUILDS_PATH%\out\uart.o ^
                %BUILDS_PATH%\out\lin.o ^
                %LD_FLAGS% -o %BUILDS_PATH%\startup.axf
%UTIL% %UTIL_FLAGS%

