#pragma once

class Timer {
private:
	float lifetime = 0.0f;
	float duration = 0.0f;
	bool isRunning = false;
public:
	Timer() = default;
	explicit Timer(const float d) : lifetime(d), duration(d) {};

	void Start();
	void Pause();
	void Reset();
	void Stop();
	bool isFinished();
	float getProgress();

	void Update(float deltaTime);
};