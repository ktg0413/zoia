cmake_minimum_required(VERSION 3.24)

project(zoia VERSION 1.0 LANGUAGES CXX)

include(FetchContent)

file(GLOB_RECURSE SOURCES CONFIGURE_DEPENDS
	"${CMAKE_CURRENT_SOURCE_DIR}/src/*.cpp"
)

add_executable(${PROJECT_NAME} ${SOURCES}) 

target_include_directories(${PROJECT_NAME} PRIVATE
	"${CMAKE_CURRENT_SOURCE_DIR}/include"
	"${CMAKE_CURRENT_SOURCE_DIR}/external"
)

include(FetchContent)
FetchContent_Declare(
	eigen
	URL URL https://gitlab.com/libeigen/eigen/-/archive/master/eigen-master.tar.gz
)

FetchContent_MakeAvailable(eigen)

target_link_libraries(${PROJECT_NAME} PRIVATE
	Eigen3::Eigen
)