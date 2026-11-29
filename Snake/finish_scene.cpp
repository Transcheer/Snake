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
	finish_complete_timer.set_wait_time((score_snake_p1 > score_snake_p2 ? score_snake_p1 : score_snake_p2) * p1_column_grow_speed + 5000);
	finish_complete_timer.set_callback([&] {can_exit_finish_scene = true; });
}

void FinishScene::on_enter()
{
	//存储
	std::fstream f("score.dat", std::ios::in | std::ios::binary);
	if (f.is_open())
	{
		std::cout << "File open successfully!\n";
		int history_score;
		f.read((char*)&history_score, sizeof(history_score));
		//if (score_snake_p1 > history_score)
		//	f.write((char*)&history_score, sizeof(history_score));
		f.close();
	}
	else
	{
		std::cout << "File open failure!\n";
	}


	is_single_game = (score_snake_p1 > 0 && score_snake_p2 < 0);
	finish_complete_timer.resart();
	//std::cout << "is_single_game:" << is_single_game << "\n";
}
void FinishScene::on_draw()
{
	//绘制背景
	if (is_background_img_loaded)
		putimage(0, 0, &finish_scene_background_image);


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

	settextcolor(LIGHTBLUE);
	settextstyle(60, 0, _T("微软雅黑"), 0, 0, 0, false, false, false);
	static TCHAR str[64];
	_stprintf_s(str, _T("1P: %d   2P: %d"), score_snake_p1, score_snake_p2);
	outtextxy(0, 0, str);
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
}
void FinishScene::on_exit()
{
	score_snake_p1 = -1;
	score_snake_p2 = -1;
	can_exit_finish_scene = false;
}
