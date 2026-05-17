cmake_minimum_required(VERSION 3.8)
project(ITK_graphicslib)

set(CMAKE_CXX_STANDARD 17)

include_directories(/opt/homebrew/include)
include_directories(/opt/homebrew/include/SDL2)

link_directories(/opt/homebrew/lib)

find_package(SDL2 REQUIRED)

add_library(graphics graphics.cpp graphics.hpp
        Widgets.cpp Widgets.hpp
        TextEdit.cpp TextEdit.hpp
        Application.cpp Application.hpp
        examplecheckbox.cpp examplecheckbox.hpp
        TextEdit.cpp
        JatekMester.hpp
        JatekMester.cpp
        AmoebaWidget.hpp
        AmoebaWidget.cpp
        App.hpp
        App.cpp)

add_executable(test_graphics main.cpp
        Widgets.cpp Widgets.hpp
        TextEdit.cpp TextEdit.hpp
        Application.cpp Application.hpp
        examplecheckbox.cpp examplecheckbox.hpp
        JatekMester.hpp
        JatekMester.cpp
)

target_link_libraries(graphics ${SDL2_LIBRARIES} SDL2_ttf)
target_link_libraries(test_graphics graphics ${SDL2_LIBRARIES} SDL2_ttf)