cmake_minimum_required(VERSION 3.20)
project(DiegOSGUI)

set(GFXSYS "SDL" CACHE STRING "Graphics system backend (SDL or WIN)")
set_property(CACHE GFXSYS PROPERTY STRINGS "SDL" "WIN")

if(NOT GFXSYS STREQUAL "SDL" AND NOT GFXSYS STREQUAL "WIN")
	message(FATAL_ERROR "GFXSYS must be either SDL or WIN.")
endif()

set(SDL 0)
set(WIN 1)

if(GFXSYS STREQUAL "SDL")
	set(GFXSYSNUM SDL)
elseif(GFXSYS STREQUAL "WIN")
	set(GFXSYSNUM WIN)
endif()

message(STATUS "Graphics system backend ${GFXSYS} number ${GFXSYSNUM}")

set(DIEGOS_CONFIG_HEADER "${CMAKE_CURRENT_SOURCE_DIR}/config.h")
configure_file(
	"${CMAKE_CURRENT_SOURCE_DIR}/config.h.in"
	"${DIEGOS_CONFIG_HEADER}"
	@ONLY
)

set_property(DIRECTORY APPEND PROPERTY ADDITIONAL_CLEAN_FILES "${DIEGOS_CONFIG_HEADER}")
set_property(DIRECTORY APPEND PROPERTY ADDITIONAL_MAKE_CLEAN_FILES "${DIEGOS_CONFIG_HEADER}")

add_executable(test)
target_sources(test PRIVATE 
# Geometry classes, Points and Rectangles 
${CMAKE_CURRENT_SOURCE_DIR}/geometry.cpp
# The Z-Buffer
${CMAKE_CURRENT_SOURCE_DIR}/viewzbuffer.cpp
${CMAKE_CURRENT_SOURCE_DIR}/testzbuffer.cpp
)

add_executable(gui)
target_sources(gui PRIVATE 
# Geometry classes, Points and Rectangles 
${CMAKE_CURRENT_SOURCE_DIR}/geometry.cpp
${CMAKE_CURRENT_SOURCE_DIR}/textstring.cpp
# The Z-Buffer
${CMAKE_CURRENT_SOURCE_DIR}/viewzbuffer.cpp
# Events related objects
${CMAKE_CURRENT_SOURCE_DIR}/event.cpp
${CMAKE_CURRENT_SOURCE_DIR}/eventqueue.cpp
${CMAKE_CURRENT_SOURCE_DIR}/vieweventfactory.cpp
#${CMAKE_CURRENT_SOURCE_DIR}/vieweventsdl.cpp
# Color Palettes
${CMAKE_CURRENT_SOURCE_DIR}/palette.cpp
${CMAKE_CURRENT_SOURCE_DIR}/palettegroup.cpp
${CMAKE_CURRENT_SOURCE_DIR}/palettegroupfactory.cpp
# Rendering
${CMAKE_CURRENT_SOURCE_DIR}/viewrenderfactory.cpp
#${CMAKE_CURRENT_SOURCE_DIR}/viewrenderhw.cpp
#${CMAKE_CURRENT_SOURCE_DIR}/viewrenderhwnative.cpp
# View and ViewGroup
${CMAKE_CURRENT_SOURCE_DIR}/view.cpp
${CMAKE_CURRENT_SOURCE_DIR}/viewgroup.cpp
# Specialized ViewGroups
${CMAKE_CURRENT_SOURCE_DIR}/viewexec.cpp
${CMAKE_CURRENT_SOURCE_DIR}/viewapplication.cpp
${CMAKE_CURRENT_SOURCE_DIR}/window.cpp
${CMAKE_CURRENT_SOURCE_DIR}/desktopapp.cpp
# Specialized Views
${CMAKE_CURRENT_SOURCE_DIR}/frame.cpp
${CMAKE_CURRENT_SOURCE_DIR}/titlebar.cpp
${CMAKE_CURRENT_SOURCE_DIR}/background.cpp
${CMAKE_CURRENT_SOURCE_DIR}/progressbar.cpp
${CMAKE_CURRENT_SOURCE_DIR}/scrollbar.cpp
${CMAKE_CURRENT_SOURCE_DIR}/abstract_button.cpp
${CMAKE_CURRENT_SOURCE_DIR}/abstract_button.cpp
${CMAKE_CURRENT_SOURCE_DIR}/abstract_button.cpp
${CMAKE_CURRENT_SOURCE_DIR}/abstract_button.cpp
${CMAKE_CURRENT_SOURCE_DIR}/abstract_button.cpp
${CMAKE_CURRENT_SOURCE_DIR}/button.cpp
${CMAKE_CURRENT_SOURCE_DIR}/window_icon.cpp
${CMAKE_CURRENT_SOURCE_DIR}/desktop.cpp
${CMAKE_CURRENT_SOURCE_DIR}/resizetab.cpp
${CMAKE_CURRENT_SOURCE_DIR}/palettetab.cpp
${CMAKE_CURRENT_SOURCE_DIR}/table.cpp
# Singletons
${CMAKE_CURRENT_SOURCE_DIR}/palettegroupinstance.cpp
${CMAKE_CURRENT_SOURCE_DIR}/viewrenderinstance.cpp
${CMAKE_CURRENT_SOURCE_DIR}/systempaletteinstance.cpp
# Test application
${CMAKE_CURRENT_SOURCE_DIR}/testdesktopapp.cpp
)

if(GFXSYS STREQUAL "SDL")
target_sources(gui PRIVATE 
${CMAKE_CURRENT_SOURCE_DIR}/vieweventsdl.cpp
${CMAKE_CURRENT_SOURCE_DIR}/viewrenderhw.cpp
)
elseif(GFXSYS STREQUAL "WIN")
target_sources(gui PRIVATE 
${CMAKE_CURRENT_SOURCE_DIR}/vieweventswindows.cpp
${CMAKE_CURRENT_SOURCE_DIR}/viewrenderhwwindows.cpp
)
endif()

if(GFXSYS STREQUAL "SDL")
        target_include_directories(gui PRIVATE ${CMAKE_CURRENT_SOURCE_DIR} "D:/sviluppo/SDL2/include" "D:/sviluppo/SDL2/include/SDL2" "D:/sviluppo/SDL2_ttf/include")
        target_link_libraries(gui PRIVATE D:/sviluppo/SDL2/lib/SDL2.lib D:/sviluppo/SDL2_ttf/lib/x64/SDL2_ttf.lib)
elseif(GFXSYS STREQUAL "WIN")
        set_target_properties(gui PROPERTIES WIN32_EXECUTABLE TRUE)
        target_link_libraries(gui PRIVATE gdiplus.lib)
endif()
target_compile_options(gui PRIVATE /W4 /std:c++20)
target_compile_definitions(gui PRIVATE _CRT_SECURE_NO_WARNINGS $<$<CONFIG:Debug>:DBG_MODULE>)
target_compile_options(gui PRIVATE $<$<CONFIG:Debug>:/Zi> $<$<CONFIG:Debug>:/Od> /arch:AVX $<$<CONFIG:Release>:/O2>)

