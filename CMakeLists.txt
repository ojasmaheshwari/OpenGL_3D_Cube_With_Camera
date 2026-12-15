cmake_minimum_required(VERSION 4.0)
project(3D_Cube_With_Camera)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

add_subdirectory(Dependencies/glfw-3.5.1)
find_package(OpenGL REQUIRED)

add_executable(${PROJECT_NAME}
	Dependencies/glad/src/glad.c
	src/main.cpp
	src/Application/stb_image.cpp
	src/Graphics/shader.cpp
	src/Graphics/mesh.cpp
	src/Graphics/texture.cpp
	src/Math/transform.cpp
	src/Graphics/camera.cpp
	src/Application/application.cpp
	src/Scenes/scene.h src/Scenes/scene.cpp
	src/Scenes/gamescene.h src/Scenes/gamescene.cpp
	src/Entities/entity.h src/Entities/entity.cpp
	src/Entities/cube.h src/Entities/cube.cpp
	src/Graphics/renderer.h src/Graphics/renderer.cpp
)

target_include_directories(${PROJECT_NAME} PRIVATE Dependencies Dependencies/glad/include src)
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
