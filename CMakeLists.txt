cmake_minimum_required(VERSION 3.6)

project(PS3604LF
	VERSION 2.6.2
	LANGUAGES CXX C
	)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_C_STANDARD 11)

find_program(CRC32_EXECUTABLE NAMES crc32)
if(NOT CRC32_EXECUTABLE)
	message(FATAL_ERROR "The 'crc32' command was not found on this system. Cannot proceed.")
endif()

add_compile_options(
	-DSTM32F407xx
	)

add_compile_options(
	-g3 -O2
	-fno-exceptions
	-fmessage-length=0
	-ffunction-sections
	-fdata-sections
	-fsigned-char
	-fsingle-precision-constant
	-Wfloat-equal
	-Wuninitialized
	-Wextra
	-Wall
	
	$<$<COMPILE_LANGUAGE:CXX>:-fno-rtti>
	)

add_link_options(
	-Wl,--gc-sections
	-Wl,--print-memory-usage
	-Wl,--undefined=uxTopUsedPriority
	-Wl,-Map=${CMAKE_CURRENT_BINARY_DIR}/${PROJECT_NAME}.map
	)

set(PROJECT_EMBED_FILES
	net/resource/404.html
	net/resource/favicon.png
	net/resource/index.html
	net/resource/overall.js
	net/resource/styles.css
	)
include(embeddedfiles.cmake)

add_subdirectory(config)
add_subdirectory(dev)
add_subdirectory(driver)
add_subdirectory(hal)
add_subdirectory(lib/CMSIS)
add_subdirectory(lib/freemodbus)
add_subdirectory(lib/freertos)
add_subdirectory(lib/IQmathLib-cm4)
add_subdirectory(lib/lwip)
add_subdirectory(lib/prmsystem)
add_subdirectory(libmodbus)
add_subdirectory(libmodbusport)
add_subdirectory(net)
add_subdirectory(portfreemodbus)
add_subdirectory(regulator)
add_subdirectory(systems)
add_subdirectory(task)
add_subdirectory(utils)
add_subdirectory(window)

prmsystem_add_library(prmsystem
	PARAMETERS config/parametres.txt
	SOURCES task/src/prmSystemCallback.cpp
	)
target_link_libraries(prmsystem utils)

set(SOURCE_FILES
	main.cpp
	)

add_executable(${PROJECT_NAME}.elf ${SOURCE_FILES} ${PROJECT_EMBED_OBJ_FILES})
target_link_options(${PROJECT_NAME}.elf
	PRIVATE
	-Wl,--defsym=CALC_CRC=0x00000000
	-Wl,--defsym=IMAGE_SIZE=00000000
	-Wl,--defsym=V_MAJOR=${PROJECT_VERSION_MAJOR}
	-Wl,--defsym=V_MINOR=${PROJECT_VERSION_MINOR}
	-Wl,--defsym=V_PATCH=${PROJECT_VERSION_PATCH}
	-L ${CMAKE_CURRENT_SOURCE_DIR}/systems
	-T main.ld
	)
target_link_libraries(${PROJECT_NAME}.elf
	hal
	freertos
	systems
	task
	utils
	)

add_executable(${PROJECT_NAME}b.elf boot.cpp)
target_link_options(${PROJECT_NAME}b.elf
	PRIVATE
	-Wl,--defsym=CALC_CRC=0x00000000
	-Wl,--defsym=IMAGE_SIZE=00000000
	-Wl,--defsym=V_MAJOR=${PROJECT_VERSION_MAJOR}
	-Wl,--defsym=V_MINOR=${PROJECT_VERSION_MINOR}
	-Wl,--defsym=V_PATCH=${PROJECT_VERSION_PATCH}
	-L ${CMAKE_CURRENT_SOURCE_DIR}/systems
	-L ${CMAKE_CURRENT_SOURCE_DIR}/systems
	-T boot.ld
	)
target_link_libraries(${PROJECT_NAME}b.elf
	hal
	systems
	task
	utils
	)

set(NAME ${PROJECT_NAME}_${PROJECT_VERSION})
add_custom_command(TARGET ${PROJECT_NAME}.elf POST_BUILD
	# Link executable with CRC
	BYPRODUCTS ${PROJECT_NAME}.temp.bin
	COMMAND ${CMAKE_OBJCOPY} -Obinary $<TARGET_FILE:${PROJECT_NAME}.elf> ${PROJECT_NAME}.temp.bin --gap-fill=0xFF # Generate temp binary for calc CRC
	COMMAND ${CMAKE_CURRENT_SOURCE_DIR}/scripts/link.sh
		${CMAKE_CURRENT_BINARY_DIR}/CMakeFiles/${PROJECT_NAME}.elf.dir/link.txt
		`crc32 ${PROJECT_NAME}.temp.bin` `stat --printf="%s" ${PROJECT_NAME}.temp.bin`

	BYPRODUCTS ${PROJECT_NAME}.hex ${NAME}.hex
	COMMAND ${CMAKE_OBJCOPY} -Oihex $<TARGET_FILE:${PROJECT_NAME}.elf> ${PROJECT_NAME}.hex --gap-fill=0xFF
	COMMAND ${CMAKE_COMMAND} -E copy ${PROJECT_NAME}.hex ${NAME}.hex 

	BYPRODUCTS ${PROJECT_NAME}.bin ${NAME}.bin
	COMMAND ${CMAKE_OBJCOPY} -Obinary $<TARGET_FILE:${PROJECT_NAME}.elf> ${PROJECT_NAME}.bin --gap-fill=0xFF
	COMMAND ${CMAKE_COMMAND} -E copy ${PROJECT_NAME}.bin ${NAME}.bin

	COMMENT "Generate hex and bin main applicaion"
	)

add_custom_command(TARGET ${PROJECT_NAME}b.elf POST_BUILD
	# Link boot executable with CRC
	BYPRODUCTS ${PROJECT_NAME}b.temp.bin
	COMMAND ${CMAKE_OBJCOPY} -Obinary $<TARGET_FILE:${PROJECT_NAME}b.elf> ${PROJECT_NAME}b.temp.bin --gap-fill=0xFF # Generate temp binary for calc CRC
	COMMAND ${CMAKE_CURRENT_SOURCE_DIR}/scripts/link.sh
		${CMAKE_CURRENT_BINARY_DIR}/CMakeFiles/${PROJECT_NAME}b.elf.dir/link.txt
		`crc32 ${PROJECT_NAME}b.temp.bin` `stat --printf="%s" ${PROJECT_NAME}b.temp.bin`
	
	BYPRODUCTS${PROJECT_NAME}b.hex  ${NAME}b.hex
	COMMAND ${CMAKE_OBJCOPY} -Oihex $<TARGET_FILE:${PROJECT_NAME}b.elf> ${PROJECT_NAME}b.hex --gap-fill=0xFF
	COMMAND ${CMAKE_COMMAND} -E copy ${PROJECT_NAME}b.hex ${NAME}b.hex
	
	BYPRODUCTS ${PROJECT_NAME}.bin ${NAME}b.bin
	COMMAND ${CMAKE_OBJCOPY} -Obinary $<TARGET_FILE:${PROJECT_NAME}b.elf> ${PROJECT_NAME}b.bin --gap-fill=0xFF
	COMMAND ${CMAKE_COMMAND} -E copy ${PROJECT_NAME}b.bin ${NAME}b.bin
	
	COMMENT "Generate hex and bin bootloader"
	)
