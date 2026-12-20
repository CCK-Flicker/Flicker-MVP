cmake_minimum_required(VERSION 3.22)
project(DepartmentOfTime LANGUAGES CXX)
if(NOT WIN32)
    message(FATAL_ERROR "Windows 10/11 and the Windows SDK are required")
endif()
enable_language(RC)
set_property(DIRECTORY PROPERTY VS_STARTUP_PROJECT AtlasPrologue)
set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_MSVC_RUNTIME_LIBRARY "MultiThreaded$<$<CONFIG:Debug>:Debug>")
add_compile_definitions(UNICODE _UNICODE NOMINMAX WIN32_LEAN_AND_MEAN)
add_compile_options("$<$<COMPILE_LANGUAGE:CXX>:/utf-8;/W4;/permissive-;/EHsc;/MP4>")

add_library(TimeRuntime STATIC
    native/Input.cpp native/Game.cpp native/Stages.cpp native/Physics.cpp native/Transfer.cpp
    native/Renderer.cpp native/Scene.cpp native/Hud.cpp
    native/Art/Instrument.cpp native/Art/Office.cpp native/Art/Lab.cpp
    native/Art/Objects.cpp native/Art/World.cpp)
target_link_libraries(TimeRuntime PUBLIC d3d11 dxgi d3dcompiler d2d1 dwrite winmm shell32)

add_executable(DepartmentOfTime WIN32 native/Main.cpp native/Verify.cpp)
target_link_libraries(DepartmentOfTime PRIVATE TimeRuntime)

# Each content directory has its own build target. New props and scenery
# are picked up without teammates editing a shared source list.
function(content_module target folder)
    file(GLOB sources CONFIGURE_DEPENDS "${CMAKE_CURRENT_SOURCE_DIR}/${folder}/*.cpp")
    add_library(${target} OBJECT ${sources})
    target_link_libraries(GameContent PRIVATE ${target})
endfunction()

add_library(GameContent STATIC Campaign/Campaign.cpp Campaign/Route.cpp)
target_link_libraries(GameContent PUBLIC TimeRuntime)
add_subdirectory(Prologue)
add_subdirectory(Stage1)
add_subdirectory(Stages)

add_executable(AtlasPrologue WIN32 Prologue/Main.cpp Prologue/Review.cpp Prologue/Art.rc Stage1/Verify.cpp)
target_include_directories(AtlasPrologue PRIVATE Prologue)
target_link_libraries(AtlasPrologue PRIVATE GameContent imm32)
option(ATLAS_START_IN_STAGE1 "Start AtlasPrologue in Stage 1 when launched without arguments" OFF)
if(ATLAS_START_IN_STAGE1)
    target_compile_definitions(AtlasPrologue PRIVATE ATLAS_START_IN_STAGE1)
endif()

enable_testing()
add_test(NAME native_journey COMMAND DepartmentOfTime --verify)
add_test(NAME window_loop COMMAND DepartmentOfTime --smoke)
add_test(NAME directx_frames COMMAND DepartmentOfTime --verify --shots)
set_tests_properties(native_journey window_loop directx_frames PROPERTIES TIMEOUT 100 RUN_SERIAL TRUE)
add_test(NAME prologue_walk COMMAND AtlasPrologue --verify)
add_test(NAME stage1_walk COMMAND AtlasPrologue --verify --stage1 --shots)
set_tests_properties(prologue_walk stage1_walk PROPERTIES TIMEOUT 120 RUN_SERIAL TRUE)
add_subdirectory(tests)
