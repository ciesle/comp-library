#pragma once
#include<bits/stdc++.h>
using namespace std;


//chmax, chminして、最大値と二番目の最大値とかを返してくれる。chmaxとchminを同じインスタンスに対して同時に使ってはいけない
//fs, fs2: 最大値、そのインデックス
//sc, sc2: 2番めの最大値、そのインデックス
template<typename T, T zero = -1>
class top2 {
public:
	// value
	T fs, sc;
	// index
	int fs2, sc2;

	top2() :fs(zero), sc(zero), fs2(-1), sc2(-1) {}
	top2(T x, int index = 0) : fs(x), sc(zero), fs2(index), sc2(-1) {}

	void chmax(T x, int index = 0) {
		if (fs2 < 0 || ~fs2 && fs < x) {
			sc = fs;
			sc2 = fs2;
			fs = x;
			fs2 = index;
		}
		else if (sc2 < 0 || ~sc2 && sc < x) {
			sc = x;
			sc2 = index;
		}
	}
	void chmin(T x, int index = 0) {
		if (fs2 < 0 || ~fs2 && fs > x) {
			sc = fs;
			sc2 = fs2;
			fs = x;
			fs2 = index;
		}
		else if (sc2 < 0 || ~sc2 && sc > x) {
			sc = x;
			sc2 = index;
		}
	}
};