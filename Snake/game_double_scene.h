#pragma once
#include"item.h"
#include"snake.h"
#include"scene.h"

class GameDoubleScene :public Scene
{
private:
	Timer game_double_timer; // 双人游戏持续时间
	bool is_game_double_over = false; // 游戏持续时间
	int game_over_time_minutes = 0;
	int game_over_timer_second = 0;
	int game_over_timer_minisecond = 0;
public:
	GameDoubleScene(float game_time_mins);
	~GameDoubleScene() = default;
	GameDoubleScene(const GameDoubleScene&) = delete;
	GameDoubleScene& operator=(const GameDoubleScene&) = delete;

	void on_enter(); //进入场景时初始化
	void on_update(int delta); //数据更新
	void on_draw(); //绘图
	void on_input(ExMessage& msg); //处理输入
	void on_exit(); // 退出场景时卸载
};