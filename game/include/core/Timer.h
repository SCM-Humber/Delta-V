#pragma once

class Timer {
private:
	float lifetime;
	float duration;
	bool isRunning = false;
public:
	Timer() = default;
	Timer(float d) : duration(d), lifetime(d) {};

	void Start();
	void Pause();
	void Reset();
	void Stop();
	bool isFinished();
	float getProgress();

	void Update(float deltaTime);
};