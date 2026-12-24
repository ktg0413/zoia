cmake_minimum_required(VERSION 3.24)

project(zoia VERSION 1.0 LANGUAGES CXX)

include(FetchContent)

file(GLOB_RECURSE SOURCES CONFIGURE_DEPENDS
	"${CMAKE_CURRENT_SOURCE_DIR}/src/*.cpp"
)

add_executable(${PROJECT_NAME} ${SOURCES}) 

target_include_directories(${PROJECT_NAME} PRIVATE
	"${CMAKE_CURRENT_SOURCE_DIR}/include"
)

#[[
FetchContent_Declare(

)

FetchContent_MakeAvailable()

target_link_libraries(${PROJECT_NAME} PRIVATE

)
]]