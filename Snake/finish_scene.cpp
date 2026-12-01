#include"finish_scene.h"
#include"scene_manage.h"
#include"common.h"
#include<fstream>
#include<iostream>

extern SceneManage scene_manage;

extern int score_snake_p1;
extern int score_snake_p2;

FinishScene::FinishScene(LPCTSTR bk_path)
{

	loadimage(&finish_scene_background_image, bk_path, WIN_WIDTH, WIN_HEIGHT, true);
	is_background_img_loaded = finish_scene_background_image.getwidth() > 0;

	finish_complete_timer.set_one_shot(false);
	finish_complete_timer.set_wait_time(5000);
	finish_complete_timer.set_callback([&] {can_exit_finish_scene = true; });
}

void FinishScene::on_enter()
{
	////存储
	//std::fstream f(SCORE_FILE_PATH, std::ios::in | std::ios::binary);
	//int history_score = 0;
	//if (!f.is_open())
	//	std::cout << "File1 open failure!\n";
	//f.read((char*)&history_score, sizeof(history_score));
	//f.close();
	//f.open(SCORE_FILE_PATH, std::ios::out | std::ios::binary);
	//if (!f.is_open())
	//	std::cout << "File2 open failure!\n";
	//if (score_snake_p1 > history_score)
	//{
	//	f.write((char*)&score_snake_p1, sizeof(score_snake_p1));
	//}
	//f.close();

	is_single_game = (score_snake_p1 > 0 && score_snake_p2 < 0);
	finish_complete_timer.resart();

	//p1_column_length = 0;
	//p2_column_length = 0;
	//if (is_single_game)
	//{
	//	p1_draw_position_POINT.x = WIN_WIDTH_BOARD / 2 - 1;
	//	p2_draw_position_POINT.x = -1;
	//	p1_draw_position_POINT.y = WIN_HEIGHT_BOARD;
	//	p2_draw_position_POINT.y = -1;
	//}
	//else
	//{
	//	p1_draw_position_POINT.x = WIN_WIDTH_BOARD / 3;
	//	p2_draw_position_POINT.x = WIN_HEIGHT_BOARD - WIN_WIDTH_BOARD;
	//	p1_draw_position_POINT.y = 0;
	//	p2_draw_position_POINT.y = 0;
	//}
}
void FinishScene::on_draw()
{
	//绘制背景
	if (is_background_img_loaded)
		putimage(0, 0, &finish_scene_background_image);

	//setfillcolor(RED);
	//solidroundrect(p1_draw_position_POINT.x * GRID, p1_column_length, p1_draw_position_POINT.x * GRID + GRID,
	//	p1_draw_position_POINT.y * GRID + GRID, GRID * 0.15, GRID * 0.15);
	//setbkcolor(RGB(225, 255, 255));
	//setlinecolor(RGB(220, 250, 250));
	////for (int i = WIN_HEIGHT_BOARD; i >= 0; i--)
	////{
	////	line(0, i * GRID, WIN_WIDTH, i * GRID);
	////}
	//for (int i = 0; i <= WIN_WIDTH_BOARD * 6; i++)
	//{
	//	line(i * GRID / 6, 0, i * GRID / 6, WIN_HEIGHT);
	//}

	//setfillcolor(RGB(255, 215, 0));
	//solidroundrect(0, WIN_HEIGHT - WIN_HEIGHT_STATUS * 1.8, WIN_WIDTH, WIN_HEIGHT + WIN_HEIGHT_STATUS, GRID * 2, GRID * 2);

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
		_stprintf_s(str1, _T("Player1:%d"), score_snake_p1);
		settextcolor(RED);
		outtextxy(0, 0, str);
		_stprintf_s(str2, _T("Player2:%d"), score_snake_p2);
		settextcolor(GREEN);
		outtextxy(WIN_WIDTH/2, 0, str);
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
			scene_manage.request_switch(SceneManage::Menu);

}
void FinishScene::on_update(int delta)
{
	finish_complete_timer.on_update(delta);
	//static int pass_time = 0;
	//pass_time += delta;
	//if (pass_time >= 1.0 / p1_column_grow_speed)
	//	p1_column_length++;
	//if (!is_single_game)
	//	if (pass_time >= 1.0 / p2_column_grow_spped)
	//		p2_column_length++;
}
void FinishScene::on_exit()
{
	score_snake_p1 = -1;
	score_snake_p2 = -1;
	can_exit_finish_scene = false;
}
