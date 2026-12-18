#include <windows.h>
#include <math.h>

#define PI 3.1415927f
typedef struct {float x, y;} Vec2;
Vec2 positions[200];

int main()
{
    
    Vec2 pos = {600, 600};
    long t = 0;
    int radius = 300;
    for (size_t i = 0; i < 200; i++)
    {
        positions[i].x = pos.x + radius * cos(i * 2 * PI/200);
        positions[i].y = pos.y + radius * sin(i * 2 * PI/200);
    }

    SetWindowPos(GetForegroundWindow(), 0, pos.x, pos.y, 200, 200, 0);
    for (;;)
    {
        Sleep(15);
        t = (t + 1) % 200;
        SetWindowPos(GetForegroundWindow(), 0, positions[t].x, positions[t].y, 200, 200, 0);
    }
    
    return 0;    
}