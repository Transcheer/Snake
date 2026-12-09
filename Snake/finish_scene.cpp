#include"finish_scene.h"
#include"scene_manage.h"
#include"common.h"
#include<fstream>
extern SceneManage scene_manage;
extern int score_snake_p1;
extern int score_snake_p2;
FinishScene::FinishScene(LPCTSTR bk_path)
{
	loadimage(&finish_scene_background_image, bk_path, WIN_WIDTH, WIN_HEIGHT, true);
	is_background_img_loaded = finish_scene_background_image.getwidth() > 0;
	finish_complete_timer.set_one_shot(false);
	finish_complete_timer.set_wait_time(2000);
	finish_complete_timer.set_callback([&] {can_exit_finish_scene = true; });
}
void FinishScene::on_enter()
{
	is_single_game = (score_snake_p1 > 0 && score_snake_p2 < 0);
	finish_complete_timer.resart();
}
void FinishScene::on_draw()
{
	//绘制背景
	if (is_background_img_loaded)
		putimage(0, 0, &finish_scene_background_image);
	settextstyle(60, 0, _T("微软雅黑"), 0, 0, 0, false, false, false);
	static TCHAR str[64];
	static TCHAR str1[64];
	static TCHAR str2[64];
	if (is_single_game)
	{
		_stprintf_s(str, _T("Player1:%d"), score_snake_p1);
		settextcolor(RED);
		outtextxy(0, 0, str);
	}
	else
	{
		_stprintf_s(str1, _T("Player 1: %d"), score_snake_p1);
		settextcolor(RED);
		outtextxy(0, 0, str1);
		_stprintf_s(str2, _T("Player 2: %d"), score_snake_p2);
		settextcolor(GREEN);
		outtextxy(WIN_WIDTH * 0.6, 0, str2);
	}
	if (can_exit_finish_scene)
	{
		outtextxy(WIN_WIDTH / 3.5 + 2, WIN_HEIGHT - WIN_HEIGHT_STATUS + 2, _T("按任意键继续"));
		settextcolor(LIGHTBLUE - 50);
		outtextxy(WIN_WIDTH / 3.5, WIN_HEIGHT - WIN_HEIGHT_STATUS, _T("按任意键继续"));
	}
}
void FinishScene::on_input(ExMessage& msg)
{
	if (can_exit_finish_scene)
		if (msg.message == WM_KEYDOWN)
		{
			scene_manage.request_switch(SceneManage::Menu);
			mciSendString(_T("play button_audio from 0"), NULL, 0, NULL);
		}
}
void FinishScene::on_update(int delta)
{
	finish_complete_timer.on_update(delta);
}
void FinishScene::on_exit()
{
	score_snake_p1 = -1;
	score_snake_p2 = -1;
	can_exit_finish_scene = false;
}
