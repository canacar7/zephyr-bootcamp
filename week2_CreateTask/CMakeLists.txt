# week2_CreateTask - bagimsiz Zephyr uygulamasi.
# Bu klasorde:  west build -b stm32f4_disco .  &&  west flash

cmake_minimum_required(VERSION 3.20.0)

set(BOARD stm32f4_disco)            # STM32F407G-DISC1
set(BOARD_FLASH_RUNNER openocd)     # west flash varsayilan olarak openocd kullansin

find_package(Zephyr REQUIRED HINTS $ENV{ZEPHYR_BASE})
project(week2_CreateTask LANGUAGES C CXX)

target_sources(app PRIVATE
  src/main.cpp
)
