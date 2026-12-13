#pragma once
#include <SFML/Graphics.hpp>
#include <cstdio>
#include <functional>
#include <optional>

constexpr unsigned int WindowHeight = 675;	// 16:9 ratio
constexpr unsigned int WindowWidth = 1200;	// 16:9 ratio

constexpr float NavBarHeight = 120.f;		// clicks above this belong to the navigation bar

constexpr float MinDelay = 1.f;				// default random delay range of a reaction test (seconds)
constexpr float MaxDelay = 5.f;

constexpr float DelayLimitLow = 0.5f;		// range the delay sliders allow (seconds);
constexpr float DelayLimitHigh = 5.f;		// the graph's x axis ends at 5 s
constexpr int MaxClicks = 50;				// most clicks a multi click or target test can have

constexpr float UiScale = 4.f;				// menu art is drawn this many times bigger (keeps pixels crisp)
