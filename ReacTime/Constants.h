#include <SFML/Graphics.hpp>
#include <functional>
#include <optional>
#pragma once

constexpr unsigned int WindowHeight = 675;	// 16:9 ratio
constexpr unsigned int WindowWidth = 1200;	// 16:9 ratio

constexpr float NavBarHeight = 120.f;		// clicks above this belong to the navigation bar

constexpr float MinDelay = 1.f;				// random delay range of a reaction test (seconds)
constexpr float MaxDelay = 5.f;
