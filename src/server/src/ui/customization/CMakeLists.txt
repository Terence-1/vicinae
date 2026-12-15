qt_add_library(vicinae-ui STATIC)
qt_add_qml_module(vicinae-ui
	URI Vicinae.Ui
	VERSION 1.0
	CLASS_NAME VicinaeUiPlugin
	RESOURCE_PREFIX /qt/qml
	OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/qml/Vicinae/Ui
	SOURCES launcher-theme.hpp launcher-theme.cpp launcher-visual.hpp launcher-visual.cpp
	DEPENDENCIES QtQuick
)
target_sources(vicinae-ui PRIVATE
	launcher-theme-loader.hpp launcher-theme-loader.cpp
	launcher-theme-style.hpp launcher-theme-style.cpp
	launcher-theme-geometry.hpp launcher-theme-geometry.cpp
)
target_include_directories(vicinae-ui PUBLIC ${CMAKE_CURRENT_SOURCE_DIR})
target_link_libraries(vicinae-ui PUBLIC Qt6::Quick)
target_compile_features(vicinae-ui PUBLIC cxx_std_23)

file(GLOB_RECURSE launcher_theme_files CONFIGURE_DEPENDS "${CMAKE_CURRENT_SOURCE_DIR}/themes/*")
qt_add_resources(vicinae-ui "vicinae_launcher_themes"
	PREFIX "/vicinae/launcher-themes"
	BASE "${CMAKE_CURRENT_SOURCE_DIR}/themes"
	FILES ${launcher_theme_files}
)
