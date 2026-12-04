#include <raylib.h>
#include <format>
#include "maze.h"
#include "player.h"

int main(){
    InitWindow(800, 480, "maze_game");

    // 注释均为20*20地图配置
    // InitWindow(1400, 960, "maze_game");
    
    Maze maze("../assets/maze0.txt");
    // Maze maze("../assets/maze1.txt");
    
    Player player(maze);

    //Rectangle path_button{970, 20, 120, 60};
    

    Rectangle path_button{490, 20, 120, 60};

    while (!WindowShouldClose()){
        // 逻辑区
        if (IsKeyPressed(KEY_V)) maze.toggle_path();
        bool hovered = CheckCollisionPointRec(GetMousePosition(), path_button);
        if (hovered && IsMouseButtonPressed(MOUSE_LEFT_BUTTON)) maze.toggle_path();

        player.update();
        maze.update_path(player.get_cur_postion());


        // 绘图区
        BeginDrawing();
            ClearBackground(RAYWHITE);

            maze.draw(player.get_cur_state());
            player.draw();
            
            DrawRectangleRec(path_button, hovered? LIGHTGRAY:GRAY);
            DrawRectangleLinesEx(path_button, 2, DARKGRAY);
            //DrawText(maze.is_path_visible()? "Path: On": "Path: OFF",980, 40, 20,  BLACK);
            DrawText(maze.is_path_visible()? "Path: On": "Path: OFF",500, 40, 20,  BLACK);
            DrawText(std::format("FPS: {}", GetFPS()).c_str(), 5, 5, 20, WHITE);
            DrawText("Use arrow keys to move", 500, 240, 20, BLACK);
            //DrawText("Use arrow keys to move", 1000, 480, 20, BLACK);
        EndDrawing();
    }
    CloseWindow(); 
    return 0;
}