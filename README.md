MazeRunner
==========

Name: Roos Piersma
SNR: 2134101

How to Compile:
---------------
make

How to Run:
-----------
./MazeRunner

When wanting to add a new maze to the program, this should be added to the folder "mazes" within the MazeRunner folder.
When wanting to load a different maze, this can be done in main.cpp on line 50, by changing 'string filename = "maze_1.txt";' to the desired maze.

Controls:
---------
W - Move up
A - Move left
S - Move down
D - Move right

P - Enable AI mode
Q - Quit game 

Files Included:
---------------
- .settings (folder)
    - language.settings.xml
    - org.eclipse.cdt.managedbuilder.core.prefs
    - org.eclipse.core.resources.prefs
- .vscode (folder)
    - c_cpp_properties.json
    - settings.json
    - tasks.json
- mazes (folder)
    - maze_unknown_char.txt
    - maze_1.txt
    - maze_clear.txt
    - maze_incorrect_border_hor.txt
    - maze_incorrect_border_vert.txt
    - maze_missing_char.txt
    - maze_missing_enemy.txt
    - maze_missing_row.txt
    - maze_not_txt.csv
    - maze_random_spaces.txt
    - maze_trapped_player.txt
- .cproject
- .project
- AI.cpp
- AI.h
- enemy.cpp
- enemy.h
- main.cpp
- Makefile
- maze.cpp
- maze.h
- MazeRunner.exe
- MazeRunner_Report.pdf
- player.cpp
- player.h
- README.txt

Notes:
------
When turning the project into a .zip, a .git folder gets created. This is not officially part of the code.

Tested on:
----------
OS: Windows 11 
Compiler: MinGW.org GCC-6.3.0-1 6.3.0