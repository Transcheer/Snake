#pragma once
#include"scene.h"
#include"timer.h"
class FinishScene :public Scene
{
private:
	bool can_switch_next_scene = false;
public:
	FinishScene();
	~FinishScene() = default;

	void on_enter(); //进入场景时初始化
	void on_update(int delta); //数据更新
	void on_draw(); //绘图
	void on_input(ExMessage& msg); //处理输入
	void on_exit(); // 退出场景时卸载
};