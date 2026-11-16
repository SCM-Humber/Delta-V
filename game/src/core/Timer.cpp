#include <core/Timer.h>

// Tell the timer to start running.
void Timer::Start() { isRunning = true; };

// tell the timer to stop running, but leave lifetime where it is.
void Timer::Pause() { isRunning = false; };

// Reset lifetime to duration. This will respect the current running status.
void Timer::Reset() { lifetime = duration; };

// Stop the timer and reset it.
void Timer::Stop() {
	isRunning = false;
	lifetime = duration;
};

// Return true if the timer is finished.
bool Timer::isFinished() { return lifetime <= 0.0f; };

// Return the progress of the timer as a normalized float
float Timer::getProgress() {
	// This prevents dividing by zero or negatives.
	if (duration <= 0.0f) return 1.0f;
	// Calculate the progress value to return.
	float progress = 1.0f - (lifetime / duration);
	// if progress is less than 0, set to 0
	// else if progress is greater than 1, set to 1
	// else return progress
	return (progress < 0.0f) ? 0.0f : ((progress > 1.0f) ? 1.0f : progress);
};

void Timer::Update(float deltaTime) {
	// If the timer is running and not finished...
	if (isRunning && lifetime > 0.0f) {
		// ... subtract deltatime from lifetime.
		lifetime -= deltaTime;
	}
};