cmake_minimum_required(VERSION 4.0)
project(ImageAndController)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

add_subdirectory(Dependencies/glfw-3.5.1)
find_package(OpenGL REQUIRED)

add_executable(${PROJECT_NAME}
	Dependencies/glad/src/glad.c
	src/stb_image.cpp
	src/main.cpp
	src/shader.h src/shader.cpp
	README.md
)

target_include_directories(${PROJECT_NAME} PRIVATE Dependencies Dependencies/glad/include)
target_link_libraries(${PROJECT_NAME} glfw OpenGL::GL)

# copy shaders to build
add_custom_command(TARGET ${PROJECT_NAME} POST_BUILD
	        COMMAND ${CMAKE_COMMAND} -E copy_directory
		${CMAKE_SOURCE_DIR}/src/shaders $<TARGET_FILE_DIR:${PROJECT_NAME}>/shaders
)
# copy resources to build
add_custom_command(TARGET ${PROJECT_NAME} POST_BUILD
	        COMMAND ${CMAKE_COMMAND} -E copy_directory
		${CMAKE_SOURCE_DIR}/src/res $<TARGET_FILE_DIR:${PROJECT_NAME}>/res
)