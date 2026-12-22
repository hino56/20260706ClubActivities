#include "DxLib.h"
#include "timer.h"

constexpr float MICROSECONDS_PER_SECOND = 1000000.0f;

// 初期化
void Timer::Init()
{
	startTime = 0;
	elapsedTime = 0.0f;
	isRunning = false;
}

// 計測開始
void Timer::Start()
{
	if (isRunning)
	{
		return;
	}

	startTime = GetNowHiPerformanceCount();
	isRunning = true;
}

// 経過時間の更新
void Timer::Update()
{
	if (!isRunning)
	{
		return;
	}

	elapsedTime =
		(GetNowHiPerformanceCount() - startTime)
		/ MICROSECONDS_PER_SECOND;
}

// 計測終了
void Timer::Stop(bool isClear)
{
	if (!isRunning)
	{
		return;
	}

	Update();

	isRunning = false;

	// 最短クリアタイムの更新
	if (isClear)
	{
		if (bestTime == 0.0f || elapsedTime < bestTime)
		{
			bestTime = elapsedTime;
		}
	}
}

// 描画
void Timer::Draw()
{
	DrawBox(
		10, 90,
		240, 165,
		GetColor(20, 20, 20),
		TRUE
	);

	DrawFormatString(
		20, 100,
		GetColor(255, 255, 255),
		"TIME : %.2f s", elapsedTime
	);

	DrawFormatString(
		20, 130,
		GetColor(255, 255, 0),
		"BEST : %.2f s", bestTime
	);
}