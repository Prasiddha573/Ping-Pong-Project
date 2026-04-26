#include <iostream>
#include <raylib.h>
using namespace std;
Color Green=Color{38,185,154,255};
Color Dark_Green=Color{20,160,133,255};
Color Light_Green=Color{129,204,184,255};
Color Yellow=Color{243,213,91,255};
int player_score=0;
int cpu_score=0;
class ball
{
public:
    float x, y;
    int speedX, speedY;
    int radius;
    void draw()
    {
        DrawCircle(x, y, radius,Yellow);
    }
    void update()
    {
        x += speedX;
        y += speedY;
        if (y + radius >= GetScreenHeight() || y - radius <= 0)
        {
            speedY *= -1;
        }
        if (x + radius > GetScreenWidth()) //CPU wins
        {
          cpu_score++;
          reset_ball();
        }
        if(x - radius <= 0) 
        {
            player_score++;
            reset_ball();
        }
    }

    void reset_ball()
    {
        x=GetScreenWidth()/2;
        y=GetScreenHeight()/2;

        int speed_choices[2]={-1,1};
        speedX*=speed_choices[GetRandomValue(0,1)];
        speedY*=speed_choices[GetRandomValue(0,1)];
    }
};

class paddle
{
    protected:
    void LimitMovement(){
         if (y <= 0)
        {
            y = 0;
        }
        if (y + height >= GetScreenHeight())
        {
            y = GetScreenHeight() - height;
        }
    }
public:
    float x, y;
    float width, height;
    int speed;

    void draw()
    {
        DrawRectangleRounded(Rectangle{x,y,width,height}, 0.8, 0, WHITE);
    }
    void update()
    {
        if (IsKeyDown(KEY_UP))
        {
            y = y - speed;
        }
        if (IsKeyDown(KEY_DOWN))
        {
            y = y + speed;
        }
        LimitMovement();
    }
};

class cpu_paddle :public paddle
{
    public:
    void update(int ball_y)
    {
        if(y+height/2>ball_y)
        {
            y=y-speed;
        }
        if(y+height/2<=ball_y)
        {
            y=y+speed;
        }
        LimitMovement();
    }
};
ball b;
paddle player;
cpu_paddle cpu;


int main()
{
    const int screen_width = 1280;
    const int screen_height = 800;
    InitWindow(screen_width, screen_height, "My Pong Game");
    SetTargetFPS(60);
    b.radius = 20;
    b.x = screen_width / 2;
    b.y = screen_height / 2;
    b.speedX = 7;
    b.speedY = 7;

    player.width = 25;
    player.height = 120;
    player.x =screen_width - player.width - 15;
    player.y = screen_height / 2 - player.height / 2;
    player.speed = 6;
    
    cpu.width = 25;
    cpu.height = 120;
    cpu.x = 15;
    cpu.y = screen_height / 2 - cpu.height / 2;
    cpu.speed = 6;
    while (WindowShouldClose() == false)
    {
        BeginDrawing();
        // Updating
        b.update();
        player.update();
        cpu.update(b.y);
        //Check for collision
        if(CheckCollisionCircleRec(Vector2{b.x,b.y},b.radius,Rectangle{player.x,player.y,player.width,player.height}))
        {
            b.speedX*=-1;
        }
        if(CheckCollisionCircleRec(Vector2{b.x,b.y},b.radius,Rectangle{cpu.x,cpu.y,cpu.width,cpu.height}))
        {
            b.speedX*=-1;
        }
        // Drawing
        ClearBackground(Dark_Green);
        DrawRectangle(screen_width/2,0,screen_width/2,screen_height,Green);
        DrawCircle(screen_width/2, screen_height/2,150,Light_Green);
        DrawLine(screen_width / 2, 0, screen_width / 2, screen_height, WHITE);
        b.draw();
        cpu.draw();
        
        player.draw();
        DrawText(TextFormat("%i",cpu_score),screen_width/4-20,20,80,WHITE);
        DrawText(TextFormat("%i",player_score),3*screen_width/4-20,20,80,WHITE);
        EndDrawing();
    }

    CloseWindow();
    return 0;
}