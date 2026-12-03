/*
maze.h 头文件定义所有和迷宫相关的内容
 */

#ifndef MAZE_H
#define MAZE_H

#include "raylib.h"
#include <vector>
#include <unordered_map>
#include <string>


constexpr float TILE_WIDTH{48.0F}; // 地块宽度
constexpr float TILE_HEIGHT{48.0F}; // 地块高度

// 地块的种类
enum TileType{
    END=-2, START=-1, FLOOR=0, WALL=1, GRASS=2, LAVA=3  
};

// 地块的地图坐标
struct Coordinate{
    int x,y;
    // 重载相等运算符
    bool operator==(const Coordinate other)const{
        return (x == other.x && y == other.y);
    }
};

// 地块
struct Tile{
    TileType type;
    Vector2 position; // 地块的屏幕像素坐标
};

// 当前角色的状态
enum PlayerState{
    STANDING = -1, DOWN, LEFT, RIGHT, UP 
};

struct Maze{
private:
    std::unordered_map<TileType, Texture2D> textures; // 所有地块贴图
    std::vector<std::vector<Tile>> tiles; // 使用二维矩阵存储所有地块
    Coordinate start_coord{-1, -1}; // 起点坐标
    Coordinate end_coord{-1, -1};  // 终点坐标
    // 最短路径新增属性
    std::vector<Coordinate> shortest_path; // 存储最短路径格子序列
    Coordinate last_from{-2,-2}; // 上一结点坐标缓存
    bool show_path{false}; // 是否显示最短路径状态值

    void load_textures(); // 读取所有贴图到显存
    void load_maze(const std::string&); // 读取地图文件

    // 最短路径新增操作
    void compute_shortest_path(const Coordinate player_position); // 计算最短路径

public:
    Maze(const std::string&);
    ~Maze();

    void draw(const PlayerState state) const; // 将地图绘制到屏幕
    auto get_start_coord() const -> Coordinate; // 获取起点的地图坐标
    auto get_tile_type(Coordinate) const -> TileType; // 获取地块的类型
    auto get_tile_position(Coordinate) const -> Vector2; // 获取地块的屏幕像素坐标
    // 新增接口
    void toggle_path(); // 显示接口
    void update_path(const Coordinate player_position); // 更新最短路径
    bool is_path_visible()const;
};

#endif