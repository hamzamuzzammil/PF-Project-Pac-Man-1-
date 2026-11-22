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

//Shapes
RectangleShape wallBlock({ TILE, TILE });
CircleShape pellet(PELLET_RADIUS);
CircleShape powerPellet(POWER_RADIUS);
CircleShape playerShape(PLAYER_RADIUS);



// FUNCTION PROTOTYPES
bool loadMaze();
bool canMove(int row, int col, int dir);
void drawText(RenderWindow& window, const string& str, int size,
	float x, float y, Color color);
void drawMaze(RenderWindow& window);
void drawPlayer(RenderWindow& window);
void drawGame(RenderWindow& window);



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

void drawMaze(RenderWindow& window)
{
	for (int i = 0; i < mazeROWS; i++)
	{
		for (int j = 0; j < mazeCOLS; j++)
		{
			if (maze[i][j] == '#')
			{
				wallBlock.setPosition({ j * TILE, i * TILE + HUD });
				window.draw(wallBlock);
			}
			else if (maze[i][j] == '.')
			{
				float offset = TILE / 2 - PELLET_RADIUS;   // 15 - 3 = 12
				pellet.setPosition({ j * TILE + offset, i * TILE + HUD + offset });
				window.draw(pellet);
			}
			else if (maze[i][j] == 'o')
			{
				float offset = TILE / 2 - POWER_RADIUS;    // 15 - 8 = 7
				powerPellet.setPosition({ j * TILE + offset, i * TILE + HUD + offset });
				window.draw(powerPellet);
			}
		}
	}
}
void drawPlayer(RenderWindow& window)
{
	float offset = TILE / 2 - PLAYER_RADIUS;   // centres the circle in its tile
	playerShape.setPosition({ playerCol * TILE + offset, playerRow * TILE + HUD + offset });
	window.draw(playerShape);
}

void drawGame(RenderWindow& window)
{
	window.clear(Color::Black);
	// >>> CHANGE (step 3): wrap the drawing in switch (gameState):
	//       MENU      -> drawMenu(window)
	//       PLAYING   -> drawMaze, drawPlayer, drawGhosts, drawHUD, and
	//                    drawDistanceMap when showDistances is true
	//       GAME_OVER -> drawGameOverScreen(window)
	drawMaze(window);
	drawPlayer(window);    // after the maze so it appears on top
	window.display();
}




int main()
{
	RenderWindow window(VideoMode({ 570, 680 }), "Pac-Man");
	window.setFramerateLimit(60);
	CircleShape ghostShape(PLAYER_RADIUS);
	Color ghostColor[NUM_GHOSTS];
	Font font;
	loadMaze();
	
	wallBlock.setFillColor(Color(33, 33, 222));
	pellet.setFillColor(Color(255, 232, 200));
	powerPellet.setFillColor(Color(255, 232, 200));
	playerShape.setFillColor(Color::Yellow);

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
		drawGame(window);
	}
	return 0;
}
