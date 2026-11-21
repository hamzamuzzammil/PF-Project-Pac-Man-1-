#include<iostream>
#include<fstream>
#include <SFML/Graphics.hpp>

using namespace std;
using namespace sf;

//Constants Variables
const int NONE = 0, UP = 1, DOWN = 2, LEFT = 3, RIGHT = 4;
const float TILE = 30.f;         // one cell is 30 x 30 pixels
const float HUD = 50.f;
const float PELLET_RADIUS = 3.f;
const float POWER_RADIUS = 8.f;
const float PLAYER_RADIUS = 12.f;
const int PLAYER_SPEED = 8;      // player moves 1 cell every 8 frames
const int NUM_GHOSTS = 4;

//Globals Variables
int keyDir = NONE;
int mazeROWS, mazeCOLS;
char maze[100][100];
int playerStartRow = 0, playerStartCol = 0;
int playerRow = 0, playerCol = 0;
int playerDir = NONE;
int playerTimer = 0;

// FUNCTION PROTOTYPES
bool loadMaze();
bool canMove(int row, int col, int dir);

//FUNCTION DEFINITIONS
bool loadMaze() {
	ifstream file("maze.txt");
	if (!file)
	{
		cout << "maze.txt not Found" << endl;
		return false;
	}
	file >> mazeROWS >> mazeCOLS;
	for (int r = 0; r < mazeROWS; r++)
	{
		for (int c = 0; c < mazeCOLS; c++)
		{
			file >> maze[r][c];
			if (maze[r][c] == 'P')
			{
				playerStartRow = r;
				playerStartCol = c;
				maze[r][c] = '-';
			}
		}
	}
	return true;
}
// Returns true if the cell next to (row, col) in direction dir is inside the maze and not a wall
bool canMove(int row, int col, int dir)
{
	if (dir == UP) row--;
	else if (dir == DOWN) row++;
	else if (dir == LEFT) col--;
	else if (dir == RIGHT) col++;
	else return false;
	if (row < 0 || row >= mazeROWS || col < 0 || col >= mazeCOLS)
		return false;
	return maze[row][col] != '#';
}


int main()
{
	RenderWindow window(VideoMode({ 570, 680 }), "Pac-Man");
	window.setFramerateLimit(60);
	loadMaze();
	//LOOP (Ends when X is pressed)
	while (window.isOpen())
	{
		while (const optional event = window.pollEvent())
		{
			if (event->is<Event::Closed>())
			{
				window.close();
			}
		}
		window.clear(Color::Black);
		window.display();
	}
	return 0;
}
