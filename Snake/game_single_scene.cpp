#include"item.h"
#include"snake.h"
#include"scene.h"
#include"game_single_scene.h"
#include"scene_manage.h"
#include"common.h"
#include<fstream>
#include<iostream>

//extern const int WIN_HEIGHT_STATUS;   //窗口上方的状态栏的高度   单位像素
//extern const int GRID; //一个格子的大小  单位像素
//extern const int WIN_WIDTH_BOARD; //窗口宽度  单位格子
//extern const int WIN_HEIGHT_BOARD; // 窗口高度  单位格子
//extern const int WIN_WIDTH; // 窗口宽度  单位像素
//extern const int WIN_HEIGHT; // 窗口高度  单位像素
extern std::vector<Snake*> global_snake_list;
//extern Snake* snake1;
//extern Snake* snake2;
extern Item* food;
extern SceneManage scene_manage;

extern int score_snake_p1;

GameSingleScene::GameSingleScene() = default;
GameSingleScene::~GameSingleScene() = default;

void GameSingleScene::on_enter()  //进入场景时初始化
{
	std::ifstream f(SCORE_FILE_PATH, std::ios::in | std::ios::binary);
	if (!f.is_open())
		std::cout << "File Open Failure\n";
	f.read((char*)&history_high_score, sizeof(history_high_score));
	f.close();

	//initgraph(WIN_WIDTH, WIN_HEIGHT);
	setbkcolor(RGB(137, 207, 240));
	setlinecolor(WHITE - 100);

	global_snake_list.push_back(new Snake(POINT(WIN_HEIGHT_BOARD / 2, WIN_WIDTH_BOARD / 2), RED, 6, false));
	food = new Item(Item::Food, 5, RGB(144, 238, 144));
	//snake1 = new Snake(POINT(WIN_HEIGHT_BOARD / 2, WIN_WIDTH_BOARD / 4), RED, 4);
	//for (auto snake : global_snake_list)
	//{
	//	std::cout << (unsigned)snake << "\n";
	//}
	////std::cout << (unsigned)global_snake_list.back() << "\n";
	//while (1);

}

void GameSingleScene::on_update(int delta)  //数据更新
{
	if (global_snake_list.empty())
		return;

	food->on_update(delta);
	global_snake_list.front()->on_update(delta);
	if (!global_snake_list.front()->isSnakeAlive())
	{
		score_snake_p1 = global_snake_list.front()->getSnakeLenth();
		scene_manage.request_switch(SceneManage::SceneType::Finish);
	}



	//snake1->on_update(delta);

}

void GameSingleScene::on_draw()  //绘图
{


	//绘制网格
	//从下往上绘制
	//先横线在竖线
	//留出上方状态栏
	for (int i = WIN_HEIGHT_BOARD; i >= 0; i--)
	{
		line(0, i * GRID + WIN_HEIGHT_STATUS, WIN_WIDTH, i * GRID + WIN_HEIGHT_STATUS);
	}
	for (int i = 0; i <= WIN_WIDTH_BOARD; i++)
	{
		line(i * GRID, WIN_HEIGHT_STATUS, i * GRID, WIN_HEIGHT);
	}

	//for (int i = 0; i <= WIN_WIDTH_BOARD; i++)
	//{
	//	line(i * GRID, 0, i * GRID, WIN_HEIGHT);
	//}
	//for (int i = 0; i <= WIN_HEIGHT_BOARD; i++)
	//{
	//	line(0, i * GRID, WIN_WIDTH, i * GRID);
	//}

	if (global_snake_list.empty())
		return;
	//绘制蛇的分数
	settextstyle(24, 0, _T("微软雅黑"));
	static TCHAR str[64];
	_stprintf_s(str, _T("Score:%d"), global_snake_list.front()->getSnakeLenth());
	settextcolor(LIGHTBLUE);
	outtextxy(0, WIN_HEIGHT_STATUS - 50, str);
	static TCHAR str1[64];
	_stprintf_s(str1, _T("High Score:%d"), history_high_score);
	settextcolor(LIGHTBLUE);
	outtextxy(0, 0, str1);

	food->on_draw();
	global_snake_list.front()->on_draw();
}

void GameSingleScene::on_input(ExMessage& msg)  //处理输入
{
	if (global_snake_list.empty())
		return;
	global_snake_list.front()->on_input(msg);
	if (msg.message == WM_KEYDOWN && msg.vkcode == VK_ESCAPE)
	{
		scene_manage.request_switch(SceneManage::SceneType::Menu);
	}
}

void GameSingleScene::on_exit()  // 退出场景时卸载
{
	int high_score;
	std::ifstream f(SCORE_FILE_PATH, std::ios::in | std::ios::binary);
	if (!f.is_open())
		std::cout << "File Open Failure\n";
	f.read((char*)&high_score, sizeof(high_score));
	f.close();
	if (score_snake_p1 > high_score)
	{
		std::ofstream o(SCORE_FILE_PATH, std::ios::trunc | std::ios::binary);
		if (!o.is_open())
			std::cout << "of open failure\n";
		o.write((char*)&score_snake_p1, sizeof(score_snake_p1));
		o.close();
	}

	if (!global_snake_list.empty())
		score_snake_p1 = global_snake_list.front()->getSnakeLenth();
	for (auto snake : global_snake_list)
	{
		delete snake;
	}
	global_snake_list.clear();
	if (food != nullptr)
		delete food;
	food = nullptr;
}
