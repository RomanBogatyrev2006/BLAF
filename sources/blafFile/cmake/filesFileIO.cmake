set(BLAFFILE_FILEIO_HEADERS
	src/fileIO/binary.h
	src/fileIO/ini.h
)

set(BLAFFILE_FILEIO_SOURCES
	src/fileIO/platform/binary_WIN32.cpp
	src/fileIO/platform/binary_UNIX.cpp
	src/fileIO/platform/ini_WIN32.cpp
	src/fileIO/platform/ini_UNIX.cpp
)

source_group("File" FILES ${BLAFFILE_FILEIO_HEADERS} ${BLAFFILE_FILEIO_SOURCES})