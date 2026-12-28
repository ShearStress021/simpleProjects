#include "raylib.h"
#include <iostream>
#include <cstdint>
#include <unistd.h>


int main(){
	InitWindow(800, 450, "raylib example - basic window");

	while (!WindowShouldClose())
	{
		
		BeginDrawing();
		ClearBackground(RAYWHITE);
//		DrawLine();
		
		DrawText("Congrats! You created your first window!", 190, 200, 20, LIGHTGRAY);
		EndDrawing();
	}

	CloseWindow();


}
