cmake_minimum_required(VERSION 3.10)
project (Game VERSION 1.0)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED True)


cmake_minimum_required(VERSION 3.10)
project (Game VERSION 1.0)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED True)


add_executable(Game
    "GameMenu.cpp"
    "Games/XO/XO_Board.cpp"
    "Games/XO/XO_UI.cpp"
    "Games/InfinityXO/INF_Board.cpp"
    "Games/InfinityXO/INF_UI.cpp"
    
)


target_include_directories(Game PRIVATE
    ${CMAKE_SOURCE_DIR}
)



target_include_directories(Game PRIVATE
    ${CMAKE_SOURCE_DIR}
)