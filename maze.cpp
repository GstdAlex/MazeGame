#include "maze.h"
#include "raylib.h"
#include <fstream>
#include <iostream>
#include <format>
#include <utility>
#include <queue>
#include <vector>
#include <algorithm>
/*
    将所有迷宫图片读入显存
*/
void Maze::load_textures(){
    Image end_image = LoadImage("../assets/end.png");
    textures[END] = LoadTextureFromImage(end_image);
    UnloadImage(end_image);

    Image start_image = LoadImage("../assets/start.png");
    textures[START] = LoadTextureFromImage(start_image);
    UnloadImage(start_image);

    Image floor_image = LoadImage("../assets/floor.png");
    textures[FLOOR] = LoadTextureFromImage(floor_image);
    UnloadImage(floor_image);

    Image wall_image = LoadImage("../assets/wall.png");
    textures[WALL] = LoadTextureFromImage(wall_image);
    UnloadImage(wall_image);

    Image grass_image = LoadImage("../assets/grass.png");
    textures[GRASS] = LoadTextureFromImage(grass_image);
    UnloadImage(grass_image);

    Image lava_image = LoadImage("../assets/lava.png");
    textures[LAVA] = LoadTextureFromImage(lava_image);
    UnloadImage(lava_image);
}

/*
    读取迷宫文件
    参数
        maze_file：迷宫文本文件
*/
void Maze::load_maze(const std::string& maze_file){
    std::ifstream ifs(maze_file);
    if(!ifs.is_open()){
        std::cerr<<std::format("Failed to open {}", maze_file);
        exit(1);
    }

    int row, column;
    ifs>>row>>column;

    for(int r{0}; r<row; ++r){
        std::vector<Tile> tile_row;
        for(int c{0}; c<column; ++c){
            int value;
            ifs>>value;
            TileType type{static_cast<TileType>(value)};
            tile_row.push_back({
                .type = type,
                .position = {c*TILE_WIDTH, r*TILE_HEIGHT}
            });
            if (type == START){
                start_coord = {c, r};
            }
            if (type == END){
                end_coord = {c, r};
            }
        }
        tiles.push_back(std::move(tile_row));
    }
}

void Maze::compute_shortest_path(const Coordinate player_position){
    int rows = static_cast<int>(tiles.size());
    int cols = static_cast<int>(tiles[0].size());

    std::vector<std::vector<bool>> visited(rows,
    std::vector<bool>(cols, false));
    std::vector<std::vector<Coordinate>> from(rows,
        std::vector<Coordinate>(cols, {-1, -1}));
    std::queue<Coordinate> q;

    q.push(player_position);
    visited[player_position.y][player_position.x] = true;

    const int dx[4] = {1, -1, 0, 0};   // 右 左 下 上
    const int dy[4] = {0, 0, 1, -1};

    while (!q.empty()) {
        Coordinate cur = q.front(); q.pop();
        if (cur.x == end_coord.x && cur.y == end_coord.y) break;

        for (int d = 0; d < 4; ++d) {
            Coordinate nb{cur.x + dx[d], cur.y + dy[d]};
            if (nb.x < 0 || nb.x >= cols || nb.y < 0 || nb.y >=rows) continue;
            if (tiles[nb.y][nb.x].type == WALL) continue;
            if (visited[nb.y][nb.x]) continue;

            visited[nb.y][nb.x] = true;
            from[nb.y][nb.x] = cur;
            q.push(nb);
        }
    }
    if (!visited[end_coord.y][end_coord.x]) return;

    shortest_path.clear();
    Coordinate cur = end_coord;
    while (true) {
        shortest_path.push_back(cur);
        if (cur == player_position)break;
        cur = from[cur.y][cur.x];
    }
    std::reverse(shortest_path.begin(), shortest_path.end());
}

Maze::Maze(const std::string& maze_file){
    load_textures();
    load_maze(maze_file);
}

Maze::~Maze(){

    //将所有迷宫图片从显存中删除
    for(auto [_, texture] : textures){
        UnloadTexture(texture);
    }
}

/*
    在屏幕上绘制迷宫
*/
void Maze::draw(const PlayerState state) const {
    for(const auto& row : tiles){
        for(const auto& tile : row){
            auto texture_it {textures.find(tile.type)};
            DrawTextureV(texture_it->second, tile.position, WHITE);
        }
    }
    if (show_path && state == STANDING){
        for (const auto& coor : shortest_path){
            DrawRectangleV(get_tile_position(coor),
                        {TILE_WIDTH, TILE_HEIGHT},
                        ColorAlpha(GREEN, 0.4F));
        }
    }
}

/*
    获得起点坐标
    返回值
        起点的坐标
*/
auto Maze::get_start_coord() const -> Coordinate{
    return start_coord;
}

/*
    获得地块类型
    参数
        coor：地块坐标
    返回值
        coor位置地块的类型
*/
auto Maze::get_tile_type(const Coordinate coor) const -> TileType{
    return tiles[coor.y][coor.x].type;
}

/*
    获得地块的屏幕位置
    参数
        coor：地块坐标
    返回值
        coor位置地块的屏幕显示位置
*/
auto Maze::get_tile_position(const Coordinate coor) const -> Vector2{
    return tiles[coor.y][coor.x].position;
}

void Maze::toggle_path(){
    show_path = !show_path;
    last_from = {-2, -2};
}

void Maze::update_path(const Coordinate player_position){
    if (!show_path) return;
    if (last_from == player_position) return;
    compute_shortest_path(player_position);
    last_from = player_position;
}

bool Maze::is_path_visible() const{return show_path;}