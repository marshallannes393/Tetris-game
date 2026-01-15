#include <SFML/Graphics.hpp>
#include <SFML/Audio.hpp>
#include <iostream>
#include <vector>
#include <ctime>
#include <cstdlib>
#include <string>

using namespace std;
using namespace sf;

const int M = 20;
const int N = 10;
int grid[M][N] = { 0 };

int score = 0;
int linescleared = 0;
int level = 1;

const int cellsize = 45;
const int cellgap = cellsize - 1;

static const int tetromino[7][4] = {
    {1,3,5,7},
    {2,4,5,7},
    {3,5,4,6},
    {3,5,4,7},
    {2,3,5,7},
    {3,5,7,6},
    {2,3,4,5}
};

struct Point { int x, y; };

class Tetrisshape {
protected:
    Point a[4], b[4];
    Color color;

    bool collision() {
        for (int i = 0; i < 4; i++)
            if (a[i].x < 0 || a[i].x >= N || a[i].y < 0 || a[i].y >= M)
                return true;
        for (int i = 0; i < 4; i++)
            if (grid[a[i].y][a[i].x])
                return true;
        return false;
    }

    void baserotate() {
        for (int i = 0; i < 4; i++) {
            int dx = a[i].y - a[1].y;
            int dy = a[i].x - a[1].x;
            b[i].x = a[1].x - dx;
            b[i].y = a[1].y + dy;
        }
        bool ok = true;
        for (int i = 0; i < 4; i++)
            if (b[i].x < 0 || b[i].x >= N || b[i].y < 0 || b[i].y >= M || grid[b[i].y][b[i].x])
                ok = false;
        if (ok)
            for (int i = 0; i < 4; ++i)
                a[i] = b[i];
    }

public:
    virtual ~Tetrisshape() {}
    virtual void draw(RenderWindow& window) = 0;
    virtual void rotate() = 0;

    bool colliding() const {
        return const_cast<Tetrisshape*>(this)->collision();
    }

    void moveleft() {
        for (int i = 0; i < 4; i++)
            a[i].x--;
        if (collision())
            for (int i = 0; i < 4; i++)
                a[i].x++;
    }

    void moveright() {
        for (int i = 0; i < 4; i++)
            a[i].x++;
        if (collision())
            for (int i = 0; i < 4; i++)
                a[i].x--;
    }

    bool movedown() {
        for (int i = 0; i < 4; i++)
            a[i].y++;
        if (collision()) {
            for (int i = 0; i < 4; i++)
                a[i].y--;
            for (int i = 0; i < 4; i++)
                grid[a[i].y][a[i].x] = 1;
            return true;
        }
        return false;
    }

    static void clearlines() {
        for (int row = M - 1; row >= 0; row--) {
            bool full = true;
            for (int col = 0; col < N; col++)
                if (!grid[row][col]) {
                    full = false;
                    break;
                }
            if (full) {
                for (int r = row; r > 0; r--)
                    for (int c = 0; c < N; c++)
                        grid[r][c] = grid[r - 1][c];
                for (int c = 0; c < N; c++)
                    grid[0][c] = 0;
                score += 100;
                linescleared += 1;
                level = linescleared / 10 + 1;
                row++;
            }
        }
    }
};

class IShape : public Tetrisshape {
public:
    IShape() {
        color = Color::Cyan;
        for (int i = 0; i < 4; i++) {
            a[i].x = tetromino[0][i] % 2 + N / 2 - 1;
            a[i].y = tetromino[0][i] / 2;
        }
    }
    void draw(RenderWindow& w) override {
        for (int i = 0; i < 4; i++) {
            RectangleShape r(Vector2f(cellgap, cellgap));
            r.setPosition(a[i].x * cellsize, a[i].y * cellsize);
            r.setFillColor(color);
            w.draw(r);
        }
    }
    void rotate() override {
        baserotate();
    }
};

class ZShape : public Tetrisshape {
public:
    ZShape() {
        color = Color::Red;
        for (int i = 0; i < 4; i++) {
            a[i].x = tetromino[1][i] % 2 + N / 2 - 1;
            a[i].y = tetromino[1][i] / 2;
        }
    }
    void draw(RenderWindow& w) override {
        for (int i = 0; i < 4; i++) {
            RectangleShape r(Vector2f(cellgap, cellgap));
            r.setPosition(a[i].x * cellsize, a[i].y * cellsize);
            r.setFillColor(color);
            w.draw(r);
        }
    }
    void rotate() override {
        baserotate();
    }
};

class SShape : public Tetrisshape {
public:
    SShape() {
        color = Color::Green;
        for (int i = 0; i < 4; i++) {
            a[i].x = tetromino[2][i] % 2 + N / 2 - 1;
            a[i].y = tetromino[2][i] / 2;
        }
    }
    void draw(RenderWindow& w) override {
        for (int i = 0; i < 4; i++) {
            RectangleShape r(Vector2f(cellgap, cellgap));
            r.setPosition(a[i].x * cellsize, a[i].y * cellsize);
            r.setFillColor(color);
            w.draw(r);
        }
    }
    void rotate() override {
        baserotate();
    }
};

class TShape : public Tetrisshape {
public:
    TShape() {
        color = Color::Magenta;
        for (int i = 0; i < 4; i++) {
            a[i].x = tetromino[3][i] % 2 + N / 2 - 1;
            a[i].y = tetromino[3][i] / 2;
        }
    }
    void draw(RenderWindow& w) override {
        for (int i = 0; i < 4; i++) {
            RectangleShape r(Vector2f(cellgap, cellgap));
            r.setPosition(a[i].x * cellsize, a[i].y * cellsize);
            r.setFillColor(color);
            w.draw(r);
        }
    }
    void rotate() override {
        baserotate();
    }
};

class LShape : public Tetrisshape {
public:
    LShape() {
        color = Color::Yellow;
        for (int i = 0; i < 4; i++) {
            a[i].x = tetromino[4][i] % 2 + N / 2 - 1;
            a[i].y = tetromino[4][i] / 2;
        }
    }
    void draw(RenderWindow& w) override {
        for (int i = 0; i < 4; i++) {
            RectangleShape r(Vector2f(cellgap, cellgap));
            r.setPosition(a[i].x * cellsize, a[i].y * cellsize);
            r.setFillColor(color);
            w.draw(r);
        }
    }
    void rotate() override {
        baserotate();
    }
};

class JShape : public Tetrisshape {
public:
    JShape() {
        color = Color::Blue;
        for (int i = 0; i < 4; i++) {
            a[i].x = tetromino[5][i] % 2 + N / 2 - 1;
            a[i].y = tetromino[5][i] / 2;
        }
    }
    void draw(RenderWindow& w) override {
        for (int i = 0; i < 4; i++) {
            RectangleShape r(Vector2f(cellgap, cellgap));
            r.setPosition(a[i].x * cellsize, a[i].y * cellsize);
            r.setFillColor(color);
            w.draw(r);
        }
    }
    void rotate() override {
        baserotate();
    }
};

class OShape : public Tetrisshape {
public:
    OShape() {
        color = Color(255, 165, 0);
        for (int i = 0; i < 4; i++) {
            a[i].x = tetromino[6][i] % 2 + N / 2 - 1;
            a[i].y = tetromino[6][i] / 2;
        }
    }
    void draw(RenderWindow& w) override {
        for (int i = 0; i < 4; i++) {
            RectangleShape r(Vector2f(cellgap, cellgap));
            r.setPosition(a[i].x * cellsize, a[i].y * cellsize);
            r.setFillColor(color);
            w.draw(r);
        }
    }
    void rotate() override {}
};

Tetrisshape* current = nullptr;

void spawnew() {
    if (current)
        delete current;
    int r = clock() % 7;
    switch (r) {
    case 0:
        current = new IShape();
        break;
    case 1: 
        current = new ZShape(); 
        break;
    case 2:
        current = new SShape();
        break;
    case 3:
        current = new TShape();
        break;
    case 4: 
        current = new LShape(); 
        break;
    case 5:
        current = new JShape();
        break;
    case 6: 
        current = new OShape();
        break;
    }
}
int main() {
    cout << "error 404 code sfml.lib not found";

    srand(static_cast<unsigned>(time(nullptr)));
    RenderWindow window(VideoMode(N * 120, M * 45), "Oop Project very difficult");
    window.setFramerateLimit(60);

    Font font;
    if (!font.loadFromFile("arial.ttf")) 
        return -1;

    Text welcometext("suagat hai apka!\npress karein enter", font, 80);
    welcometext.setFillColor(Color::Red);
    welcometext.setPosition(300, M * cellsize / 2 );

    Texture welcometex;
    if (!welcometex.loadFromFile("background.jpg")) 
        return -1;
    Sprite welcomesprite(welcometex);
    welcomesprite.setPosition(0, 0);
    welcomesprite.setScale(
        float(window.getSize().x) / welcometex.getSize().x,
        float(window.getSize().y) / welcometex.getSize().y
    );

    Music music;
    if (music.openFromFile("background.ogg")) {
        music.setLoop(true);
        music.play();
    }

    Texture gameima;
    if (!gameima.loadFromFile("ima.jpg"))
        return -1;
    Sprite gameasprite(gameima);
    gameasprite.setScale(
        float(window.getSize().x) / gameima.getSize().x,
        float(window.getSize().y) / gameima.getSize().y
    );

    Texture gamneoverima;
    if (!gamneoverima.loadFromFile("image.jpg")) 
        return -1;
    Sprite gameoversprite(gamneoverima);
    gameoversprite.setScale(
        float(window.getSize().x) / gamneoverima.getSize().x,
        float(window.getSize().y) / gamneoverima.getSize().y
    );

    Texture leveltex;
    if (!leveltex.loadFromFile("level.jpg")) 
        return -1;
    Sprite levelsprite(leveltex);
    levelsprite.setPosition(0, 0);
    levelsprite.setScale(
        float(window.getSize().x) / leveltex.getSize().x,
        float(window.getSize().y) / leveltex.getSize().y
    );

    Text leveluptext("Nice Both of us are wandering\ntravellers may we meet again", font, 48);
    leveluptext.setFillColor(Color::Red);
    leveluptext.setPosition(window.getSize().x / 2.f - 150, window.getSize().y / 2.f - 40);

    Text scoretext("", font, 48);
    Text leveltext("", font, 48);
    Text linestext("", font, 48);
    scoretext.setFillColor(Color::Red);
    scoretext.setPosition(N * cellsize + 20, 400);
    leveltext.setFillColor(Color::Red);
    leveltext.setPosition(N * cellsize + 20, 500);
    linestext.setFillColor(Color::Red);
    linestext.setPosition(N * cellsize + 20, 600);

    while (window.isOpen()) {
        Event e;
        while (window.pollEvent(e))
            if (e.type == Event::Closed)
                return 0;
            else if (e.type == Event::KeyPressed)
                goto start;
        window.clear();
        window.draw(welcomesprite);
        window.draw(welcometext);
        window.display();
    }

start:
    bool gameover = false;
    bool victory = false;
    float delay = 0.5f;
    int prevLevel = level;

    spawnew();
    if (current->colliding()) gameover = true;

    Clock clock;
    float timer = 0;

    while (window.isOpen() && !gameover && !victory) {
        float dt = clock.restart().asSeconds();
        timer += dt;

        Event e;
        while (window.pollEvent(e)) {
            if (e.type == Event::Closed) window.close();
            else if (e.type == Event::KeyPressed) {
                if (e.key.code == Keyboard::A) current->moveleft();
                if (e.key.code == Keyboard::D) current->moveright();
                if (e.key.code == Keyboard::W) current->rotate();
                if (e.key.code == Keyboard::S && current->movedown()) {
                    Tetrisshape::clearlines();
                    if (level > prevLevel) {
                        window.clear();
                        window.draw(levelsprite);
                        window.draw(leveluptext);
                        window.display();
                        sleep(seconds(6));
                        prevLevel = level;
                        delay *= 0.9f;
                        if (level > 8) { victory = true; break; }
                    }
                    spawnew();
                    if (current->colliding()) gameover = true;
                }
            }
        }

        if (timer > delay) {
            if (current->movedown()) {
                Tetrisshape::clearlines();
                if (level > prevLevel) {
                    window.clear();
                    window.draw(levelsprite);
                    window.draw(leveluptext);
                    window.display();
                    sleep(seconds(6));
                    prevLevel = level;
                    delay *= 0.9f;
                    if (level > 8) { victory = true; break; }
                }
                spawnew();
                if (current->colliding()) gameover = true;
            }
            timer = 0;
        }

        window.clear();
        window.draw(gameasprite);

        for (int i = 0; i < M; ++i)
            for (int j = 0; j < N; ++j) {
                RectangleShape cell(Vector2f(cellsize, cellsize));
                cell.setPosition(j * cellsize, i * cellsize);
                cell.setFillColor(Color::Transparent);
                cell.setOutlineColor(Color(50, 50, 50));
                cell.setOutlineThickness(1);
                window.draw(cell);
            }

        for (int i = 0; i < M; ++i)
            for (int j = 0; j < N; ++j)
                if (grid[i][j]) {
                    RectangleShape r(Vector2f(cellgap, cellgap));
                    r.setPosition(j * cellsize, i * cellsize);
                    r.setFillColor(Color(128, 128, 128));
                    window.draw(r);
                }

        current->draw(window);

        scoretext.setString("Score: " + to_string(score));
        leveltext.setString("Level: " + to_string(level));
        linestext.setString("Lines: " + to_string(linescleared));
        window.draw(scoretext);
        window.draw(leveltext);
        window.draw(linestext);

        window.display();
    }

    if (victory) {
        Text wintext("Mubarakn ap Jeet gaye!", font, 80);
        wintext.setFillColor(Color::Green);
        wintext.setPosition((N * cellsize) / 2.f - 50, (M * cellsize) / 2.f - 60);
        Text prompt("press enter to continue to play again", font, 48);
        prompt.setFillColor(Color::White);
        prompt.setPosition((N * cellsize) / 2.f, (M * cellsize) / 2.f + 140);
        while (window.isOpen()) {
            Event e;
            while (window.pollEvent(e))
                if (e.type == Event::Closed || (e.type == Event::KeyPressed && e.key.code == Keyboard::Enter))
                    window.close();
            window.clear();
            window.draw(wintext);
            window.draw(prompt);
            window.display();
        }
    }
    else {
        Text gotext("GAME KHATAM!\n GHAR JAO", font, 110);
        gotext.setFillColor(Color::Red);
        gotext.setPosition((N * cellsize) / 2.f - 10, (M * cellsize) / 2.f - 60);
        while (window.isOpen()) {
            Event e;
            while (window.pollEvent(e))
                if (e.type == Event::Closed || e.type == Event::KeyPressed)
                    window.close();
            window.clear();
            window.draw(gameoversprite);
            window.draw(gotext);
            window.display();
        }
    }

    delete current;
    return 0;
}


