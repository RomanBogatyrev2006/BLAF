set(BLAFCORE_HARDWARE_HEADERS
	src/hardware/cpu.h
	src/hardware/memory.h
)

set(BLAFCORE_HARDWARE_SOURCES
	src/hardware/platform/cpu_WIN32.cpp
	src/hardware/platform/cpu_UNIX.cpp
	src/hardware/platform/memory_WIN32.cpp
	src/hardware/platform/memory_UNIX.cpp
)

source_group("Hardware" FILES ${BLAFCORE_HARDWARE_HEADERS} ${BLAFCORE_HARDWARE_SOURCES})