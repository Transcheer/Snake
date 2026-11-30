#pragma once
#include"scene.h"
#include"timer.h"
class FinishScene :public Scene
{
private:
	//float p1_column_grow_speed = 10; // p1sanke的柱状图增长速度  像素/ms
	//float p2_column_grow_spped = 10;  // p2sanke的
	//int p1_column_length = 0;  // 单位像素
	//int p2_column_length = 0;	//单位像素
	//POINT p1_draw_position_POINT;	//单位GRID
	//POINT p2_draw_position_POINT;

	Timer finish_complete_timer; // 结束动画完成计时器

	IMAGE finish_scene_background_image;
	bool can_exit_finish_scene = false;  // 是否可以退出这个场景
	bool is_background_img_loaded = false;
	bool is_single_game = true;
public:
	FinishScene() = default;
	FinishScene(LPCTSTR bk_path);
	~FinishScene() = default;

	void on_enter(); //进入场景时初始化
	void on_update(int delta); //数据更新
	void on_draw(); //绘图
	void on_input(ExMessage& msg); //处理输入
	void on_exit(); // 退出场景时卸载

	void finish_colomn_draw();
};