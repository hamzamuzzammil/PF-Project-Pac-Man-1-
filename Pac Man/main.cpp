#include<iostream>
#include<fstream>
#include <SFML/Graphics.hpp>
#include<optional>
#include<string>
#include<cstdlib>
#include<ctime>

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
const int MENU = 0, PLAYING = 1, GAME_OVER = 2;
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
CircleShape ghostShape(PLAYER_RADIUS);
Color ghostColor[NUM_GHOSTS];
Font font;


// FUNCTION PROTOTYPES
bool loadMaze();
bool canMove(int row, int col, int dir);
void movePlayer();
void drawText(RenderWindow& window, const string& str, int size,
	float x, float y, Color color);
void drawGhosts(RenderWindow& window);
void drawHUD(RenderWindow& window);
void drawMenu(RenderWindow& window);
void drawGameOverScreen(RenderWindow& window);
void countPellets();
void saveGame();
void clearSaveFile();
void drawMaze(RenderWindow& window);
void drawPlayer(RenderWindow& window);
void handleinput(RenderWindow& window);
void updateGame();
void drawGame(RenderWindow& window);
void eatPellet();
int  oppositeDir(int dir);
int  getOpenDirs(int g, int options[]);
int  chooseRandomDir(int options[], int count);
int  chooseChaserDir(int g, int options[], int count);
void moveOneGhost(int g);
void moveGhosts();
void activateBlueMode();
void updateBlueTimer();
void sendGhostHome(int g);
bool checkCollisions();
void loseLife();
void endGame(bool won);
void loseLife();
void resetPositions();
void startNewGame();
void handleMenuKey(RenderWindow& window, Keyboard::Key code);
void handleGameOverKey(Keyboard::Key code);
void drawGameOverScreen(RenderWindow& window);	



//FUNCTION DEFINITIONS
bool loadMaze() {
	ifstream file("maze.txt");
	if (!file)
	{
		cout << "maze.txt not Found" << endl;
		return false;
	}
	int ghostCount = 0;
	file >> mazeROWS >> mazeCOLS;
	pelletsLeft = 0;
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
			else if (maze[r][c] == 'G' && ghostCount < NUM_GHOSTS)
			{
				ghostStartRow[ghostCount] = r;
				ghostStartCol[ghostCount] = c;
				ghostCount++;
				maze[r][c] = '-';
			}
			else if (maze[r][c] == '.' || maze[r][c] == 'o')
			{
				pelletsLeft++;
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

int oppositeDir(int dir)
{
	if (dir == 1)
		return 2;
	else if (dir == 2)
		return 1;
	else if (dir == 3)
		return 4;
	else if (dir == 4)
		return 3;
	else
		return 0;
}

int getOpenDirs(int g, int options[])
{
	int order[4] = { UP, LEFT, DOWN, RIGHT };
	int count = 0;
	for (int i = 0; i < 4; i++)
	{
		int d = order[i];
		if (canMove(ghostRow[g], ghostCol[g], d) && d != oppositeDir(ghostDir[g]))
			options[count++] = d;
	}
	if (count == 0)
	{
		int back = oppositeDir(ghostDir[g]);
		if (canMove(ghostRow[g], ghostCol[g], back))
			options[count++] = back;
	}
	return count;
}

int chooseRandomDir(int options[], int count)
{
	int index = rand() % count;
	return options[index];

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
	float offset = TILE / 2 - PLAYER_RADIUS;
	playerShape.setPosition({ playerCol * TILE + offset, playerRow * TILE + HUD + offset });
	window.draw(playerShape);
}

void drawGame(RenderWindow& window)
{
	window.clear(Color::Black);

	drawMaze(window);
	drawHUD(window);
	drawGhosts(window);
	drawPlayer(window);    // after the maze so it appears on top
	window.display();
}

void countPellets()
{
	pelletsLeft = 0;
	for (int i = 0;i < mazeROWS;i++)
	{
		for (int j = 0;j < mazeCOLS;j++)
		{
			if (maze[i][j] == '.')
			{
				pelletsLeft++;
			}
			if (maze[i][j] == 'o')
			{
				pelletsLeft++;
			}
		}
	}
}

void loseLife()
{
	cout << "Lives BEFORE: " << lives << endl;
	lives--;
	cout << "Lives AFTER: " << lives << endl;
	if (lives == 0)
		endGame(false);
	else
		resetPositions();
}

void drawGameOverScreen(RenderWindow& window)
{
	drawHUD(window);
	if (playerWon == true)
	{
		drawText(window, "YOU WIN", 40, 170, 200, Color::Yellow);
	}
	else
	{
		drawText(window, "GAME OVER", 40, 150, 200, Color::Red);
	}
	drawText(window, "FINAL SCORE: " + to_string(score),
		24, 150, 280, Color::White);
	drawText(window, "Press Enter", 20, 200, 350, Color::White);
}

void saveGame()
{
	ofstream file("savegame.txt");
	file << score << " " << lives << endl;
	file << playerRow << " " << playerCol << endl;
	for (int g = 0;g < 4;g++) {
		file << ghostRow[g] << " " << ghostCol[g] << " ";
	}
	file << endl;
	for (int i = 0;i < mazeROWS;i++)
	{
		for (int j = 0;j < mazeCOLS;j++)
		{
			file << maze[i][j];
		}
		file << endl;
	}
}

void clearSaveFile()
{
	ofstream file("savegame.txt");
}

void drawHUD(RenderWindow& window)
{
	drawText(window, "SCORE " + to_string(score), 20, 15, 5, Color::White);
	drawText(window, "LIVES", 20, 420, 5, Color::White);
	for (int i = 0; i < lives; i++)
	{
		CircleShape lifeCircle(6.f);
		lifeCircle.setFillColor(Color::Yellow);
		lifeCircle.setPosition({ 490.f + i * 20.f, 16.f });
		window.draw(lifeCircle);
	}
}

void movePlayer()
{
	playerTimer++;
	if (playerTimer < PLAYER_SPEED)
		return;
	playerTimer = 0;

	if (canMove(playerRow, playerCol, keyDir))
		playerDir = keyDir;

	if (canMove(playerRow, playerCol, playerDir))
	{
		if (playerDir == UP) playerRow--;
		else if (playerDir == DOWN) playerRow++;
		else if (playerDir == LEFT) playerCol--;
		else if (playerDir == RIGHT) playerCol++;
		eatPellet();

	}
	else
	{
		playerDir = NONE;     // hit a wall, stop
	}
}

void handleinput(RenderWindow& window)
{
	while (const optional event = window.pollEvent())
	{
		if (event->is<Event::Closed>())
		{
			window.close();
		}
		else if (const auto* key = event->getIf<Event::KeyPressed>())
		{
			if (gameState == MENU)
			{
				handleMenuKey(window, key->code);
				continue;
			}
			if (gameState == GAME_OVER)
			{
				handleGameOverKey(key->code);
				continue;
			}
			if (key->code == Keyboard::Key::Up || key->code == Keyboard::Key::W)
			{
				keyDir = UP;
			}
			else if (key->code == Keyboard::Key::Down || key->code == Keyboard::Key::S)
			{
				keyDir = DOWN;
			}
			else if (key->code == Keyboard::Key::Left || key->code == Keyboard::Key::A)
			{
				keyDir = LEFT;
			}
			else if (key->code == Keyboard::Key::Right || key->code == Keyboard::Key::D)
			{
				keyDir = RIGHT;
			}
		}
	}
}
int chooseChaserDir(int g, int options[], int count)
{
	int smallest = 0;
	int newrow = ghostRow[g], newcol = ghostCol[g], nextnewrow = ghostRow[g], nextnewcol = ghostCol[g];
	if (options[smallest] == UP) newrow--;
	else if (options[smallest] == DOWN) newrow++;
	else if (options[smallest] == LEFT) newcol--;
	else if (options[smallest] == RIGHT) newcol++;
	for (int i = 1; i < count; i++)
	{
		nextnewrow = ghostRow[g];
		nextnewcol = ghostCol[g];
		if (options[i] == UP) nextnewrow--;
		else if (options[i] == DOWN) nextnewrow++;
		else if (options[i] == LEFT) nextnewcol--;
		else if (options[i] == RIGHT) nextnewcol++;
		if ((abs(newrow - playerRow) + abs(newcol - playerCol)) > (abs(nextnewrow - playerRow) + abs(nextnewcol - playerCol)))
		{
			smallest = i;
			newrow = nextnewrow;
			newcol = nextnewcol;
		}
	}
	return options[smallest];
}

void endGame(bool won)
{
	playerWon = won;
	gameState = GAME_OVER;
	clearSaveFile();
}



void drawGhosts(RenderWindow& window)
{
	float offset = TILE / 2 - PLAYER_RADIUS;

	for (int g = 0; g < NUM_GHOSTS; g++)
	{

		if (ghostBlue[g])
			ghostShape.setFillColor(Color::Blue);


		else
			ghostShape.setFillColor(ghostColor[g]);

		ghostShape.setPosition({ ghostCol[g] * TILE + offset,
								 ghostRow[g] * TILE + HUD + offset });

		window.draw(ghostShape);
	}
}

void updateGame()
{
	prevPlayerRow = playerRow;
	prevPlayerCol = playerCol;

	for (int g = 0; g < NUM_GHOSTS; g++)
	{
		prevGhostRow[g] = ghostRow[g];
		prevGhostCol[g] = ghostCol[g];
	}
	movePlayer();
	if (gameState != PLAYING)
		return;

	if (checkCollisions())
		return;
	moveGhosts();
	if (checkCollisions())
		return;

	updateBlueTimer();
}

void resetPositions()
{
	blueTimer = 0;
	playerRow = playerStartRow;
	playerCol = playerStartCol;
	playerDir = NONE;
	keyDir = NONE;
	playerTimer = 0;
	for (int i = 0; i < NUM_GHOSTS; i++)
	{
		ghostRow[i] = ghostStartRow[i];
		ghostCol[i] = ghostStartCol[i];
		ghostDir[i] = NONE;
		ghostTimer[i] = 0;
		ghostBlue[i] = false;
		prevGhostRow[i] = ghostRow[i];
		prevGhostCol[i] = ghostCol[i];
	}
	prevPlayerRow = playerRow;
	prevPlayerCol = playerCol;
}

void startNewGame()
{
	if (!loadMaze())
	{
		cout << "Could not load maze!" << endl;
		return;
	}
	score = 0;
	lives = START_LIVES;
	playerWon = false;
	keyDir = NONE;
	resetPositions();
	gameState = PLAYING;
}
void activateBlueMode()
{
	blueTimer = BLUE_TIME;
	for (int i = 0;i < NUM_GHOSTS;i++)
		ghostBlue[i] = 1;
}
void updateBlueTimer()
{
	if (blueTimer > 0)
		blueTimer--;
	else if (blueTimer == 0)
		for (int i = 0;i < NUM_GHOSTS;i++)
			ghostBlue[i] = 0;
}
void sendGhostHome(int g)
{
	ghostRow[g] = ghostStartRow[g];
	ghostCol[g] = ghostStartCol[g];
	prevGhostRow[g] = ghostRow[g];
	prevGhostCol[g] = ghostCol[g];
	ghostBlue[g] = false;
	ghostDir[g] = NONE;
	ghostTimer[g] = 0;

}
void moveOneGhost(int g)
{
	int options[4], count = getOpenDirs(g, options);
	if (count == 0)
		return;
	if (ghostBlue[g] || g == 1 || g == 3)
		ghostDir[g] = chooseRandomDir(options, count);
	else
		ghostDir[g] = chooseChaserDir(g, options, count);
	if (ghostDir[g] == 1)
		ghostRow[g]--;
	else if (ghostDir[g] == 2)
		ghostRow[g]++;
	else if (ghostDir[g] == 3)
		ghostCol[g]--;
	else if (ghostDir[g] == 4)
		ghostCol[g]++;

}
void moveGhosts()
{
	int speed;
	for (int g = 0; g < NUM_GHOSTS; g++)
	{
		ghostTimer[g]++;
		if (ghostBlue[g])
			speed = BLUE_GHOST_SPEED;
		else
			speed = GHOST_SPEED;
		if (ghostTimer[g] >= speed)
		{
			ghostTimer[g] = 0;
			moveOneGhost(g);
		}

	}
}


void eatPellet() {
	if (maze[playerRow][playerCol] == '.') {
		score += 10;
		pelletsLeft--;
		maze[playerRow][playerCol] = '-';
		if (pelletsLeft == 0) {
			endGame(true);
		}
	}
	if (maze[playerRow][playerCol] == 'o') {
		score += 50;
		pelletsLeft--;
		maze[playerRow][playerCol] = '-';
		activateBlueMode();
		if (pelletsLeft == 0) {
			endGame(true);
		}
	}
}

void drawMenu(RenderWindow& window)
{
	drawText(window, "PAC-MAN", 48, 170, 100, Color::Yellow);
	drawText(window, "New Game", 26, 200, 250,
		menuChoice == MENU_NEW ? Color::Yellow : Color::White);
	drawText(window, "Continue", 26, 200, 300,
		menuChoice == MENU_CONTINUE ? Color::Yellow : Color::White);
	drawText(window, "Exit", 26, 200, 350,
		menuChoice == MENU_EXIT ? Color::Yellow : Color::White);
	if (showNoSaveMsg)
	{
		drawText(window, "No saved game", 20, 170, 420, Color::Red);
	}
}

void handleMenuKey(RenderWindow& window, Keyboard::Key code)
{
	if (code == Keyboard::Key::Down || code == Keyboard::Key::S)
	{
		if (menuChoice < 2)
		{
			menuChoice++;
		}
	}
	if (code == Keyboard::Key::Up || code == Keyboard::Key::W)
	{
		if (menuChoice > 0)
		{
			menuChoice--;
		}
	}
	if (code == Keyboard::Key::Enter)
	{
		if (menuChoice == MENU_NEW)
		{
			startNewGame();
		}
		else if (menuChoice == MENU_EXIT)
		{
			window.close();
		}
	}
}

void handleGameOverKey(Keyboard::Key code)
{
	if (code == Keyboard::Key::Enter)
	{
		gameState = MENU;
		menuChoice = MENU_NEW;
	}
}

void loseLife()
{
	cout << "Lives BEFORE: " << lives << endl;
	lives--;
	cout << "Lives AFTER: " << lives << endl;
	if (lives == 0)
		endGame(false);
	else
		resetPositions();
}
bool checkCollisions()
{
	for (int g = 0; g < NUM_GHOSTS; g++)
	{

		bool sameCell = (playerRow == ghostRow[g] && playerCol == ghostCol[g]);
		bool swapped = (playerRow == prevGhostRow[g] && playerCol == prevGhostCol[g]
			&& ghostRow[g] == prevPlayerRow && ghostCol[g] == prevPlayerCol);

		if (!sameCell && !swapped)
			continue;

		if (ghostBlue[g])
		{
			score += POINTS_GHOST;
			sendGhostHome(g);
		}
		else
		{
			loseLife();
			return true;



		}
	}
	return false;
}

void drawGameOverScreen(RenderWindow& window)
{
	drawHUD(window);
	if (playerWon == true)
	{
		drawText(window, "YOU WIN", 40, 170, 200, Color::Yellow);
	}
	else
	{
		drawText(window, "GAME OVER", 40, 150, 200, Color::Red);
	}
	drawText(window, "FINAL SCORE: " + to_string(score),
		24, 150, 280, Color::White);
	drawText(window, "Press Enter", 20, 200, 350, Color::White);
}

int main()
{
	RenderWindow window(VideoMode({ 570, 680 }), "Pac-Man");
	window.setFramerateLimit(60);

	loadMaze();
	resetPositions();
	ghostColor[0] = Color::Red;
	ghostColor[1] = Color(255, 184, 255);
	ghostColor[2] = Color::Cyan;
	ghostColor[3] = Color(255, 165, 0);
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
		handleinput(window);
		
		if (gameState == PLAYING)
		{
			updateGame();
		}
		if (gameState == GAME_OVER)
		{
			window.clear(Color::Black);
			drawGameOverScreen(window);
			window.display();
		}
		else if (gameState == MENU)
		{
			window.clear(Color::Black);
			drawMenu(window);
			window.display();
		}
		else
		{
			drawGame(window);
		}
	}
	
	return 0;
}