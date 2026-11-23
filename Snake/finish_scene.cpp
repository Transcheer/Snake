#include"finish_scene.h"
#include"scene_manage.h"
#include<iostream>

extern SceneManage scene_manage;

extern int score_snake_p1;
extern int score_sanke_p2;

FinishScene::FinishScene(LPCTSTR bk_path)
{
	loadimage(&finish_scene_background_image, bk_path, WIN_WIDTH, WIN_HEIGHT, true);
	is_background_img_loaded = finish_scene_background_image.getwidth() > 0;
}

void FinishScene::on_enter()
{
	is_single_game = (score_snake_p1 > 0 && score_sanke_p2 < 0);
	finish_complete_timer.set_one_shot(true);
	finish_complete_timer.set_wait_time((score_snake_p1 > score_sanke_p2 ? score_snake_p1 : score_sanke_p2) * p1_column_grow_speed + 5000);


	std::cout << "is_single_game:" << is_single_game << "\n";
}
void FinishScene::on_draw()
{
	//绘制背景
	if (is_background_img_loaded)
		putimage(0, 0, &finish_scene_background_image);
	setbkcolor(RGB(225, 255, 255));
	setlinecolor(RGB(220, 250, 250));
	for (int i = WIN_HEIGHT_BOARD; i >= 0; i--)
	{
		line(0, i * GRID, WIN_WIDTH, i * GRID);
	}
	for (int i = 0; i <= WIN_WIDTH_BOARD; i++)
	{
		line(i * GRID, 0, i * GRID, WIN_HEIGHT);
	}

	setfillcolor(RGB(255, 215, 0));
	solidroundrect(0, WIN_HEIGHT - WIN_HEIGHT_STATUS*1.8, WIN_WIDTH, WIN_HEIGHT + WIN_HEIGHT_STATUS, GRID * 2, GRID * 2);
	//绘制提示，按任意键继续
	settextcolor(LIGHTBLUE);
	settextstyle(50, 0, _T("微软雅黑"));
	outtextxy(WIN_WIDTH / 4, WIN_HEIGHT / 5, _T("按任意键继续"));

}
void FinishScene::on_input(ExMessage& msg)
{
	if (msg.message == WM_KEYDOWN)
	{
		scene_manage.request_switch(SceneManage::Menu);
	}
}
void FinishScene::on_update(int delta)
{

}
void FinishScene::on_exit()
{
	score_snake_p1 = -1;
	score_sanke_p2 = -1;
	can_exit_finish_scene = false;
}
