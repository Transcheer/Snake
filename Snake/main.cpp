//头文件
#include<graphics.h>
#include"game_single_scene.h"
#include"snake.h"
#include"item.h"
#include"scene.h"
#include"menu_scene.h"
#include"exit_scene.h"
#include"scene_manage.h"
#include"timer.h"
#include<vector>
#include"common.h"
#include<mmsystem.h>
#pragma comment(lib,"Winmm.lib")
#pragma comment(linker, "/SUBSYSTEM:WINDOWS /ENTRY:mainCRTStartup")
std::vector<Snake*> global_snake_list;
Item* food = nullptr;

Scene* game_double_scene = nullptr;
Scene* game_single_scene = nullptr;
Scene* finish_scene = nullptr;
Scene* menu_scene = nullptr;
Scene* exit_scene = nullptr;
SceneManage scene_manage;
bool is_game_running = true;
int score_snake_p1 = -1;
int score_snake_p2 = -1;

void load_audio_resources()
{
	mciSendString(_T("open resource/background_music.wav alias bgm_audio"), NULL, 0, NULL);
	mciSendString(_T("open resource/button_click.wav alias button_audio"), NULL, 0, NULL);
	mciSendString(_T("open resource/snake_eat_food.wav alias eat_audio"), NULL, 0, NULL);
}
int main()
{
	load_audio_resources();
	initgraph(WIN_WIDTH, WIN_HEIGHT);
	setbkmode(TRANSPARENT);
	settextstyle(24, 0, _T("微软雅黑"));
	scene_manage.set_all_scenes();
	ExMessage msg;
	int FPS = 120;
	////mciSendString(_T("play bgm_audio from 0"), NULL, 0, NULL);
	//mciSendString(_T("play bgm_audio repeat"), NULL, 0, NULL);
	PlaySound(_T("resource/background_music.wav"), NULL,
		SND_FILENAME | SND_ASYNC | SND_LOOP);

	BeginBatchDraw();
	while (scene_manage.is_running())
	{
		DWORD frame_start_time = GetTickCount();
		while (peekmessage(&msg))
		{
			scene_manage.on_input(msg);
		}
		scene_manage.apply_pending_switch();
		if (!scene_manage.is_running())
			break;
		//逻辑处理
		static DWORD last_tick_time = GetTickCount();
		DWORD current_tick_time = GetTickCount();
		DWORD delta_tick = current_tick_time - last_tick_time;
		//逻辑更新
		scene_manage.on_update(delta_tick);
		last_tick_time = current_tick_time;

		cleardevice();
		//画面处理
		scene_manage.on_draw();
		FlushBatchDraw();

		//控制帧率
		DWORD frame_end_time = GetTickCount();
		DWORD frame_delta_time = frame_end_time - frame_start_time;
		if (frame_delta_time < 1000 / FPS)
		{
			Sleep(1000 / FPS - frame_delta_time);
		}
	}
	EndBatchDraw();
	closegraph();
	return 0;
}