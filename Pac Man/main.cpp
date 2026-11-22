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
const int PLAYER_SPEED = 8;      
const int NUM_GHOSTS = 4;
const int MENU_NEW = 0, MENU_CONTINUE = 1, MENU_EXIT = 2; 
const int START_LIVES = 3;
const int POINTS_PELLET = 10, POINTS_POWER = 50, POINTS_GHOST = 200;
const int GHOST_SPEED = 10;         
const int BLUE_GHOST_SPEED = 16;    
const int BLUE_TIME = 5 * 60;       

//Globals Variables
int keyDir = NONE;
int mazeROWS, mazeCOLS;
char maze[100][100];
int playerStartRow = 0, playerStartCol = 0;
int ghostStartRow[NUM_GHOSTS], ghostStartCol[NUM_GHOSTS];
int pelletsLeft = 0;
int playerRow = 0, playerCol = 0;
int playerDir = NONE;
int playerTimer = 0;
int gameState = MENU; 
int menuChoice = MENU_NEW; 
bool showNoSaveMsg = false; 
bool playerWon = false; 
int score = 0;
int lives = START_LIVES;
int ghostRow[NUM_GHOSTS], ghostCol[NUM_GHOSTS], ghostDir[NUM_GHOSTS];
int ghostTimer[NUM_GHOSTS];     
bool ghostBlue[NUM_GHOSTS];         
int blueTimer = 0;
int prevPlayerRow = 0, prevPlayerCol = 0;
int prevGhostRow[NUM_GHOSTS], prevGhostCol[NUM_GHOSTS];
// FUNCTION PROTOTYPES
bool loadMaze();
bool canMove(int row, int col, int dir);
void drawText(RenderWindow& window, const string& str, int size,
	float x, float y, Color color);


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
			int ghostCount = 0;
			if (maze[r][c] == 'P')
			{
				playerStartRow = r;
				playerStartCol = c;
				maze[r][c] = '-';
			}
			else if (maze[r][c] == 'G' && ghostCount < NUM_GHOSTS)
			{
				ghostStartRow[ghostCount] = r;
				ghostStartCol[ghostCount] = c;
				ghostCount++;
				maze[r][c] = '-';
			}
		}
	}


	return true;
}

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

void drawText(RenderWindow& window, const string& str, int size,
	float x, float y, Color color)
{
	Text text(font, str, size);
	text.setFillColor(color);
	text.setPosition({ x, y });
	window.draw(text);
}


int main()
{
	RenderWindow window(VideoMode({ 570, 680 }), "Pac-Man");
	window.setFramerateLimit(60);
	CircleShape ghostShape(PLAYER_RADIUS);
	Color ghostColor[NUM_GHOSTS];
	Font font;
	loadMaze();
	

	if (!font.openFromFile("C:/Windows/Fonts/arial.ttf"))
	{
		cout << "Font could not be loaded!" << endl;
	}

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
