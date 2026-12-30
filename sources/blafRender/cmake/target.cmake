#add_library(blafRender STATIC
add_library(blafRender INTERFACE
	${BLAFRENDER_HEADERS}
#	${BLAFRENDER_SOURCES}
)

set_property(TARGET blafRender PROPERTY FOLDER "Render")

target_compile_features(blafRender INTERFACE cxx_std_17)

target_include_directories(blafRender INTERFACE ${CMAKE_CURRENT_SOURCE_DIR}/src)

if (WIN32)
	target_compile_definitions(blafRender INTERFACE UNICODE _UNICODE)
endif()
if (MSVC)
	target_compile_options(blafRender INTERFACE /utf-8)
endif()

target_link_libraries(blafRender INTERFACE blafCore)
target_link_libraries(blafRender INTERFACE blafDebug)
target_link_libraries(blafRender INTERFACE blafPch)