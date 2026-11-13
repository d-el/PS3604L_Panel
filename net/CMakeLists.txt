add_library(net STATIC
	src/htmlPage.c
	src/httpServerTSK.c
	src/interconnect.cpp
	src/modbusServerTSK.cpp
	src/sntp.c
	)

target_include_directories(net PUBLIC
	include
	)

target_compile_definitions(net PRIVATE "PAGE_DATA_ATTRIBUTE=__attribute__((section(\".ccmbss\")))")

target_link_libraries(net lwip freemodbus)
