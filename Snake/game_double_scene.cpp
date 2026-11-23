#include"game_double_scene.h"
#include"scene_manage.h"
#include"common.h"
#include"snake.h"
#include"snake_2p.h"

extern std::vector<Snake*> global_snake_list;
extern Item* food;
extern SceneManage scene_manage;

extern int score_snake_p1;
extern int score_sanke_p2;

GameDoubleScene::GameDoubleScene()
{
	game_double_timer.set_one_shot(true);
	game_double_timer.set_wait_time(1000 * 5 *60);
	game_double_timer.set_callback([&] {is_game_double_over = true; });
}

void GameDoubleScene::on_enter()
{
	game_double_timer.resume();

	score_sanke_p2 = -1;
	score_snake_p1 = -1;
	setbkcolor(RGB(137, 207, 240));
	setlinecolor(WHITE - 100);
	global_snake_list.push_back(new Snake(POINT(WIN_WIDTH_BOARD / 4, WIN_HEIGHT_BOARD / 2), RED, 4));
	global_snake_list.push_back(new Snake2P(POINT(WIN_WIDTH_BOARD - WIN_WIDTH_BOARD / 4, WIN_HEIGHT_BOARD / 2), GREEN, 4));
	food = new Item(Item::Food, 5, RGB(144, 238, 144));
}

void GameDoubleScene::on_update(int delta)
{
	food->on_update(delta);

	for (auto snake : global_snake_list)
	{
		snake->on_update(delta);
	}
	game_double_timer.on_update(delta);

	int over_time = game_double_timer.get_wait_time() - game_double_timer.get_pass_time();
	game_over_time_minutes = over_time / 1000 / 60;
	game_over_timer_second = (over_time / 1000) % 60;
	game_over_timer_minisecond = round(over_time % 1000 / 10.0);
}

void GameDoubleScene::on_draw()
{
	for (int i = WIN_HEIGHT_BOARD; i >= 0; i--)
	{
		line(0, i * GRID + WIN_HEIGHT_STATUS, WIN_WIDTH, i * GRID + WIN_HEIGHT_STATUS);
	}
	for (int i = 0; i <= WIN_WIDTH_BOARD; i++)
	{
		line(i * GRID, WIN_HEIGHT_STATUS, i * GRID, WIN_HEIGHT);
	}
	food->on_draw();

	for (auto snake : global_snake_list)
	{
		snake->on_draw();
	}

	settextstyle(24, 0, _T("微软雅黑"));
	static TCHAR str[64];
	_stprintf_s(str, _T("%2d:%2d:%2d"), game_over_time_minutes, game_over_timer_second, game_over_timer_minisecond);
	settextcolor(RGB(211, 211, 211));
	outtextxy(WIN_WIDTH / 4, 0, str);
}

void GameDoubleScene::on_input(ExMessage& msg)
{

	for (auto snake : global_snake_list)
	{
		snake->on_input(msg);
	}
	if (msg.message == WM_KEYDOWN && msg.vkcode == VK_ESCAPE)
	{
		scene_manage.request_switch(SceneManage::SceneType::Finish);
	}
}

void GameDoubleScene::on_exit()
{
	if (global_snake_list.size() >= 2)
	{
		score_snake_p1 = global_snake_list.front()->getSnakeLenth();
		score_sanke_p2 = global_snake_list[1]->getSnakeLenth();
	}
	for (auto snake : global_snake_list)
	{
		delete snake;
	}
	global_snake_list.clear();
	if (food != nullptr)
		if (food != nullptr)
			delete food;
	food = nullptr;
}