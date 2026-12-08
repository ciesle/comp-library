#pragma once
#include <bits/stdc++.h>
using namespace std;

//Mo's algorithm
//template: type of array, type of interval index
class Mo {
	int n;
	vector<pair<int, int>>qry;
public:
	Mo(int n) : n(n) {}

	void add(int l, int r) {
		qry.emplace_back(l, r);
	}

	//execute lambda functions and return new interval
	template<class LAdd, class LDel, class RAdd, class RDel, class Solve>
	void run(LAdd ladd, LDel ldel, RAdd radd, RDel rdel, Solve solve) {
		int q = qry.size();
		int m = max(1, int(n / sqrt(max(1, q))));

		vector<int>idx(q);
		iota(idx.begin(), idx.end(), 0);
		sort(idx.begin(), idx.end(), [&](int i, int j) {
			if (qry[i].first / m != qry[j].first / m) {
				return qry[i].first / m < qry[j].first / m;
			}
			return qry[i].second < qry[j].second;
			});

		int l = 0, r = 0;
		for (auto i : idx) {
			while (l > qry[i].first) ladd(--l);
			while (r < qry[i].second) radd(r++);
			while (l < qry[i].first) ldel(l++);
			while (r > qry[i].second) rdel(--r);
			solve(i);
		}
	}

	template<class Add, class Del, class Solve>
	void run(Add add, Del del, Solve solve) {
		run(add, del, add, del, solve);
	}
};