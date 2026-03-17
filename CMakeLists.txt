cmake_minimum_required(VERSION 3.10)
project(light_tcp_server)

set(CMAKE_CXX_STANDARD 11)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# 收集所有源文件
file(GLOB_RECURSE SRC_FILES 
    ${PROJECT_SOURCE_DIR}/src/*.cpp
    ${PROJECT_SOURCE_DIR}/src/net/*.cpp
    ${PROJECT_SOURCE_DIR}/src/thread/*.cpp
    ${PROJECT_SOURCE_DIR}/src/db/*.cpp
    ${PROJECT_SOURCE_DIR}/src/log/*.cpp
    ${PROJECT_SOURCE_DIR}/src/util/*.cpp
)

add_executable(server ${ALL_SRC_FILES})

# 配置头文件搜索路径（目标级别）
target_include_directories(
	server
	PRIVATE
	${PROJECT_SOURCE_DIR}/include  # 头文件所在路径
)


find_package(MySQL REQUIRED)
# 检查是否找到MySQL库文件
if(NOT MySQL_FOUND)
	message(FATAL_ERROR "MySQL library not found! Please set MYSQL_DIR or CMAKE_PREFIX_PATH.")
endif()

# 配置MySQL头文件（目标级别）
target_include_directories(
    server
    PRIVATE
    ${MySQL_INCLUDE_DIR} 
)

target_link_libraries(server ${MySQL_LIBRARY})