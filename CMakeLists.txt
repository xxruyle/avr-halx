cmake_minimum_required(VERSION 3.15)
project(halx C)

# AVR configuration
set(MCU atmega328p)
set(F_CPU 16000000UL)

if (UNIX)
    set(PORT /dev/ttyACM0) # specify a linux port 
elseif(WIN32)
    set(PORT COM3) # specify a windows port 
endif()
set(BAUD 115200)

# Cross compiler
set(CMAKE_SYSTEM_NAME Generic)
set(CMAKE_C_COMPILER avr-gcc)
set(CMAKE_OBJCOPY avr-objcopy)


# Flags
# wtf is going on here ????
add_compile_options(-mmcu=${MCU} -DF_CPU=${F_CPU} -Os -std=gnu11 -Wall -Wextra)

set(COMPILE_FLAGS -mmcu=${MCU} -DF_CPU=${F_CPU} -Os -std=gnu11 -Wall -Wextra -Wl,-u,vfprintf -lprintf_flt -lm)
# ???? 


# Directories
set(SRC_DIR "${CMAKE_CURRENT_SOURCE_DIR}/src")
set(EXAMPLES_DIR "${CMAKE_CURRENT_SOURCE_DIR}/examples")
set(BIN_DIR "${CMAKE_BINARY_DIR}/bin")
file(MAKE_DIRECTORY ${BIN_DIR})

# Build the HAL static library
file(GLOB HALX_SRC "${SRC_DIR}/halx_*.c")
add_library(halx STATIC ${HALX_SRC})
target_include_directories(halx PUBLIC ${SRC_DIR})

# Build Examples 
file(GLOB EXAMPLES_SRC "${EXAMPLES_DIR}/*.c")

foreach(example_file ${EXAMPLES_SRC})
    get_filename_component(example_name ${example_file} NAME_WE)
    set(ELF_FILE "${BIN_DIR}/${example_name}.elf")
    set(HEX_FILE "${BIN_DIR}/${example_name}.hex")

    # Step 1: compile + link example into ELF
    add_custom_command(
        OUTPUT ${ELF_FILE}
        # COMMAND ${CMAKE_C_COMPILER} -mmcu=${MCU} -DF_CPU=${F_CPU} -Os -std=gnu11 ${HALX_SRC} ${example_file} -o ${ELF_FILE}  
        COMMAND ${CMAKE_C_COMPILER} ${COMPILE_FLAGS} ${HALX_SRC} ${example_file}  -o ${ELF_FILE}

        DEPENDS ${example_file} ${HALX_SRC}
        WORKING_DIRECTORY ${CMAKE_CURRENT_SOURCE_DIR}
        COMMENT "Building ELF for ${example_name}"
    )

    add_custom_target(${example_name}_elf ALL DEPENDS ${ELF_FILE})

    # Step 2: convert ELF to HEX
    add_custom_command(
        OUTPUT ${HEX_FILE}
        COMMAND ${CMAKE_OBJCOPY} -O ihex -R .eeprom ${ELF_FILE} ${HEX_FILE}
        DEPENDS ${ELF_FILE}
        COMMENT "Generating HEX for ${example_name}"
    )

    add_custom_target(${example_name}_hex ALL DEPENDS ${HEX_FILE})

    # Step 3: upload target
    add_custom_target(upload_${example_name}
        DEPENDS ${HEX_FILE}
        COMMAND avrdude -v -p${MCU} -carduino -P${PORT} -b${BAUD} -D -Uflash:w:${HEX_FILE}:i
        COMMENT "Uploading ${example_name}.hex to AVR"
    )
endforeach()

# Clean 
add_custom_target(clean-all
    COMMAND ${CMAKE_COMMAND} -E remove_directory ${BIN_DIR}
    COMMAND ${CMAKE_COMMAND} -E remove_directory "${CMAKE_BINARY_DIR}/CMakeFiles"
    COMMENT "Cleaning build artifacts"
)
