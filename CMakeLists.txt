
cmake_minimum_required(VERSION 3.10)
project(OpenGLStarter)

add_subdirectory(external/glfw-3.5.1)
add_subdirectory(external/glm)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(OpenGL REQUIRED)

add_executable(OpenGLStarter
    main.c++
    State.c++

    ui/RectangleRenderer.c++
    ui/TextRenderer.c++
    ui/Renderer.c++
    ui/MenuManager.c++
    ui/texture_loader.c++
    ui/SpriteSheet.c++

    ui/render/LaneRenderer.c++
    ui/render/CloudRenderer.c++
    ui/render/UnicornRenderer.c++
    ui/render/FlagRenderer.c++
    ui/render/BaseRenderer.c++
    ui/render/PlayerRenderer.c++
    ui/render/EnemyRenderer.c++
    ui/render/HealthBar.c++
    ui/render/CardRenderer.c++
    ui/render/CoinRenderer.c++
    ui/render/CoinCardRenderer.c++
    ui/render/ArrowRenderer.c++
    ui/render/CutsceneRenderer.c++

    state/Lane.c++
    state/AudioManager.c++
    state/BackgroundMusic.c++
    state/Card.c++
    state/Coin.c++
    state/PlayerArrow.c++
    state/EnemyArrow.c++
    state/Entity/Player.c++
    state/Entity/Enemy.c++

    transition/InputHandler.c++
    transition/Transition.c++
    transition/WaveManager.c++
)




target_include_directories(OpenGLStarter PRIVATE
    "${CMAKE_CURRENT_SOURCE_DIR}"
    external/glad/include
    external/third_party
)
target_link_libraries(OpenGLStarter PRIVATE glfw OpenGL::GL glm::glm)

if(UNIX AND NOT APPLE)
    find_package(Threads REQUIRED)
    target_link_libraries(OpenGLStarter PRIVATE Threads::Threads m ${CMAKE_DL_LIBS})
endif()

add_custom_command(TARGET OpenGLStarter POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E copy_directory
        "${CMAKE_CURRENT_SOURCE_DIR}/sprites"
        "$<TARGET_FILE_DIR:OpenGLStarter>/sprites"
    COMMAND ${CMAKE_COMMAND} -E copy_directory
        "${CMAKE_CURRENT_SOURCE_DIR}/fonts"
        "$<TARGET_FILE_DIR:OpenGLStarter>/fonts"
    COMMAND ${CMAKE_COMMAND} -E copy_directory
        "${CMAKE_CURRENT_SOURCE_DIR}/sounds"
        "$<TARGET_FILE_DIR:OpenGLStarter>/sounds"
)
