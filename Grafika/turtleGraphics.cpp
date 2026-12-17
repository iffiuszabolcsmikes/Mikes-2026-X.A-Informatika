#include "raylib.h"
#include<cmath>
#include<string>

using namespace std;

//forgatjuk a-t az origo korul
Vector2 forgat(Vector2 a, float szog)
{
    szog *=  DEG2RAD; //atalakitjuk radianba
    Vector2 c;
    c.x = a.x * cos(szog) - a.y * sin(szog);
    c.y = a.x * sin(szog) + a.y * cos(szog);
    return c;
}

//forgatjuk b-t a korul
Vector2 forgat(Vector2 a, Vector2 b,  float szog)
{
    b.x -= a.x;
    b.y -= a.y;
    b = forgat(b, szog);
    b.x += a.x;
    b.y += a.y;
    return b;
}

struct Turtle
{
    Vector2 poz;    //pozicio
    Vector2 irany;
    int szog;
};

void initTurtle(Turtle &t, Vector2 poz, Vector2 irany, float szog)
{
    t.poz = poz;
    t.irany = irany;
    t.szog = szog;
}

void moveTurtle(Turtle &t)
{
    t.poz.x +=t.irany.x;
    t.poz.y +=t.irany.y;
}

void drawTurtle(Turtle &t)
{
    Vector2 uj;
    uj.x = t.poz.x + t.irany.x;
    uj.y = t.poz.y + t.irany.y;
    DrawLineEx(t.poz, uj, 5, RED);
    t.poz = uj;
}

void rotateR(Turtle &t)
{
    t.irany = forgat(t.irany, -t.szog);
}

void rotateL(Turtle &t)
{
    t.irany = forgat(t.irany, t.szog);
}

void ertelmezo(Turtle &t, string s)
{
    for(int i = 0; i < s.length(); i++)
    {
        if(s[i] == 'M') moveTurtle(t);
        if(s[i] == 'D') drawTurtle(t);
        if(s[i] == '+') rotateR(t);
        if(s[i] == '-') rotateL(t);

        /*switch(s[i])
        {
            case 'M': moveTurtle(t); break;
            case 'D': drawTurtle(t); break;
            case '+': rotateR(t); break;
            case '-': rotateL(t); break;
        }*/
    }
}

int main()
{
    int screenWidth = 1200;
    int screenHeight = 800;

    InitWindow(screenWidth, screenHeight, "forgatas");

    SetTargetFPS(60);

    Vector2 poz = {600, 400};
    Vector2 irany = {-100, 00};
    float szog = 30;

    Turtle t;

    string haziko = "D+++D+++D+++D+D++++D";
    string csillagOsveny = "D-D++D-D";
    string csillagOsveny2 = "D-D++D-D-D-D++D-D++D-D++D-D-D-D++D-D";

    while (!WindowShouldClose())    // Detect window close button or ESC key
    {
        BeginDrawing();

        ClearBackground(RAYWHITE);

        initTurtle(t, {500, 600}, {100, 0}, -30);
        ertelmezo(t, haziko);
        initTurtle(t, {600, 100}, {30, 0}, 60);
        ertelmezo(t, csillagOsveny2);

        EndDrawing();
    }

    CloseWindow();// Close window and OpenGL context

    return 0;
}
