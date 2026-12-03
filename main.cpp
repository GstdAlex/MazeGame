#include <raylib.h>
#include <format>
#include "maze.h"
#include "player.h"

int main(){
    InitWindow(800, 480, "HBUT 程序设计综合实践项目：maze");
    Maze maze("../assets/maze0.txt");
    Player player(maze);

    while (!WindowShouldClose()){
        if (IsKeyPressed(KEY_V)) maze.toggle_path();


        player.update();

        BeginDrawing();
            ClearBackground(RAYWHITE);

            maze.draw();
            player.draw();
            
            DrawText(std::format("FPS: {}", GetFPS()).c_str(), 5, 5, 20, WHITE);
            DrawText("Use arrow keys to move", 500, 240, 20, BLACK);
        EndDrawing();
    }
    CloseWindow(); 
    return 0;
}