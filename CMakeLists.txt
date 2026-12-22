cmake_minimum_required(VERSION 3.10)

project(Notes)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED True)

file(GLOB notesSrc
	"${CMAKE_CURRENT_SOURCE_DIR}/src/nts/*.h"
	"${CMAKE_CURRENT_SOURCE_DIR}/src/nts/*.cpp"
	"${CMAKE_CURRENT_SOURCE_DIR}/src/nts/*.rc"
)

add_executable(${CMAKE_PROJECT_NAME} WIN32 ${notesSrc})

target_include_directories(${CMAKE_PROJECT_NAME} PRIVATE
	${CMAKE_CURRENT_SOURCE_DIR}/src
)

set_property(DIRECTORY ${CMAKE_CURRENT_SOURCE_DIR} PROPERTY VS_STARTUP_PROJECT ${PROJECT_NAME})