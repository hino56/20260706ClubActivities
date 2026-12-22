#pragma once
class Player
{
public:
	//floatを使用→少数が使える→動きが滑らかに
	float x, y;			//playerの座標

	/*VECTOR positionTest;*/

	float vx, vy;       //playerの速度

	bool isGameOver;

	bool isClear;

	bool isStarted = false;


};

//playerを複数のcppで使用できるようにする
extern Player player;

//定数
const float GAME_OVER_Y = 650.0f;
const float CLEAR_X = 6000.0f;
const int CENTER_X = 500;

const int CENTER_Y = 275;
const int RESULT_FONT_SIZE = 48;
const int GUIDE_FONT_SIZE = 20;
const int GUIDE_OFFSET_Y = 50;

//関数
void InitPlayer();
void UpdatePlayer(float deltaTime);
void DrawPlayer();
void DrawGround();