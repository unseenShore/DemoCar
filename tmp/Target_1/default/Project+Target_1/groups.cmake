# groups.cmake

# group Start
add_library(Group_Start OBJECT
  "${SOLUTION_ROOT}/Start/startup_stm32f10x_md.s"
  "${SOLUTION_ROOT}/Start/core_cm3.c"
  "${SOLUTION_ROOT}/Start/system_stm32f10x.c"
)
target_include_directories(Group_Start PUBLIC
  $<TARGET_PROPERTY:${CONTEXT},INTERFACE_INCLUDE_DIRECTORIES>
  "${SOLUTION_ROOT}/Start"
)
target_compile_definitions(Group_Start PUBLIC
  $<TARGET_PROPERTY:${CONTEXT},INTERFACE_COMPILE_DEFINITIONS>
)
add_library(Group_Start_ABSTRACTIONS INTERFACE)
target_link_libraries(Group_Start_ABSTRACTIONS INTERFACE
  ${CONTEXT}_ABSTRACTIONS
)
target_compile_options(Group_Start PUBLIC
  $<TARGET_PROPERTY:${CONTEXT},INTERFACE_COMPILE_OPTIONS>
)
target_link_libraries(Group_Start PUBLIC
  Group_Start_ABSTRACTIONS
)
set(COMPILE_DEFINITIONS
  STM32F10X_MD
)
cbuild_set_defines(AS_ARM COMPILE_DEFINITIONS)
set_source_files_properties("${SOLUTION_ROOT}/Start/startup_stm32f10x_md.s" PROPERTIES
  COMPILE_FLAGS "${COMPILE_DEFINITIONS}"
)

# group Library
add_library(Group_Library OBJECT
  "${SOLUTION_ROOT}/Library/misc.c"
  "${SOLUTION_ROOT}/Library/stm32f10x_adc.c"
  "${SOLUTION_ROOT}/Library/stm32f10x_bkp.c"
  "${SOLUTION_ROOT}/Library/stm32f10x_can.c"
  "${SOLUTION_ROOT}/Library/stm32f10x_cec.c"
  "${SOLUTION_ROOT}/Library/stm32f10x_crc.c"
  "${SOLUTION_ROOT}/Library/stm32f10x_dac.c"
  "${SOLUTION_ROOT}/Library/stm32f10x_dbgmcu.c"
  "${SOLUTION_ROOT}/Library/stm32f10x_dma.c"
  "${SOLUTION_ROOT}/Library/stm32f10x_exti.c"
  "${SOLUTION_ROOT}/Library/stm32f10x_flash.c"
  "${SOLUTION_ROOT}/Library/stm32f10x_fsmc.c"
  "${SOLUTION_ROOT}/Library/stm32f10x_gpio.c"
  "${SOLUTION_ROOT}/Library/stm32f10x_i2c.c"
  "${SOLUTION_ROOT}/Library/stm32f10x_iwdg.c"
  "${SOLUTION_ROOT}/Library/stm32f10x_pwr.c"
  "${SOLUTION_ROOT}/Library/stm32f10x_rcc.c"
  "${SOLUTION_ROOT}/Library/stm32f10x_rtc.c"
  "${SOLUTION_ROOT}/Library/stm32f10x_sdio.c"
  "${SOLUTION_ROOT}/Library/stm32f10x_spi.c"
  "${SOLUTION_ROOT}/Library/stm32f10x_tim.c"
  "${SOLUTION_ROOT}/Library/stm32f10x_usart.c"
  "${SOLUTION_ROOT}/Library/stm32f10x_wwdg.c"
)
target_include_directories(Group_Library PUBLIC
  $<TARGET_PROPERTY:${CONTEXT},INTERFACE_INCLUDE_DIRECTORIES>
  "${SOLUTION_ROOT}/Library"
)
target_compile_definitions(Group_Library PUBLIC
  $<TARGET_PROPERTY:${CONTEXT},INTERFACE_COMPILE_DEFINITIONS>
)
add_library(Group_Library_ABSTRACTIONS INTERFACE)
target_link_libraries(Group_Library_ABSTRACTIONS INTERFACE
  ${CONTEXT}_ABSTRACTIONS
)
target_compile_options(Group_Library PUBLIC
  $<TARGET_PROPERTY:${CONTEXT},INTERFACE_COMPILE_OPTIONS>
)
target_link_libraries(Group_Library PUBLIC
  Group_Library_ABSTRACTIONS
)

# group System
add_library(Group_System OBJECT
  "${SOLUTION_ROOT}/System/Delay.c"
)
target_include_directories(Group_System PUBLIC
  $<TARGET_PROPERTY:${CONTEXT},INTERFACE_INCLUDE_DIRECTORIES>
  "${SOLUTION_ROOT}/System"
)
target_compile_definitions(Group_System PUBLIC
  $<TARGET_PROPERTY:${CONTEXT},INTERFACE_COMPILE_DEFINITIONS>
)
add_library(Group_System_ABSTRACTIONS INTERFACE)
target_link_libraries(Group_System_ABSTRACTIONS INTERFACE
  ${CONTEXT}_ABSTRACTIONS
)
target_compile_options(Group_System PUBLIC
  $<TARGET_PROPERTY:${CONTEXT},INTERFACE_COMPILE_OPTIONS>
)
target_link_libraries(Group_System PUBLIC
  Group_System_ABSTRACTIONS
)

# group Hardware
add_library(Group_Hardware OBJECT
  "${SOLUTION_ROOT}/HardWare/OLED.c"
  "${SOLUTION_ROOT}/HardWare/PWM.c"
  "${SOLUTION_ROOT}/HardWare/Motor.c"
)
target_include_directories(Group_Hardware PUBLIC
  $<TARGET_PROPERTY:${CONTEXT},INTERFACE_INCLUDE_DIRECTORIES>
  "${SOLUTION_ROOT}/HardWare"
)
target_compile_definitions(Group_Hardware PUBLIC
  $<TARGET_PROPERTY:${CONTEXT},INTERFACE_COMPILE_DEFINITIONS>
)
add_library(Group_Hardware_ABSTRACTIONS INTERFACE)
target_link_libraries(Group_Hardware_ABSTRACTIONS INTERFACE
  ${CONTEXT}_ABSTRACTIONS
)
target_compile_options(Group_Hardware PUBLIC
  $<TARGET_PROPERTY:${CONTEXT},INTERFACE_COMPILE_OPTIONS>
)
target_link_libraries(Group_Hardware PUBLIC
  Group_Hardware_ABSTRACTIONS
)

# group User
add_library(Group_User OBJECT
  "${SOLUTION_ROOT}/User/main.c"
  "${SOLUTION_ROOT}/User/stm32f10x_it.c"
)
target_include_directories(Group_User PUBLIC
  $<TARGET_PROPERTY:${CONTEXT},INTERFACE_INCLUDE_DIRECTORIES>
  "${SOLUTION_ROOT}/User"
)
target_compile_definitions(Group_User PUBLIC
  $<TARGET_PROPERTY:${CONTEXT},INTERFACE_COMPILE_DEFINITIONS>
)
add_library(Group_User_ABSTRACTIONS INTERFACE)
target_link_libraries(Group_User_ABSTRACTIONS INTERFACE
  ${CONTEXT}_ABSTRACTIONS
)
target_compile_options(Group_User PUBLIC
  $<TARGET_PROPERTY:${CONTEXT},INTERFACE_COMPILE_OPTIONS>
)
target_link_libraries(Group_User PUBLIC
  Group_User_ABSTRACTIONS
)
