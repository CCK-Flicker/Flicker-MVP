content_module(Stage1Props Props)
content_module(Stage1Background Background)
add_library(Stage1Logic OBJECT Room.cpp Layout.cpp Puzzle.cpp RoomScene.cpp Art.cpp TimeGun.cpp Overlay.cpp)
target_link_libraries(GameContent PRIVATE Stage1Logic)
