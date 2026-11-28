#include<iostream>
#include<fstream>
#include <SFML/Graphics.hpp>
#include<optional>
#include<string>
#include<cstdlib>
#include<ctime>
#include<vector>
#include<cmath>
#include<cstdint>
using namespace std;
using namespace sf;


//GLOBAL VARIABLES AND CONSTANTS
const int NONE = 0, UP = 1, DOWN = 2, LEFT = 3, RIGHT = 4;
const float TILE = 30.f;
const float HUD = 50.f;
const int PLAYER_SPEED = 8;
const int NUM_GHOSTS = 4;
const int MENU = 0, PLAYING = 1, GAME_OVER = 2;
const int MENU_NEW = 0, MENU_CONTINUE = 1, MENU_EXIT = 2;
const int START_LIVES = 3;
const int POINTS_PELLET = 10, POINTS_POWER = 50, POINTS_GHOST = 200;
const int GHOST_SPEED = 10;
const int BLUE_GHOST_SPEED = 16;
const int BLUE_TIME = 5 * 60;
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
const float WIN_W = 570.f;
const float WIN_H = 680.f;
const float PI_F = 3.14159265f;
const string GAME_TITLE_1 = "NINJA";
const string GAME_TITLE_2 = "TURTLES";
const string TEAM_NAME = "NINJA TURTLES";
const string MEMBER_NAME[3] = { "Rehan Khan", "Hamza Muzzammil", "Faizan Ali" };
const string MEMBER_ROLL[3] = { "26L-0526", "26L-0527", "26L-0516" };
const Color PINK(255, 65, 175);
const Color AQUA(70, 220, 255);
const Color GOLD(255, 205, 70);
const Color turtleBand[4] = { Color(50, 130, 255), Color(170, 100, 240), Color(255, 150, 30), Color(235, 45, 60) };
const string turtleName[3] = { "HAMZA MUZZAMMIL", "REHAN KHAN", "FAIZAN ALI" };
const Color villainBody[4] = { Color(140, 75, 205), Color(245, 120, 178), Color(138, 148, 166), Color(208, 38, 52) };
int frameCount = 0;
Font titleFont;
bool titleFontLoaded = false;
vector<Vertex> fxVerts;
vector<Vertex> floorVerts;
vector<Vertex> wallVerts;
vector<Vertex> menuBgVerts;
bool mazeGfxBuilt = false;
int builtRows = 0, builtCols = 0;
int lastFaceDir = RIGHT;
int dist[100][100];
bool showDistances = false;


Font font;


// FUNCTION PROTOTYPES
bool loadMaze();
bool checkMove(int row, int col, int dir);
void movePlayer();
void showMaze(RenderWindow& window);
void showPlayer(RenderWindow& window);
void getInput(RenderWindow& window);
void update();
void showGame(RenderWindow& window);
void eatPellet();
int getOppDir(int dir);
int getDirs(int g, int options[]);
int getRandomDir(int options[], int count);
int getChaserDir(int g, int options[], int count);
void moveGhost(int g);
void moveGhosts();
void startBlueMode();
void updateBlueTime();
void ghostGoHome(int g);
bool checkCollision();
void lostLife();
void gameEnd(bool won);
void resetPos();
void newGame();
void menuKey(RenderWindow& window, Keyboard::Key code);
void playKey(Keyboard::Key code);
void gameOverKey(Keyboard::Key code);
void showText(RenderWindow& window, const string& str, int size,
    float x, float y, Color color);
void showGhosts(RenderWindow& window);
void showHUD(RenderWindow& window);
void showMenu(RenderWindow& window);
void showGameOver(RenderWindow& window);
void getPelletCount();
void saveGame();
bool loadGame();
void clearSave();
void buildDistanceMap();
int chooseSmartDir(int g, int options[], int count);
void drawDistanceMap(RenderWindow& window);

Color rgba(int r, int g, int b, int a = 255)
{
    return Color((std::uint8_t)r, (std::uint8_t)g, (std::uint8_t)b, (std::uint8_t)a);
}

Color shade(Color c, float k)
{
    int r = (int)(c.r * k), g = (int)(c.g * k), b = (int)(c.b * k);
    if (r > 255) r = 255;
    if (g > 255) g = 255;
    if (b > 255) b = 255;
    return rgba(r, g, b, c.a);
}

//FUNCTION DEFINITIONS

unsigned int hashInt(int a, int b = 0, int c = 0)
{
    unsigned int h = (unsigned int)a * 73856093u ^ (unsigned int)b * 19349663u ^ (unsigned int)c * 83492791u;
    h ^= h >> 13;
    h *= 0x5bd1e995u;
    h ^= h >> 15;
    return h;
}

void dirVec(int dir, float& dx, float& dy)
{
    dx = 0.f;
    dy = 0.f;
    if (dir == UP) dy = -1.f;
    else if (dir == DOWN) dy = 1.f;
    else if (dir == LEFT) dx = -1.f;
    else if (dir == RIGHT) dx = 1.f;
}

void pushVertex(vector<Vertex>& v, float x, float y, Color c)
{
    Vertex p;
    p.position = Vector2f(x, y);
    p.color = c;
    v.push_back(p);
}


void showText(RenderWindow& window, const string& str, int size,
    float x, float y, Color color)
{
    Text text(font, str, size);
    text.setFillColor(color);
    text.setPosition({ x, y });
    window.draw(text);
}

void addTri(vector<Vertex>& v, float x1, float y1, float x2, float y2, float x3, float y3, Color c)
{
    pushVertex(v, x1, y1, c);
    pushVertex(v, x2, y2, c);
    pushVertex(v, x3, y3, c);
}

void addQuad4(vector<Vertex>& v, float x1, float y1, float x2, float y2,
    float x3, float y3, float x4, float y4, Color c)
{
    addTri(v, x1, y1, x2, y2, x3, y3, c);
    addTri(v, x1, y1, x3, y3, x4, y4, c);
}

void addQuad(vector<Vertex>& v, float x, float y, float w, float h, Color c)
{
    addQuad4(v, x, y, x + w, y, x + w, y + h, x, y + h, c);
}

void addQuadGrad(vector<Vertex>& v, float x, float y, float w, float h, Color top, Color bottom)
{
    pushVertex(v, x, y, top);
    pushVertex(v, x + w, y, top);
    pushVertex(v, x, y + h, bottom);
    pushVertex(v, x + w, y, top);
    pushVertex(v, x + w, y + h, bottom);
    pushVertex(v, x, y + h, bottom);
}

void addQuadGradH(vector<Vertex>& v, float x, float y, float w, float h, Color left, Color right)
{
    pushVertex(v, x, y, left);
    pushVertex(v, x + w, y, right);
    pushVertex(v, x, y + h, left);
    pushVertex(v, x + w, y, right);
    pushVertex(v, x + w, y + h, right);
    pushVertex(v, x, y + h, left);
}

void addEllipse(vector<Vertex>& v, float cx, float cy, float rx, float ry, Color c, int seg = 18)
{
    float step = 2.f * PI_F / seg;
    for (int i = 0; i < seg; i++)
    {
        float a0 = i * step, a1 = (i + 1) * step;
        addTri(v, cx, cy, cx + cos(a0) * rx, cy + sin(a0) * ry,
            cx + cos(a1) * rx, cy + sin(a1) * ry, c);
    }
}

void addCircle(vector<Vertex>& v, float cx, float cy, float r, Color c, int seg = 18)
{
    addEllipse(v, cx, cy, r, r, c, seg);
}

void addLine(vector<Vertex>& v, float x1, float y1, float x2, float y2, float thick, Color c)
{
    float dx = x2 - x1, dy = y2 - y1;
    float len = sqrt(dx * dx + dy * dy);
    if (len < 0.001f) return;
    float nx = -dy / len * thick / 2.f, ny = dx / len * thick / 2.f;
    addQuad4(v, x1 + nx, y1 + ny, x2 + nx, y2 + ny, x2 - nx, y2 - ny, x1 - nx, y1 - ny, c);
}

void drawVerts(RenderTarget& target, const vector<Vertex>& v)
{
    if (!v.empty())
        target.draw(v.data(), v.size(), PrimitiveType::Triangles);
}

void drawStyledText(RenderWindow& window, const string& str, int size, float x, float y,
    Color fill, Color outline, float thick, bool centered, bool useTitleFont)
{
    const Font& f = (useTitleFont && titleFontLoaded) ? titleFont : font;
    Text text(f, str, size);
    text.setFillColor(fill);
    text.setOutlineColor(outline);
    text.setOutlineThickness(thick);
    if (centered)
    {
        FloatRect b = text.getLocalBounds();
        text.setOrigin({ b.position.x + b.size.x / 2.f, 0.f });
    }
    text.setPosition({ x, y });
    window.draw(text);
}

int turtleIndexForLives(int livesLeft)
{
    int idx = START_LIVES - livesLeft;
    if (idx < 0) idx = 0;
    return idx % 4;
}


bool isOpenCell(int r, int c)
{
    if (r < 0 || r >= mazeROWS || c < 0 || c >= mazeCOLS) return false;
    return maze[r][c] != '#';
}

void addWallTile(vector<Vertex>& v, int r, int c)
{
    float x0 = c * TILE, y0 = HUD + r * TILE;
    addQuad(v, x0, y0, TILE, TILE, rgba(36, 17, 92));

    bool upOpen = isOpenCell(r - 1, c), downOpen = isOpenCell(r + 1, c);
    bool leftOpen = isOpenCell(r, c - 1), rightOpen = isOpenCell(r, c + 1);

    Color edge = rgba(165, 95, 255);
    Color glow = rgba(165, 95, 255, 55);
    float t = 2.f;
    if (upOpen) { addQuad(v, x0, y0, TILE, t, edge);            addQuad(v, x0, y0 - 3.f, TILE, 3.f, glow); }
    if (downOpen) { addQuad(v, x0, y0 + TILE - t, TILE, t, edge);  addQuad(v, x0, y0 + TILE, TILE, 3.f, glow); }
    if (leftOpen) { addQuad(v, x0, y0, t, TILE, edge);            addQuad(v, x0 - 3.f, y0, 3.f, TILE, glow); }
    if (rightOpen) { addQuad(v, x0 + TILE - t, y0, t, TILE, edge);  addQuad(v, x0 + TILE, y0, 3.f, TILE, glow); }

    if (!upOpen && !leftOpen && isOpenCell(r - 1, c - 1)) addQuad(v, x0, y0, t, t, edge);
    if (!upOpen && !rightOpen && isOpenCell(r - 1, c + 1)) addQuad(v, x0 + TILE - t, y0, t, t, edge);
    if (!downOpen && !leftOpen && isOpenCell(r + 1, c - 1)) addQuad(v, x0, y0 + TILE - t, t, t, edge);
    if (!downOpen && !rightOpen && isOpenCell(r + 1, c + 1)) addQuad(v, x0 + TILE - t, y0 + TILE - t, t, t, edge);
}

void buildMazeGraphics()
{
    floorVerts.clear();
    wallVerts.clear();

    addQuadGrad(floorVerts, 0.f, 0.f, WIN_W, WIN_H, rgba(10, 6, 30), rgba(24, 10, 54));

    for (int r = 0; r < mazeROWS; r++)
        for (int c = 0; c < mazeCOLS; c++)
            if (maze[r][c] == '#')
                addWallTile(wallVerts, r, c);

    mazeGfxBuilt = true;
    builtRows = mazeROWS;
    builtCols = mazeCOLS;
}

void addPizza(vector<Vertex>& v, float cx, float cy, float s, float rotDeg)
{
    float a = rotDeg * PI_F / 180.f, ca = cos(a), sa = sin(a);
    auto P = [&](float x, float y) { return Vector2f(cx + (x * ca - y * sa) * s, cy + (x * sa + y * ca) * s); };

    Vector2f o1 = P(-6.2f, -5.2f), o2 = P(6.2f, -5.2f), o3 = P(0.f, 8.2f);
    addTri(v, o1.x, o1.y, o2.x, o2.y, o3.x, o3.y, rgba(214, 120, 30));
    Vector2f c1 = P(-5.2f, -4.4f), c2 = P(5.2f, -4.4f), c3 = P(0.f, 6.4f);
    addTri(v, c1.x, c1.y, c2.x, c2.y, c3.x, c3.y, rgba(255, 208, 70));
    Vector2f k1 = P(-6.4f, -6.2f), k2 = P(6.4f, -6.2f), k3 = P(6.0f, -3.2f), k4 = P(-6.0f, -3.2f);
    addQuad4(v, k1.x, k1.y, k2.x, k2.y, k3.x, k3.y, k4.x, k4.y, rgba(214, 146, 66));
    Vector2f p1 = P(-1.8f, -0.8f), p2 = P(1.5f, 2.2f);
    addCircle(v, p1.x, p1.y, 1.5f * s, rgba(205, 45, 40), 8);
    addCircle(v, p2.x, p2.y, 1.3f * s, rgba(205, 45, 40), 8);
}

void addMutagen(vector<Vertex>& v, float cx, float cy, int seed)
{
    float pulse = 0.5f + 0.5f * sin(frameCount * 0.12f);
    float s = 1.f + 0.07f * pulse;

    addCircle(v, cx, cy, 15.f * s, rgba(90, 255, 90, (int)(16 + 22 * pulse)), 20);
    addCircle(v, cx, cy, 11.f * s, rgba(90, 255, 90, (int)(30 + 30 * pulse)), 20);

    addQuadGrad(v, cx - 5.f * s, cy - 6.f * s, 10.f * s, 13.f * s, rgba(150, 255, 110), rgba(30, 190, 60));
    addQuad(v, cx - 6.f * s, cy - 9.f * s, 12.f * s, 3.5f * s, rgba(125, 132, 140));
    addQuad(v, cx - 6.f * s, cy - 6.2f * s, 12.f * s, 0.8f * s, rgba(70, 76, 84));
    addQuad(v, cx - 6.f * s, cy + 7.f * s, 12.f * s, 3.f * s, rgba(90, 98, 105));
    addQuad(v, cx - 3.6f * s, cy - 5.f * s, 1.8f * s, 11.f * s, rgba(255, 255, 255, 120));
}

void addTurtle(vector<Vertex>& v, float cx, float cy, float s, Color band, int face, float mouth)
{
    float fdx = 0.f, fdy = 0.f;
    dirVec(face, fdx, fdy);

    addEllipse(v, cx, cy + 11.5f * s, 9.5f * s, 2.8f * s, rgba(0, 0, 0, 90), 14);

    float tdx = -fdx, tdy = -fdy;
    if (face == NONE) { tdx = -1.f; tdy = 0.f; }
    for (int k = 0; k < 2; k++)
    {
        float ang = sin(frameCount * 0.3f + k * 1.8f) * 0.45f + (k == 0 ? 0.30f : -0.30f);
        float ca = cos(ang), sa = sin(ang);
        float dx = tdx * ca - tdy * sa, dy = tdx * sa + tdy * ca;
        float px = -dy, py = dx;
        float bx = cx + tdx * 7.f * s, by = cy + tdy * 7.f * s - 1.5f * s;
        float tx = bx + dx * 7.5f * s, ty = by + dy * 7.5f * s;
        Color tc = (k == 0) ? band : shade(band, 0.78f);
        addQuad4(v, bx + px * 1.9f * s, by + py * 1.9f * s, tx + px * 1.f * s, ty + py * 1.f * s,
            tx - px * 1.f * s, ty - py * 1.f * s, bx - px * 1.9f * s, by - py * 1.9f * s, tc);
    }

    addCircle(v, cx, cy, 12.2f * s, rgba(28, 70, 28), 24);
    addCircle(v, cx, cy, 11.f * s, rgba(96, 185, 66), 24);
    addEllipse(v, cx - 3.5f * s, cy - 7.4f * s, 4.2f * s, 2.1f * s, rgba(175, 235, 125, 150), 12);

    addQuadGrad(v, cx - 11.2f * s, cy - 5.6f * s, 22.4f * s, 8.2f * s, shade(band, 1.18f), shade(band, 0.75f));
    addQuad(v, cx - 11.2f * s, cy - 5.6f * s, 22.4f * s, 0.8f * s, shade(band, 0.55f));
    addQuad(v, cx - 11.2f * s, cy + 1.8f * s, 22.4f * s, 0.8f * s, shade(band, 0.55f));

    for (int side = -1; side <= 1; side += 2)
    {
        float ex = cx + side * 4.4f * s + fdx * 1.0f * s;
        float ey = cy - 1.6f * s + fdy * 1.0f * s;
        addEllipse(v, ex, ey, 3.4f * s, 3.1f * s, rgba(255, 255, 255), 14);
        addCircle(v, ex + fdx * 1.3f * s, ey + fdy * 1.3f * s, 1.6f * s, rgba(15, 15, 20), 10);
    }

    float mx = cx + fdx * 1.6f * s, my = cy + 6.3f * s + fdy * 1.2f * s;
    float mry = (0.9f + 2.3f * mouth) * s;
    addEllipse(v, mx, my, 3.8f * s, mry, rgba(40, 25, 25), 14);
    if (mouth > 0.45f)
        addEllipse(v, mx, my + mry * 0.35f, 2.3f * s, mry * 0.5f, rgba(220, 90, 100), 10);
}

void addVillain(vector<Vertex>& v, float cx, float cy, float s, int type, bool scared,
    bool flash, int dir, int phase)
{
    float dfx = 0.f, dfy = 0.f;
    dirVec(dir, dfx, dfy);

    addEllipse(v, cx, cy + 11.5f * s, 9.5f * s, 2.8f * s, rgba(0, 0, 0, 90), 14);

    Color body = villainBody[type % 4];
    if (scared) body = flash ? rgba(240, 240, 250) : rgba(55, 105, 255);
    Color bodyDark = shade(body, 0.70f);
    float top = cy - 1.5f * s;

    if (!scared)
    {
        if (type == 0)
        {
            Color sp = rgba(205, 212, 225);
            addTri(v, cx - 3.f * s, top - 10.f * s, cx + 3.f * s, top - 10.f * s, cx, top - 17.f * s, sp);
            addTri(v, cx - 9.f * s, top - 6.f * s, cx - 4.f * s, top - 10.5f * s, cx - 10.5f * s, top - 14.f * s, sp);
            addTri(v, cx + 9.f * s, top - 6.f * s, cx + 4.f * s, top - 10.5f * s, cx + 10.5f * s, top - 14.f * s, sp);
        }
        else if (type == 1)
        {
            for (int i = 0; i < 4; i++)
            {
                float bx = cx + (-4.5f + 3.f * i) * s;
                float apexY = top - ((i == 1 || i == 2) ? 17.5f : 15.5f) * s;
                addTri(v, bx - 1.9f * s, top - 9.5f * s, bx + 1.9f * s, top - 9.5f * s,
                    bx + (i - 1.5f) * 0.8f * s, apexY, (i % 2 == 0) ? rgba(255, 228, 90) : rgba(255, 176, 50));
            }
        }
        else if (type == 2)
        {
            for (int side = -1; side <= 1; side += 2)
            {
                addCircle(v, cx + side * 9.3f * s, top - 8.5f * s, 3.3f * s, body, 12);
                addCircle(v, cx + side * 9.3f * s, top - 8.5f * s, 1.6f * s, rgba(230, 150, 160), 10);
            }
        }
    }

    addCircle(v, cx, top, 11.f * s, body, 24);
    addQuadGrad(v, cx - 11.f * s, top, 22.f * s, 8.5f * s, body, bodyDark);
    for (int i = 0; i < 3; i++)
        addCircle(v, cx + (i - 1) * 7.3f * s, cy + 7.f * s + sin(frameCount * 0.3f + i * 2.1f + phase) * 1.f * s,
            3.9f * s, bodyDark, 10);
    addEllipse(v, cx - 4.f * s, top - 7.f * s, 3.8f * s, 1.8f * s, rgba(255, 255, 255, 55), 10);

    if (scared)
    {
        Color eyeC = flash ? rgba(220, 50, 50) : rgba(255, 235, 200);
        addCircle(v, cx - 3.8f * s, top - 1.5f * s, 2.3f * s, eyeC, 10);
        addCircle(v, cx + 3.8f * s, top - 1.5f * s, 2.3f * s, eyeC, 10);
        for (int i = 0; i < 6; i++)
        {
            float x1 = cx + (-6.f + 2.f * i) * s, x2 = x1 + 2.f * s;
            float y1 = top + (i % 2 == 0 ? 4.5f : 6.5f) * s;
            float y2 = top + (i % 2 == 0 ? 6.5f : 4.5f) * s;
            addLine(v, x1, y1, x2, y2, 1.4f * s, eyeC);
        }
        return;
    }

    if (type == 0)
    {
        addEllipse(v, cx, top - 1.2f * s, 9.2f * s, 7.2f * s, rgba(95, 100, 118), 20);
        addEllipse(v, cx, top - 1.2f * s, 8.4f * s, 6.4f * s, rgba(200, 207, 220), 20);
        for (int side = -1; side <= 1; side += 2)
        {
            addEllipse(v, cx + side * 3.9f * s, top - 2.4f * s, 2.9f * s, 1.9f * s, rgba(255, 60, 40, 110), 12);
            addEllipse(v, cx + side * 3.9f * s, top - 2.4f * s, 2.0f * s, 1.2f * s, rgba(255, 70, 50), 10);
            addLine(v, cx + side * 7.4f * s, top - 6.4f * s, cx + side * 1.f * s, top - 3.8f * s, 1.8f * s, rgba(40, 30, 50));
        }
        addQuad(v, cx - 3.5f * s, top + 2.4f * s, 7.f * s, 1.1f * s, rgba(60, 60, 80));
    }
    else if (type == 1)
    {
        addEllipse(v, cx, top + 1.8f * s, 5.4f * s, 3.6f * s, rgba(222, 92, 152), 14);
        for (int side = -1; side <= 1; side += 2)
        {
            addCircle(v, cx + side * 1.9f * s, top + 1.8f * s, 0.9f * s, rgba(90, 20, 60), 8);
            addTri(v, cx + side * 2.6f * s, top + 3.2f * s, cx + side * 4.2f * s, top + 3.2f * s,
                cx + side * 3.6f * s, top - 0.2f * s, rgba(255, 255, 240));
        }
        addQuad(v, cx - 9.2f * s, top - 6.2f * s, 18.4f * s, 1.3f * s, rgba(10, 10, 14));
        for (int side = -1; side <= 1; side += 2)
        {
            addEllipse(v, cx + side * 4.3f * s, top - 3.6f * s, 3.9f * s, 2.8f * s, rgba(10, 10, 14), 14);
            addEllipse(v, cx + side * 3.2f * s, top - 4.6f * s, 1.1f * s, 0.7f * s, rgba(255, 255, 255, 170), 8);
        }
    }
    else
    {
        Color maskC = (type == 2) ? rgba(44, 48, 62) : rgba(20, 20, 28);
        addQuad(v, cx - 8.8f * s, top - 6.6f * s, 17.6f * s, 6.6f * s, maskC);
        if (type == 2)
            addEllipse(v, cx, top + 2.4f * s, 6.f * s, 3.4f * s, rgba(168, 176, 190), 14);
        for (int side = -1; side <= 1; side += 2)
        {
            float ex = cx + side * 3.9f * s, ey = top - 3.4f * s;
            addEllipse(v, ex, ey, 2.5f * s, 2.2f * s, rgba(255, 255, 255), 12);
            addCircle(v, ex + dfx * 1.f * s, ey + dfy * 1.f * s, 1.2f * s, rgba(10, 10, 14), 8);
            addTri(v, cx + side * 6.8f * s, top - 6.f * s, cx + side * 1.f * s, top - 6.f * s,
                cx + side * 1.f * s, top - 3.2f * s, maskC);
        }
        if (type == 2)
        {
            addTri(v, cx - 2.6f * s, top + 2.6f * s, cx + 2.6f * s, top + 2.6f * s, cx, top - 3.2f * s, rgba(236, 226, 196));
            addTri(v, cx, top - 3.2f * s, cx + 2.6f * s, top + 2.6f * s, cx, top + 2.6f * s, rgba(200, 188, 150));
            for (int side = -1; side <= 1; side += 2)
                addCircle(v, cx + side * 2.3f * s, top + 3.1f * s, 0.8f * s, rgba(60, 60, 70), 8);
        }
    }
}


void addEllipseRing(vector<Vertex>& v, float cx, float cy, float rx, float ry, float thick, Color c, int seg)
{
    float step = 2.f * PI_F / seg;
    for (int i = 0; i < seg; i++)
        addLine(v, cx + cos(i * step) * rx, cy + sin(i * step) * ry,
            cx + cos((i + 1) * step) * rx, cy + sin((i + 1) * step) * ry, thick, c);
}

void buildMenuBackdrop()
{
    menuBgVerts.clear();
    addQuadGrad(menuBgVerts, 0.f, 0.f, WIN_W, WIN_H, rgba(12, 6, 38), rgba(58, 14, 92));
    addQuadGrad(menuBgVerts, 0.f, WIN_H - 280.f, WIN_W, 280.f, rgba(255, 65, 175, 0), rgba(255, 65, 175, 60));

    addCircle(menuBgVerts, 505.f, 215.f, 26.f, rgba(95, 45, 200), 36);
    addEllipse(menuBgVerts, 497.f, 207.f, 13.f, 9.f, rgba(140, 95, 240, 140), 20);
    addEllipseRing(menuBgVerts, 505.f, 215.f, 47.f, 10.f, 3.f, rgba(255, 65, 175, 220), 48);

    addCircle(menuBgVerts, 42.f, 480.f, 15.f, rgba(255, 150, 70), 28);
    addCircle(menuBgVerts, 37.f, 475.f, 7.f, rgba(255, 205, 140, 140), 16);

    addQuadGrad(menuBgVerts, 0.f, 0.f, WIN_W, 90.f, rgba(0, 0, 0, 120), rgba(0, 0, 0, 0));
    addQuadGradH(menuBgVerts, 0.f, 0.f, 90.f, WIN_H, rgba(0, 0, 0, 110), rgba(0, 0, 0, 0));
    addQuadGradH(menuBgVerts, WIN_W - 90.f, 0.f, 90.f, WIN_H, rgba(0, 0, 0, 0), rgba(0, 0, 0, 110));
}

void drawNeonBackdrop(RenderWindow& window)
{
    if (menuBgVerts.empty())
        buildMenuBackdrop();
    drawVerts(window, menuBgVerts);

    fxVerts.clear();

    float pulse = 0.5f + 0.5f * sin(frameCount * 0.04f);
    addCircle(fxVerts, WIN_W / 2.f, 130.f, 210.f, rgba(255, 65, 175, (int)(10 + 6 * pulse)), 40);

    for (int i = 0; i < 40; i++)
    {
        float x = (float)(hashInt(i, 1) % 570);
        float y = (float)(hashInt(i, 2) % 640);
        float r = 0.8f + (hashInt(i, 3) % 3) * 0.5f;
        int a = (int)(110 + 120 * (0.5f + 0.5f * sin(frameCount * 0.05f + i * 1.7f)));
        addCircle(fxVerts, x, y, r, (i % 3 == 0) ? rgba(70, 220, 255, a) : rgba(255, 255, 255, a), 6);
    }
    for (int i = 0; i < 5; i++)
    {
        float x = 30.f + (float)(hashInt(i, 8) % 510);
        float y = 20.f + (float)(hashInt(i, 9) % 560);
        float k = 3.f + 2.f * (0.5f + 0.5f * sin(frameCount * 0.06f + i * 2.f));
        addLine(fxVerts, x - k, y, x + k, y, 1.2f, rgba(255, 255, 255, 200));
        addLine(fxVerts, x, y - k, x, y + k, 1.2f, rgba(255, 255, 255, 200));
    }
    drawVerts(window, fxVerts);
    fxVerts.clear();
}

void showMaze(RenderWindow& window)
{
    if (!mazeGfxBuilt || builtRows != mazeROWS || builtCols != mazeCOLS)
        buildMazeGraphics();

    drawVerts(window, floorVerts);
    drawVerts(window, wallVerts);

    fxVerts.clear();
    for (int i = 0; i < mazeROWS; i++)
    {
        for (int j = 0; j < mazeCOLS; j++)
        {
            float cx = j * TILE + TILE / 2.f, cy = i * TILE + HUD + TILE / 2.f;
            if (maze[i][j] == '.')
                addPizza(fxVerts, cx, cy, 0.85f, 0.f);
            else if (maze[i][j] == 'o')
                addMutagen(fxVerts, cx, cy, i * 31 + j);
        }
    }
    drawVerts(window, fxVerts);
    fxVerts.clear();
}

void showPlayer(RenderWindow& window)
{
    if (playerDir != NONE) lastFaceDir = playerDir;
    float cx = playerCol * TILE + TILE / 2.f;
    float cy = playerRow * TILE + HUD + TILE / 2.f;
    float mouth = (playerDir != NONE) ? 0.5f + 0.5f * sin(frameCount * 0.45f) : 0.15f;

    fxVerts.clear();
    addTurtle(fxVerts, cx, cy, 1.f, turtleBand[turtleIndexForLives(lives)], lastFaceDir, mouth);
    drawVerts(window, fxVerts);
    fxVerts.clear();
}

void showGhosts(RenderWindow& window)
{
    fxVerts.clear();
    for (int g = 0; g < NUM_GHOSTS; g++)
    {
        float cx = ghostCol[g] * TILE + TILE / 2.f;
        float cy = ghostRow[g] * TILE + HUD + TILE / 2.f;
        bool scared = ghostBlue[g];
        bool flash = scared && blueTimer > 0 && blueTimer < 90 && ((frameCount / 8) % 2 == 0);
        float bob = sin(frameCount * 0.2f + g * 1.3f) * 0.8f;
        addVillain(fxVerts, cx, cy + bob, 1.f, g, scared, flash, ghostDir[g], g);
    }
    drawVerts(window, fxVerts);
    fxVerts.clear();
}

void showHUD(RenderWindow& window)
{
    fxVerts.clear();
    addQuadGrad(fxVerts, 0.f, 0.f, WIN_W, HUD, rgba(34, 16, 82), rgba(12, 6, 34));
    addQuad(fxVerts, 0.f, HUD - 3.f, WIN_W, 2.f, rgba(165, 95, 255));
    addQuad(fxVerts, 0.f, HUD - 1.f, WIN_W, 1.f, rgba(255, 65, 175, 160));

    int cur = turtleIndexForLives(lives);
    for (int i = 0; i < lives; i++)
        addTurtle(fxVerts, 462.f + i * 30.f, 25.f, 0.85f, turtleBand[(cur + i) % 4], RIGHT, 0.25f);
    drawVerts(window, fxVerts);
    fxVerts.clear();

    showText(window, "SCORE", 13, 14, 3, AQUA);
    drawStyledText(window, to_string(score), 26, 14, 14, GOLD, Color::Black, 2.f, false, true);

    drawStyledText(window, TEAM_NAME, 21, WIN_W / 2.f - 15.f, 1, Color::White, Color(90, 20, 90), 2.f, true, true);
    if (lives > 0)
        drawStyledText(window, turtleName[turtleIndexForLives(lives)], 12, WIN_W / 2.f - 15.f, 29,
            turtleBand[turtleIndexForLives(lives)], Color::Black, 1.5f, true, true);

    showText(window, "LIVES", 14, 405, 16, AQUA);
}

void showMenu(RenderWindow& window)
{
    drawNeonBackdrop(window);

    fxVerts.clear();
    for (int i = 0; i < 3; i++)
    {
        float x = 100.f + i * 185.f;
        float y = 282.f + sin(frameCount * 0.1f + i * 1.3f) * 4.f;
        addTurtle(fxVerts, x, y, 2.3f, turtleBand[i], NONE, 0.5f + 0.5f * sin(frameCount * 0.1f + i));
    }

    const float rowY[3] = { 398.f, 444.f, 490.f };
    float pulse = 0.5f + 0.5f * sin(frameCount * 0.12f);
    float by = rowY[menuChoice];
    int a = (int)(55 + 35 * pulse);
    addQuadGradH(fxVerts, 105.f, by, 180.f, 40.f, rgba(255, 65, 175, 0), rgba(255, 65, 175, a));
    addQuadGradH(fxVerts, 285.f, by, 180.f, 40.f, rgba(255, 65, 175, a), rgba(255, 65, 175, 0));
    addQuad(fxVerts, 125.f, by, 320.f, 2.f, rgba(255, 65, 175, 200));
    addQuad(fxVerts, 125.f, by + 38.f, 320.f, 2.f, rgba(255, 65, 175, 200));
    addPizza(fxVerts, 142.f + sin(frameCount * 0.15f) * 4.f, by + 20.f, 1.4f, -90.f);
    drawVerts(window, fxVerts);
    fxVerts.clear();

    float bob = sin(frameCount * 0.05f) * 2.f;
    drawStyledText(window, GAME_TITLE_1, 84, WIN_W / 2.f + 4.f, 24.f + bob + 5.f, Color(90, 30, 170), Color(90, 30, 170), 5.f, true, true);
    drawStyledText(window, GAME_TITLE_1, 84, WIN_W / 2.f, 24.f + bob, Color::White, PINK, 5.f, true, true);
    drawStyledText(window, GAME_TITLE_2, 84, WIN_W / 2.f + 4.f, 98.f + bob + 5.f, Color(90, 30, 170), Color(90, 30, 170), 5.f, true, true);
    drawStyledText(window, GAME_TITLE_2, 84, WIN_W / 2.f, 98.f + bob, Color(130, 240, 100), PINK, 5.f, true, true);
    drawStyledText(window, "P A C - M A N", 30, WIN_W / 2.f, 188.f, AQUA, Color(20, 10, 50), 3.f, true, true);

    for (int i = 0; i < 3; i++)
    {
        float x = 100.f + i * 185.f;
        drawStyledText(window, MEMBER_NAME[i], 20, x, 326.f, Color::White, Color(20, 10, 50), 3.f, true, true);
        drawStyledText(window, MEMBER_ROLL[i], 17, x, 352.f, AQUA, Color(20, 10, 50), 2.f, true, true);
    }

    const char* labels[3] = { "NEW GAME", "CONTINUE", "EXIT" };
    for (int i = 0; i < 3; i++)
    {
        bool chosen = (menuChoice == i);
        drawStyledText(window, labels[i], 28, WIN_W / 2.f, rowY[i] + 2.f,
            chosen ? Color::White : Color(190, 175, 235), chosen ? PINK : Color(20, 10, 50), chosen ? 3.f : 2.f, true, true);
    }

    drawStyledText(window, "W / S  or  UP / DOWN    -    ENTER to choose", 15, WIN_W / 2.f, 548.f,
        Color(190, 175, 235), Color(20, 10, 50), 1.f, true, false);

    if (showNoSaveMsg)
        drawStyledText(window, "No saved game", 22, WIN_W / 2.f, 576.f, Color(255, 90, 110), Color::Black, 2.f, true, true);
}

void showGameOver(RenderWindow& window)
{
    drawNeonBackdrop(window);

    fxVerts.clear();
    if (playerWon)
    {
        for (int i = 0; i < 10; i++)
        {
            float x = (float)(hashInt(i, 11) % 570);
            float speed = 1.2f + (hashInt(i, 12) % 10) * 0.25f;
            float y = fmod(frameCount * speed + (float)(hashInt(i, 13) % 760), 760.f) - 40.f;
            addPizza(fxVerts, x, y, 1.1f, frameCount * (2.f + (i % 5)) + i * 40.f);
        }
        for (int i = 0; i < 3; i++)
        {
            float x = 100.f + i * 185.f;
            float y = 320.f - fabs(sin(frameCount * 0.12f + i * 0.9f)) * 22.f;
            addTurtle(fxVerts, x, y, 2.3f, turtleBand[i], NONE, 1.f);
        }
    }
    else
    {
        for (int i = 0; i < 4; i++)
        {
            float x = 95.f + i * 127.f;
            float y = 320.f + sin(frameCount * 0.15f + i * 1.1f) * 6.f;
            addVillain(fxVerts, x, y, 2.2f, i, false, false, DOWN, i);
        }
    }
    drawVerts(window, fxVerts);
    fxVerts.clear();
    showHUD(window);

    if (playerWon == true)
    {
        drawStyledText(window, "COWABUNGA!", 64, WIN_W / 2.f, 70.f, Color(130, 240, 100), PINK, 5.f, true, true);
        drawStyledText(window, "YOU WIN", 50, WIN_W / 2.f, 150.f, GOLD, Color(20, 10, 50), 4.f, true, true);
    }
    else
    {
        drawStyledText(window, "GAME OVER", 76, WIN_W / 2.f, 70.f, Color(255, 80, 100), Color(20, 10, 50), 5.f, true, true);
        drawStyledText(window, "The Foot Clan got you!", 26, WIN_W / 2.f, 170.f, Color(225, 205, 245), Color(20, 10, 50), 3.f, true, true);
    }

    drawStyledText(window, "FINAL SCORE: " + to_string(score), 36, WIN_W / 2.f, 425.f,
        GOLD, Color(20, 10, 50), 4.f, true, true);

    if ((frameCount / 30) % 2 == 0)
        drawStyledText(window, "Press Enter", 24, WIN_W / 2.f, 490.f, Color::White, PINK, 3.f, true, true);
}

void showGame(RenderWindow& window)
{
    window.clear(Color::Black);
    frameCount++;

    switch (gameState)
    {
    case PLAYING:
        showMaze(window);
        drawDistanceMap(window);
        showGhosts(window);
        showPlayer(window);
        showHUD(window);
        break;

    case MENU:
        showMenu(window);
        break;

    case GAME_OVER:
        showGameOver(window);
        break;
    }

    window.display();
}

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

bool checkMove(int row, int col, int dir)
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

int getOppDir(int dir)
{
    if (dir == UP)
        return DOWN;
    else if (dir == DOWN)
        return UP;
    else if (dir == LEFT)
        return RIGHT;
    else if (dir == RIGHT)
        return LEFT;
    else
        return NONE;
}

int getDirs(int g, int options[])
{
    int order[4] = { UP, LEFT, DOWN, RIGHT };
    int count = 0;
    for (int i = 0; i < 4; i++)
    {
        int d = order[i];
        if (checkMove(ghostRow[g], ghostCol[g], d) && d != getOppDir(ghostDir[g]))
            options[count++] = d;
    }
    if (count == 0)
    {
        int back = getOppDir(ghostDir[g]);
        if (checkMove(ghostRow[g], ghostCol[g], back))
            options[count++] = back;
    }
    return count;
}

int getRandomDir(int options[], int count)
{
    int index = rand() % count;
    return options[index];

}

void getPelletCount()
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

void lostLife()
{
    lives--;
    if (lives == 0)
        gameEnd(false);
    else
        resetPos();
}

void saveGame()
{
    ofstream file("savegame.txt");
    file << score << " " << lives << endl;
    file << playerRow << " " << playerCol << endl;
    for (int g = 0;g < NUM_GHOSTS;g++) {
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

void clearSave()
{
    ofstream file("savegame.txt");
}

bool loadGame()
{
    ifstream file("savegame.txt");

    if (!file)
        return false;

    if (!(file >> score >> lives))
        return false;

    if (!(file >> playerRow >> playerCol))
        return false;

    for (int g = 0; g < NUM_GHOSTS; g++)
    {
        if (!(file >> ghostRow[g] >> ghostCol[g]))
            return false;
    }

    for (int i = 0; i < mazeROWS; i++)
    {
        for (int j = 0; j < mazeCOLS; j++)
        {
            if (!(file >> maze[i][j]))
                return false;
        }
    }

    getPelletCount();

    for (int g = 0; g < NUM_GHOSTS; g++)
    {
        ghostDir[g] = NONE;
        ghostTimer[g] = 0;
        ghostBlue[g] = false;
    }

    playerDir = NONE;
    blueTimer = 0;
    keyDir = NONE;
    playerTimer = 0;
    playerWon = false;

    prevPlayerRow = playerRow;
    prevPlayerCol = playerCol;

    for (int g = 0; g < NUM_GHOSTS; g++)
    {
        prevGhostRow[g] = ghostRow[g];
        prevGhostCol[g] = ghostCol[g];
    }

    buildDistanceMap();

    return true;
}

void movePlayer()
{
    playerTimer++;
    if (playerTimer < PLAYER_SPEED)
        return;
    playerTimer = 0;

    if (checkMove(playerRow, playerCol, keyDir))
        playerDir = keyDir;

    if (checkMove(playerRow, playerCol, playerDir))
    {
        if (playerDir == UP) playerRow--;
        else if (playerDir == DOWN) playerRow++;
        else if (playerDir == LEFT) playerCol--;
        else if (playerDir == RIGHT) playerCol++;
        eatPellet();
        buildDistanceMap();
    }
    else
    {
        playerDir = NONE;
    }
}

void playKey(Keyboard::Key code)
{
    if (code == Keyboard::Key::Up || code == Keyboard::Key::W)
        keyDir = UP;
    else if (code == Keyboard::Key::Down || code == Keyboard::Key::S)
        keyDir = DOWN;
    else if (code == Keyboard::Key::Left || code == Keyboard::Key::A)
        keyDir = LEFT;
    else if (code == Keyboard::Key::Right || code == Keyboard::Key::D)
        keyDir = RIGHT;
    else if (code == Keyboard::Key::M)
        showDistances = !showDistances;

    if (gameState == PLAYING && code == Keyboard::Key::Escape)
    {
        saveGame();
        gameState = MENU;
        menuChoice = MENU_NEW;
        showNoSaveMsg = false;
        return;
    }
}

void getInput(RenderWindow& window)
{
    while (const optional event = window.pollEvent())
    {
        if (event->is<Event::Closed>())
        {
            window.close();
        }
        else if (const auto* key = event->getIf<Event::KeyPressed>())
        {
            switch (gameState)
            {
            case MENU:
                menuKey(window, key->code);
                break;
            case PLAYING:
                playKey(key->code);
                break;
            case GAME_OVER:
                gameOverKey(key->code);
                break;
            }
        }
    }
}
int getChaserDir(int g, int options[], int count)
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


void buildDistanceMap()
{

    for (int r = 0; r < mazeROWS; r++)
        for (int c = 0; c < mazeCOLS; c++)
            dist[r][c] = 999;


    dist[playerRow][playerCol] = 0;


    int order[4] = { UP, LEFT, DOWN, RIGHT };
    bool changed = true;
    while (changed)
    {
        changed = false;
        for (int r = 0; r < mazeROWS; r++)
        {
            for (int c = 0; c < mazeCOLS; c++)
            {
                if (maze[r][c] == '#')
                    continue;

                for (int i = 0; i < 4; i++)
                {
                    if (!checkMove(r, c, order[i]))
                        continue;

                    int nr = r, nc = c;
                    if (order[i] == UP) nr--;
                    else if (order[i] == DOWN) nr++;
                    else if (order[i] == LEFT) nc--;
                    else if (order[i] == RIGHT) nc++;

                    if (dist[nr][nc] + 1 < dist[r][c])
                    {
                        dist[r][c] = dist[nr][nc] + 1;
                        changed = true;
                    }
                }
            }
        }
    }
}


int chooseSmartDir(int g, int options[], int count)
{
    int best = 0;
    int bestDist = 0;
    for (int i = 0; i < count; i++)
    {
        int r = ghostRow[g], c = ghostCol[g];
        if (options[i] == UP) r--;
        else if (options[i] == DOWN) r++;
        else if (options[i] == LEFT) c--;
        else if (options[i] == RIGHT) c++;


        if (i == 0 || dist[r][c] < bestDist)
        {
            best = i;
            bestDist = dist[r][c];
        }
    }
    return options[best];
}

void drawDistanceMap(RenderWindow& window)
{
    if (!showDistances)
        return;

    for (int i = 0; i < mazeROWS; i++)
    {
        for (int j = 0; j < mazeCOLS; j++)
        {
            if (maze[i][j] == '#' || dist[i][j] >= 999)
                continue;

            float cx = j * TILE + TILE / 2.f;
            float cy = i * TILE + HUD + TILE / 2.f;
            drawStyledText(window, to_string(dist[i][j]), 12, cx, cy - 8.f,
                Color::White, Color::Black, 1.f, true, false);
        }
    }
}

void gameEnd(bool won)
{
    playerWon = won;
    gameState = GAME_OVER;
    clearSave();
}



void update()
{
    switch (gameState)
    {
    case PLAYING:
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

        if (checkCollision())
            return;

        moveGhosts();

        if (checkCollision())
            return;

        updateBlueTime();
        break;
    }

    case MENU:
    case GAME_OVER:
        break;
    }
}



void resetPos()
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
    buildDistanceMap();
}

void newGame()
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
    resetPos();
    gameState = PLAYING;
}
void startBlueMode()
{
    blueTimer = BLUE_TIME;
    for (int i = 0;i < NUM_GHOSTS;i++)
        ghostBlue[i] = true;
}
void updateBlueTime()
{
    if (blueTimer > 0)
        blueTimer--;
    else if (blueTimer == 0)
        for (int i = 0;i < NUM_GHOSTS;i++)
            ghostBlue[i] = false;
}
void ghostGoHome(int g)
{
    ghostRow[g] = ghostStartRow[g];
    ghostCol[g] = ghostStartCol[g];
    prevGhostRow[g] = ghostRow[g];
    prevGhostCol[g] = ghostCol[g];
    ghostBlue[g] = false;
    ghostDir[g] = NONE;
    ghostTimer[g] = 0;

}
void moveGhost(int g)
{
    int options[4], count = getDirs(g, options);
    if (count == 0)
        return;
    if (ghostBlue[g] || g == 1 || g == 3)
        ghostDir[g] = getRandomDir(options, count);
    else if (g == 0)
        ghostDir[g] = chooseSmartDir(g, options, count);
    else
        ghostDir[g] = getChaserDir(g, options, count);
    if (ghostDir[g] == UP)
        ghostRow[g]--;
    else if (ghostDir[g] == DOWN)
        ghostRow[g]++;
    else if (ghostDir[g] == LEFT)
        ghostCol[g]--;
    else if (ghostDir[g] == RIGHT)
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
            moveGhost(g);
        }

    }
}


void eatPellet() {
    if (maze[playerRow][playerCol] == '.') {
        score += POINTS_PELLET;
        pelletsLeft--;
        maze[playerRow][playerCol] = '-';
        if (pelletsLeft == 0) {
            gameEnd(true);
        }
    }
    if (maze[playerRow][playerCol] == 'o') {
        score += POINTS_POWER;
        pelletsLeft--;
        maze[playerRow][playerCol] = '-';
        startBlueMode();
        if (pelletsLeft == 0) {
            gameEnd(true);
        }
    }
}


void menuKey(RenderWindow& window, Keyboard::Key code)
{
    if (code == Keyboard::Key::Down || code == Keyboard::Key::S)
    {
        if (menuChoice < 2)
            menuChoice++;
        showNoSaveMsg = false;
    }
    if (code == Keyboard::Key::Up || code == Keyboard::Key::W)
    {
        if (menuChoice > 0)
            menuChoice--;
        showNoSaveMsg = false;
    }
    if (code == Keyboard::Key::Enter)
    {
        if (menuChoice == MENU_NEW)
        {
            newGame();
        }
        else if (menuChoice == MENU_CONTINUE)
        {
            if (loadGame())
                gameState = PLAYING;
            else
                showNoSaveMsg = true;
        }
        else if (menuChoice == MENU_EXIT)
        {
            window.close();
        }
    }
}

void gameOverKey(Keyboard::Key code)
{
    if (code == Keyboard::Key::Enter)
    {
        gameState = MENU;
        menuChoice = MENU_NEW;
    }
}

bool checkCollision()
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
            ghostGoHome(g);
        }
        else
        {
            lostLife();
            return true;



        }
    }
    return false;
}
int main()
{
    srand((unsigned int)time(0));
    ContextSettings settings;
    settings.antiAliasingLevel = 4;
    RenderWindow window(VideoMode({ 570, 680 }), "Pac-Man",
        Style::Titlebar | Style::Close, State::Windowed, settings);
    window.setFramerateLimit(60);

    bool mazeLoaded = loadMaze();
    resetPos();

    if (!font.openFromFile("C:/Windows/Fonts/arial.ttf"))
    {
        cout << "Font could not be loaded!" << endl;
        return 1;
    }

    titleFontLoaded = titleFont.openFromFile("C:/Windows/Fonts/impact.ttf")
        || titleFont.openFromFile("C:/Windows/Fonts/ariblk.ttf");

    if (mazeLoaded == false)
    {
        Text error(font, "maze.txt not found", 28);
        error.setFillColor(Color::Red);
        error.setPosition({ 80.f, 300.f });

        while (window.isOpen())
        {
            while (const optional event = window.pollEvent())
            {
                if (event->is<Event::Closed>())
                {
                    window.close();
                    return 1;
                }
            }

            window.clear(Color::Black);
            window.draw(error);
            window.display();
        }

        return 1;
    }

    while (window.isOpen())
    {
        getInput(window);
        if (gameState == PLAYING)
            update();

        showGame(window);
    }
    return 0;
}