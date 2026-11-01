
cmake_minimum_required(VERSION 3.10)
project(OpenGLStarter)

add_subdirectory(external/glfw-3.5.1)
add_subdirectory(external/glm)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(OpenGL REQUIRED)
find_package(assimp CONFIG REQUIRED)

add_executable(OpenGLStarter
    main.c++


    ui/RectangleRenderer.c++
    ui/Renderer.c++
    ui/texture_loader.c++

    ui/render/LaneRenderer.c++
    transition/InputHandler.c++

    state/Lane.c++
    state/Coin.c++
    state/PlayerArrow.c++
    state/EnemyArrow.c++
    state/Entity/Player.c++
    state/Entity/Enemy.c++

    transition/InputHandler.c++
)


target_include_directories(OpenGLStarter PRIVATE
    "${CMAKE_CURRENT_SOURCE_DIR}"
    external/glad/include
    external/third_party
)
target_link_libraries(OpenGLStarter PRIVATE glfw OpenGL::GL glm::glm assimp::assimp)

add_custom_command(TARGET OpenGLStarter POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E copy_directory
        "${CMAKE_CURRENT_SOURCE_DIR}/sprites"
        "$<TARGET_FILE_DIR:OpenGLStarter>/sprites"
)
