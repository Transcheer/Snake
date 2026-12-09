#pragma once
#include"scene.h"
#include"snake.h"
#include"item.h"
#include"common.h"

class GameSingleScene:public Scene
{
private:
	int history_high_score = 0;
public:
	GameSingleScene();
	~GameSingleScene();

	virtual void on_enter(); //进入场景时初始化
	virtual void on_update(int delta); //数据更新
	virtual void on_draw();  //绘图
	virtual void on_input(ExMessage& msg);  //处理输入
	virtual void on_exit();  // 退出场景时卸载

};