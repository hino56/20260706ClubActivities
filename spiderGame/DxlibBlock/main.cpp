#include"DxLib.h"
#include "player.h"
#include "hook.h"
#include"camera.h"
#include"stage.h"
#include "timer.h"


int WINAPI WinMain(HINSTANCE, HINSTANCE, LPTSTR, int)
{

	//ゲーム画面の設定(TRUE:ウィンドウモード)(FALSE:フルスクリーンモード)
	ChangeWindowMode(FALSE);


	//画面のサイズと色数の設定(画面の横幅、画面の高さ、色の深さ)
	SetGraphMode(1000, 720, 32);


	//ゲームウィンドウのタイトル設定
	SetWindowText("SpiderGame");


	//初期化失敗時の終了設定
	if (DxLib_Init() == -1)
	{
		return -1;
	}

	// タイトル画像は起動時に一度だけ読み込む
	const int titleImage = LoadGraph("stage/title.png");
	bool isTitle = true;


	//stageの初期化
	InitStage();

	//裏画面へのみ表示
	SetDrawScreen(DX_SCREEN_BACK);


	bool wasSpaceDown = false;

	// インスタンス
	Timer timer;

	//1秒当たりのマイクロ秒
	constexpr float MICROSECONDS_PER_SECOND = 1000000.0f;

	//前回の時間保存
	LONGLONG oldTime = GetNowHiPerformanceCount();

	//ゲームを動かし続けるループ
	while (ProcessMessage() == 0)
	{
		//現在時間の取得
		LONGLONG nowTime = GetNowHiPerformanceCount();

		//経過時間の計算
		float deltaTime = (nowTime - oldTime) / MICROSECONDS_PER_SECOND;

		//時間の保存
		oldTime = nowTime;

		ClearDrawScreen();    //画面を真っ白(リセット)にする


		const bool isSpaceDown = CheckHitKey(KEY_INPUT_RETURN) != 0;
		const bool spacePressed = isSpaceDown && !wasSpaceDown;
		wasSpaceDown = isSpaceDown;

		if (isTitle)
		{
			// 画像の横幅を画面に合わせ、16:9の比率で高さを決める
			const int titleWidth = 1000;
			const int titleHeight = titleWidth * 9 / 16;

			// 上下の余白が同じになるように、画像の開始位置を決める
			const int titleY = (720 - titleHeight) / 2;

			if (titleImage != -1)
			{
				DrawExtendGraph(
					0, titleY,                          // 画像の左上
					titleWidth, titleY + titleHeight,   // 画像の右下
					titleImage, FALSE
				);
			}

			//タイトル画像の内側に、黄色い枠を描く
			const int borderWidth = 3;
			const unsigned int borderColor = GetColor(255, 255, 255);

			for (int i = 0; i < borderWidth; ++i)
			{
				DrawBox(
					i, titleY + i,                               // 枠の左上
					titleWidth - 1 - i, titleY + titleHeight - 1 - i, // 枠の右下
					borderColor, FALSE                           // 塗りつぶさず輪郭だけ描く
				);
			}

			SetFontSize(28);

			// スタート案内を中央に表示する
			const char startText[] = " < START  :  [ ENTER ] > ";
			const int textWidth = GetDrawStringWidth(
				startText, sizeof(startText) - 1
			);

			DrawString(
				(1000 - textWidth) / 2,
				titleY + titleHeight * 70 / 100 - 5, // 画像の上端から75%の位置
				startText,
				GetColor(255, 255, 255)
			);

			if (spacePressed)
			{
				InitPlayer();  // 初期位置に戻し、isClear を false にする
				InitHook();    // フックを初期状態に戻す
				timer.Init();
				isTitle = false;
			}

			ScreenFlip();
			continue; // タイトル表示中は、この下のゲーム処理を飛ばす
		}
		else if (!isTitle && (player.isClear || player.isGameOver) && spacePressed)
		{
			isTitle = true;
		}



		// 更新前の開始状態を保存
		const bool wasStarted = player.isStarted;

		// プレイヤーの更新
		UpdatePlayer(deltaTime);

		// 初回のフック接続時に計測開始
		if (player.isStarted && !wasStarted)
		{
			timer.Start();
		}

		// 経過時間の更新
		timer.Update();

		// ゲーム終了時に計測を停止
		if (player.isClear || player.isGameOver)
		{
			timer.Stop(player.isClear);
		}

		// カメラの更新
		UpdateCamera();



		// タイトル画像と同じ表示サイズにする
		const int viewWidth = 1000;
		const int viewHeight = viewWidth * 9 / 16; // 562
		const int viewY = (720 - viewHeight) / 2;  // 上の余白は79
		const int viewBottom = viewY + viewHeight;

		// ゲームの描画を、タイトルと同じ範囲に収める
		SetDrawArea(0, viewY, viewWidth, viewBottom);

		DrawGround();
		DrawPlayer();
		DrawHook();
		timer.Draw();

		// 描画範囲を画面全体に戻す
		SetDrawArea(0, 0, 1000, 720);

		// ゲーム画面の内側に3ピクセルの白枠を描く
		const int borderWidth = 3;
		const unsigned int borderColor = GetColor(255, 255, 255);

		for (int i = 0; i < borderWidth; ++i)
		{
			DrawBox(
				i, viewY + i,                            // 左上
				viewWidth - 1 - i, viewBottom - 1 - i,   // 右下
				borderColor, FALSE                       // 輪郭だけ描く
			);
		}

		ScreenFlip();   //裏画面の完成品を表に描画する


		//終了処理
		if (CheckHitKey(KEY_INPUT_ESCAPE))
		{
			break;
		}
	}

	DxLib_End();    //ゲーム終了時にDxLibを終了させる
	return 0;     //プログラムが正常に終了した合図
}