Procedure  to create a custom FreeRTOS project:
(1)	In your working directory ,Create a folder structure like below
freeRTOS_learning
       |______Makefile
       |
       |______app
       |               |____custom  *.c  files(eg:task demo)
       |
       |______config
       |               |____freeRTOSConfig.h
       |
       |______kernel
       |               |____clone FreeRTOS-Kernel from git
       |
       |______portable
                        |____copy posix from 
FreeRTOS-kernel/portable/ThirdParty/GCC/Posix
[since the project is run on Ubuntu it is posix in portable,it is changed based on hardware]

(2)	Build it by make command and run executable created in the same folder mentioned in makefile.
