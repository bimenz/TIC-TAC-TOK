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
    "Games/PyramidXO/Pyramid_AI.cpp"
    "Games/ConnectFour/ConnectFour_Board.cpp"
    "Games/ConnectFour/ConnectFour_UI.cpp"
    "Games/NumXO/NumXO_Board.cpp"
    "Games/NumXO/NumXO_UI.cpp"
    "Games/SUS/SUS_Board.cpp"
	  "Games/SUS/SUS_UI.cpp"
	  "Games/FourByFour/FourByFour_UI.cpp"
    "Games/FourByFour/FourByFour_Board.cpp"
    "Games/FourByFour/FourByFour_AI.cpp"
    "Games/WordXO/WordXO_Board.cpp"
    "Games/WordXO/WordXO_UI.cpp"
    "Games/UltimateXO/Ultimate_Board.cpp"
    "Games/UltimateXO/Ultimate_UI.cpp"
    "Games/Diamond/Diamond_Board.cpp"
    "Games/Diamond/Diamond_UI.cpp"
    "Games/Memory/Memory_Board.cpp"
    "Games/Memory/Memory_UI.cpp"
    "Games/FiveByFive/FiveByFive_Board.cpp"
    "Games/FiveByFive/FiveByFive_UI.cpp"
    "Games/Obstacles/Obstacles_Board.cpp"
    "Games/Obstacles/Obstacles_UI.cpp"
    "Display.cpp"
)


target_include_directories(Game PRIVATE
    ${CMAKE_SOURCE_DIR}
)

## Non-interactive unit test for WordXO dictionary loader
#add_executable(wordxo_dict_test
#    "Games/WordXO/wordxo_dict_test.cpp"
#    "Games/WordXO/WordXO_Board.cpp"
#)
#
#target_include_directories(wordxo_dict_test PRIVATE
#    ${CMAKE_SOURCE_DIR}
#)
#
#enable_testing()
#add_test(NAME wordxo_dict_test COMMAND wordxo_dict_test)

