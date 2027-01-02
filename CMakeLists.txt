cmake_minimum_required(VERSION 3.23)

project(JourneyOfTheTypist)

# set the output directory for built objects.
# This makes sure that the dynamic library goes into the build directory automatically.
set(CMAKE_RUNTIME_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}/$<CONFIGURATION>")
set(CMAKE_LIBRARY_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}/$<CONFIGURATION>")

# Use vendored libs
set(SDLTTF_VENDORED ON)
# Create an option to switch between a system sdl library and a vendored SDL library
option(JourneyOfTheTypistVendored "Use vendored libraries" OFF)

if(JourneyOfTheTypist)
	# This assumes the SDL source is available in vendored/SDL
	add_subdirectory(JourneyOfTheTypistVendored/SDL EXCLUDE_FROM_ALL)
	# This assumes the SDL_ttf source is available in vendored/SDL_ttf
	add_subdirectory(JourneyOfTheTypistVendored/SDL_ttf EXCLUDE_FROM_ALL)
else()
	# 1. Look for a SDL3 package,
	# 2. look for the SDL3-shared component, and
	# 3. fail if the shared component cannot be found.
	find_package(SDL3 REQUIRED CONFIG REQUIRED COMPONENTS SDL3-shared)
	find_package(SDL3_ttf REQUIRED CONFIG)
endif()

add_executable(JourneyOfTheTypist)

target_sources(JourneyOfTheTypist PRIVATE src/main.c src/editbox.c)
target_link_libraries(JourneyOfTheTypist PRIVATE SDL3_ttf::SDL3_ttf SDL3::SDL3)
