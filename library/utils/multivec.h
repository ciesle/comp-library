
#pragma once
#include <bits/stdc++.h>

template<typename T>
T mvec(const T& value) {
	return value;
}

template<typename T, typename Size, typename Next, typename... Args>
auto mvec(Size size, Next next, Args... args) {
	static_assert(std::is_integral_v<Size>, "multivec sizes must be integers");
	auto inner = mvec<T>(next, args...);
	return std::vector<decltype(inner)>(static_cast<std::size_t>(size), inner);
}

// auto a = mvec<T>(1, 2, 0)