#include "DxLib.h"
#include "player.h"
#include "stage.h"
#include "hook.h"
#include"camera.h"

//型　 変数
Player player;

//定数
//基準FPS
constexpr float BASE_FPS = 240.0f;

//重力
constexpr float GRAVITY = 0.1f;

//初期化
void InitPlayer()
{
	player.x = 100.0f;
	player.y = 200.0f;


	player.vx = 0.0f;
	player.vy = 0.0f;


	player.isGameOver = false;
	player.isClear = false;
	player.isStarted = false;
}

//更新
void UpdatePlayer(float deltaTime)
{
	//終了時の更新不可
	if (player.isGameOver || player.isClear)
	{
		return;
	}

	//開始時hook処理の実行
	if (!player.isStarted)
	{
		UpdateHook();

		return;
	}

	//時間補正
	const float frameScale = deltaTime * BASE_FPS;

	//座標更新
	player.x += player.vx * frameScale;
	player.y += player.vy * frameScale;

	//クリア判定
	if (player.x >= CLEAR_X)
	{
		player.isClear = true;
		return;
	}

	//ゲームオーバー判定
	if (player.y >= GAME_OVER_Y)
	{
		player.isGameOver = true;
		return;
	}

	//重力追加
	player.vy += GRAVITY * frameScale;

	//hook更新
	UpdateHook();
}

void DrawPlayer()
{
	if (player.isGameOver || player.isClear)
	{


		const char clearText[] = "GAME CLEAR";
		const char gameOverText[] = "GAME OVER";
		const char guideText[] = " <  RETRY  :  [ ENTER ] > ";

		const int oldFontSize = GetFontSize();

		// 結果の文字を大きくして、白枠の中央に描く
		SetFontSize(RESULT_FONT_SIZE);

		const char* resultText = player.isClear ? clearText : gameOverText;
		const int resultLength = player.isClear
			? sizeof(clearText) - 1
			: sizeof(gameOverText) - 1;
		const int resultWidth = GetDrawStringWidth(resultText, resultLength);
		const unsigned int resultColor = player.isClear
			? GetColor(255, 255, 0)
			: GetColor(255, 0, 0);

		DrawString(
			CENTER_X - resultWidth / 2,
			CENTER_Y - GetFontSize() / 2,
			resultText,
			resultColor
		);

		// 操作案内を結果の下に描く
		SetFontSize(GUIDE_FONT_SIZE);
		const int guideWidth = GetDrawStringWidth(
			guideText, sizeof(guideText) - 1
		);

		DrawString(
			CENTER_X - guideWidth / 2,
			CENTER_Y + GUIDE_OFFSET_Y,
			guideText,
			GetColor(255, 255, 255)
		);

		SetFontSize(oldFontSize);
		return;
	}

	// プレイ中は白い丸を描く
	DrawCircle(
		static_cast<int>(player.x - cameraX),
		static_cast<int>(player.y - cameraY),
		10,
		GetColor(255, 255, 255),
		TRUE
	);
}