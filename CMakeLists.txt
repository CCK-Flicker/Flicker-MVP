cmake_minimum_required(VERSION 3.22)
project(DepartmentOfTime LANGUAGES CXX)
set_property(DIRECTORY PROPERTY VS_STARTUP_PROJECT AtlasPrologue)
if(NOT WIN32)
 message(FATAL_ERROR "Windows 10/11 and the Windows SDK are required")
endif()
add_executable(DepartmentOfTime WIN32
 native/Main.cpp native/Input.cpp native/Game.cpp native/Stages.cpp native/Physics.cpp
 native/Transfer.cpp native/Renderer.cpp native/Scene.cpp native/Hud.cpp native/Verify.cpp)
target_compile_features(DepartmentOfTime PRIVATE cxx_std_20)
target_compile_definitions(DepartmentOfTime PRIVATE UNICODE _UNICODE NOMINMAX WIN32_LEAN_AND_MEAN)
target_compile_options(DepartmentOfTime PRIVATE /utf-8 /W4 /permissive- /EHsc)
set_property(TARGET DepartmentOfTime PROPERTY MSVC_RUNTIME_LIBRARY "MultiThreaded$<$<CONFIG:Debug>:Debug>")
target_link_libraries(DepartmentOfTime PRIVATE d3d11 dxgi d3dcompiler d2d1 dwrite winmm shell32)
enable_testing()
add_test(NAME native_journey COMMAND DepartmentOfTime --verify)
add_test(NAME window_loop COMMAND DepartmentOfTime --smoke)
add_test(NAME directx_frames COMMAND DepartmentOfTime --verify --shots)
set_tests_properties(native_journey window_loop directx_frames PROPERTIES TIMEOUT 100 RUN_SERIAL TRUE)

enable_language(RC)
add_executable(AtlasPrologue WIN32
    Stage1/Room.cpp Stage1/RoomScene.cpp Stage1/Overlay.cpp Stage1/Verify.cpp
    Prologue/Main.cpp Prologue/Map.cpp Prologue/Interior.cpp Prologue/Rail.cpp
    Prologue/Display.cpp Prologue/Review.cpp Prologue/Yard.cpp Prologue/Art.rc
    native/Input.cpp native/Game.cpp native/Stages.cpp native/Physics.cpp native/Transfer.cpp
    native/Renderer.cpp native/Scene.cpp native/Hud.cpp)
target_include_directories(AtlasPrologue PRIVATE Prologue)
target_compile_features(AtlasPrologue PRIVATE cxx_std_20)
target_compile_definitions(AtlasPrologue PRIVATE UNICODE _UNICODE NOMINMAX WIN32_LEAN_AND_MEAN)
target_compile_options(AtlasPrologue PRIVATE "$<$<COMPILE_LANGUAGE:CXX>:/utf-8;/W4;/permissive-;/EHsc>")
set_property(TARGET AtlasPrologue PROPERTY MSVC_RUNTIME_LIBRARY "MultiThreaded$<$<CONFIG:Debug>:Debug>")
target_link_libraries(AtlasPrologue PRIVATE d3d11 dxgi d3dcompiler d2d1 dwrite winmm shell32 imm32)
add_test(NAME prologue_walk COMMAND AtlasPrologue --verify)
set_tests_properties(prologue_walk PROPERTIES TIMEOUT 120)

add_test(NAME stage1_walk COMMAND AtlasPrologue --verify --stage1 --shots)
set_tests_properties(stage1_walk PROPERTIES TIMEOUT 120)
