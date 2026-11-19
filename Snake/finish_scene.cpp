#include"finish_scene.h"
#include"scene_manage.h"

extern SceneManage scene_manage;

extern int score_snake_p1;
extern int score_sanke_p2;

FinishScene::FinishScene()
{
	
}

void FinishScene::on_enter()
{
	can_switch_next_scene = false;
}
void FinishScene::on_draw()
{
	setbkcolor(WHITE);
}
void FinishScene::on_input(ExMessage& msg)
{
	if (msg.message == WM_KEYDOWN && msg.vkcode == VK_ESCAPE)
	{
		can_switch_next_scene = true;
	}
}
void FinishScene::on_update(int delta)
{
	if(can_switch_next_scene)
	scene_manage.request_switch(SceneManage::Menu);
}
void FinishScene::on_exit()
{
	can_switch_next_scene = false;
}
