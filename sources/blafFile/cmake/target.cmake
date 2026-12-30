add_library(blafFile STATIC
	${BLAFFILE_HEADERS}
	${BLAFFILE_SOURCES}
)

set_property(TARGET blafFile PROPERTY FOLDER "File")

target_compile_features(blafFile PUBLIC cxx_std_17)

target_include_directories(blafFile PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/src)

if (WIN32)
	target_compile_definitions(blafFile PRIVATE UNICODE _UNICODE)
endif()
if (MSVC)
	target_compile_options(blafFile PRIVATE /utf-8)
endif()

target_link_libraries(blafFile PUBLIC blafCore)
target_link_libraries(blafFile PUBLIC blafPch)
target_link_libraries(blafFile PUBLIC blafDebug)