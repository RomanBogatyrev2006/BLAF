add_library(blafRender_DX11 SHARED
	${BLAFRENDER_DX11_HEADERS}
	${BLAFRENDER_DX11_SOURCES}
)

set_property(TARGET blafRender_DX11 PROPERTY FOLDER "Renderers")

target_compile_features(blafRender_DX11 PUBLIC cxx_std_17)

target_include_directories(blafRender_DX11 PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/src)

if (WIN32)
	target_compile_definitions(blafRender_DX11 PRIVATE UNICODE _UNICODE)
endif()
if (MSVC)
	target_compile_options(blafRender_DX11 PRIVATE /utf-8)
endif()

target_link_libraries(blafRender_DX11 PUBLIC blafRender)
target_link_libraries(blafRender_DX11 PUBLIC blafCore)
target_link_libraries(blafRender_DX11 PUBLIC blafDebug)
target_link_libraries(blafRender_DX11 PUBLIC blafPch)