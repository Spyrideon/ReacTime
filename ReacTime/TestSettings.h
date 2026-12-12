#pragma once
#include "Constants.h"

// which kind of reaction test runs when start is pressed
enum class TestMode {
	Single,		// one click: wait for green, then click
	Multi,		// several clicks in a row, a new random delay before each one
	Target		// a target appears at a random spot after the delay, click it
};

// every setting of a test, changed live by the test menu
struct TestSettings {
	TestMode mode = TestMode::Single;
	int clicks = 20;				// clicks per test (Multi and Target)
	float minDelay = MinDelay;		// random delay range before each click (seconds)
	float maxDelay = MaxDelay;
	float targetSize = 64.f;		// size of the target on screen (pixels)
};
