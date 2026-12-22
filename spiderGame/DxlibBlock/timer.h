#pragma once

class Timer
{
private:

	long long startTime = 0;

	float elapsedTime = 0.0f;
	float bestTime = 0.0f;

	bool isRunning = false;

public:

	void Init();
	void Start();
	void Update();
	void Stop(bool isClear);
	void Draw();
};