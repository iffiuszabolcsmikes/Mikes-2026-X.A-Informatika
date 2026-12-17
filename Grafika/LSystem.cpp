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
    DrawLineEx(t.poz, uj, 2, RED);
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
    }
}

struct Szabaly
{
    char mit;
    string mire;
};

string alkalmaz(Szabaly sz[], int n, string utasitas)
{
    string kimenet = "";
    for(int i = 0; i < utasitas.length(); i++)
    {
        bool talalt = false;
        for(int j = 0; j < n; j++)
        {
            if(utasitas[i] == sz[j].mit)
            {
                kimenet += sz[j].mire;
                talalt = true;
                break;
            }

        }
        if(!talalt)
            kimenet += utasitas[i];
    }
    return kimenet;
}

string alkalmaz(Szabaly sz[], int n, string utasitas, int k)
{
    while(k > 0)
    {
        utasitas = alkalmaz(sz, n, utasitas);
        k--;
    }
    return utasitas;
}

int main()
{
    int screenWidth = 1200;
    int screenHeight = 800;

    InitWindow(screenWidth, screenHeight, "forgatas");

    SetTargetFPS(60);

    Vector2 poz = {50, 400};
    Vector2 irany = {3, 00};
    float szog = -60;

    Turtle t;
    Szabaly koch[1];
    koch[0].mit = 'D';
    koch[0].mire = "D-D++D-D";
    string uKoch = "D++D++D";//haromszog

    uKoch = alkalmaz(koch, 1, uKoch, 3);

    Szabaly cantor[2];
    cantor[0].mit = 'D';
    cantor[0].mire = "DMD";
    cantor[1].mit = 'M';
    cantor[1].mire = "MMM";

    string uCantor = "D";
    uCantor = alkalmaz(cantor, 2, uCantor, 5);

    while (!WindowShouldClose())    // Detect window close button or ESC key
    {
        BeginDrawing();

        ClearBackground(RAYWHITE);

        initTurtle(t, {50,200}, {4, 0}, 60);
        ertelmezo(t, uKoch);
        initTurtle(t, {10,50}, {3, 0}, 0);
        ertelmezo(t, uCantor);

        EndDrawing();
    }

    CloseWindow();// Close window and OpenGL context

    return 0;
}
