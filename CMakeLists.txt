cmake_minimum_required(VERSION 3.10)
project (Game VERSION 1.0)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED True)

add_executable(Game
    "GameMenu.cpp"
    "Games/InfinityXO/INF_Board.cpp"
    "Games/InfinityXO/INF_UI.cpp"
    "Games/Misere/Misere_Board.cpp"
    "Games/Misere/Misere_UI.cpp"
    "Games/Misere/Misere_AI.cpp"
    "Games/PyramidXO/Pyramid_Board.cpp"
    "Games/PyramidXO/Pyramid_UI.cpp"
    "Games/ConnectFour/ConnectFour_Board.cpp"
    "Games/ConnectFour/ConnectFour_UI.cpp"
    "Games/NumXO/NumXO_UI.cpp"
    "Games/NumXO/NumXO_Board.cpp"
    "Games/SUS/SUS_Board.cpp"
	"Games/SUS/SUS_UI.cpp"
	"Games/FourByFour/FourByFour_UI.cpp"
    "Games/FourByFour/FourByFour_Board.cpp"
    "Games/FourByFour/FourByFour_AI.cpp"
    "Games/Diamond/Diamond_Board.cpp"
    "Games/Diamond/Diamond_UI.cpp"
    "Games/Memory/Memory_Board.cpp"
    "Games/Memory/Memory_UI.cpp"

)


target_include_directories(Game PRIVATE
    ${CMAKE_SOURCE_DIR}
)

