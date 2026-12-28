#include "raylib.h"
#include <math.h>
#include <iostream>
#include <raymath.h>


#define WIDTH 800
#define HEIGHT 450

struct Fish {
	float x, y , size, speed, phase;
	int dir;
	Color color;
};

Fish makeFish(float x, float y){

	Fish f{};
	f.x = x;
	f.y = y;
	f.size = (float)GetRandomValue(20, 50);
	f.speed = GetRandomValue(40, 160) / 100.f;
	f.phase = GetRandomValue(0, 680) / 100.f;
	f.dir = GetRandomValue(0, 1) ? 1 : -1;
	f.color = RED;
	return f;

}


static void triangleV(Vector2 a, Vector2 b, Vector2 c, Color color){
	float cross = (b.x - a.x) * (c.y - a.y) - (b.y - a.y) * (c.x - a.x);
	if(cross > 0) DrawTriangle(a, c, b, color);
	else DrawTriangle(a,b,c, color);
}

static Vector2 atPos(const Fish *f, float dx, float dy){
	return (Vector2){f->x + dx * f->dir , f ->y + dy};
}

static void drawFish(const Fish *f, float time){
	float s = f->size;
	float wag = sinf(time * 8.f * f->speed + f->phase) * s * 0.25f;
	
	triangleV(atPos(f, -s * 0.8f, 0),
				atPos(f, -s * 1.6f, -s * 0.5f + wag),
				atPos(f, -s * 1.6f, s * 0.5f + wag), f->color);

	triangleV(atPos(f, -s * 0.4f, -s * 0.4f),
				atPos(f, 0, -s * 0.8f ),
				atPos(f, s * 0.3f, -s * 0.4f), f->color);

	
	DrawEllipse((int)f->x, (int)f->y,s,s *0.5f,f->color);
	DrawCircleV(atPos(f, s 	* 0.5f, -s * 0.1f), s * 0.13f, WHITE);
	DrawCircleV(atPos(f, s 	* 0.53f, -s * 0.1f), s * 0.07f, BLACK);


}


int main(){
	InitWindow(800, 450, "raylib example - basic window");

	Fish f{makeFish((float)GetRandomValue(0, WIDTH), (float)GetRandomValue(40, HEIGHT - 40))};


	SetTargetFPS(60);
	while (!WindowShouldClose())
	{
		
		BeginDrawing();
		ClearBackground(BLACK);
		float edge = f.size  * 1.7f;
		f.x += f.speed * f.dir;
		if(f.x > WIDTH + edge) f.x = -edge;
		if(f.x <  -edge) f.x = WIDTH + edge;
		drawFish(&f, (float)GetFrameTime());
		

		
		//DrawText("Congrats! You created your first window!", 190, 200, 20, LIGHTGRAY);
		EndDrawing();
	}

	CloseWindow();


}
