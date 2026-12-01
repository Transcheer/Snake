#include"scene_manage.h"
#include<iostream>
#include"game_double_scene.h"
#include"game_single_scene.h"
#include"menu_scene.h"
#include"finish_scene.h"

extern Scene* game_double_scene;
extern Scene* game_single_scene;
extern Scene* finish_scene;
extern Scene* menu_scene;
extern Scene* exit_scene;

//设置当前场景
void SceneManage::set_all_scenes()
{
	all_scenes[SceneType::Game_Double] = new GameDoubleScene(0.1);
	all_scenes[SceneType::Game_Single] = new GameSingleScene();
	all_scenes[SceneType::Menu] = new MenuScene(_T("resource/snake_menu_background.png"));
	all_scenes[SceneType::Finish] = new FinishScene(_T("resource/snake_finish_background.png"));

	switch_to(SceneType::Menu);
}

//转换场景
void SceneManage::switch_to(SceneType type)
{
	if (type >= Scene_Null || type < 0)
		return;
	if (current_scene_type == type)
		return;
	if (all_scenes[type] == nullptr)
		return;
	if (all_scenes[current_scene_type] != nullptr)
		all_scenes[current_scene_type]->on_exit();
	current_scene_type = type;
	all_scenes[type]->on_enter();
}

void SceneManage::request_switch(SceneType type)
{
	if (type == SceneType::Exit)
	{
		is_game_running = false;
		return;
	}
	pending_scene_type = type;
}

void SceneManage::apply_pending_switch()
{
	if (pending_scene_type == Scene_Null)
		return;
	switch_to(pending_scene_type);
	pending_scene_type = Scene_Null;
}

bool SceneManage::is_running()const { return this->is_game_running; }

void SceneManage::on_update(int delta)
{
	all_scenes[current_scene_type]->on_update(delta);
}

void SceneManage::on_draw()
{
	all_scenes[current_scene_type]->on_draw();
}

void SceneManage::on_input(ExMessage& msg)
{
	all_scenes[current_scene_type]->on_input(msg);
}