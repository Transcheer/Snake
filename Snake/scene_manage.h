#pragma once
#include"game_single_scene.h"
#include"game_double_scene.h"

class SceneManage
{
public:
	//场景枚举
	enum SceneType
	{
		Game_Double = 0,//双人游戏
		Game_Single,//单人游戏
		Menu,//菜单
		Finish,//结算界面
		Exit,  //退出游戏
		Scene_Null // 无场景
	};

	//设置当前场景
	void set_all_scenes();

	//请求更换场景//其他场景调用
	void request_switch(SceneType type);
	//执行更换场景//main函数调用
	void apply_pending_switch();
	bool is_running() const;
	
	void on_update(int delta);

	void on_draw();

	void on_input(ExMessage& msg);

private:
	//转换场景
	void switch_to(SceneType type);
	Scene* all_scenes[SceneType::Scene_Null + 1] = { nullptr };
	SceneType current_scene_type = SceneType::Scene_Null;
	SceneType pending_scene_type = SceneType::Scene_Null;

	bool is_game_running = true;
};