#pragma once
#include<bits/stdc++.h>
#include"../math/modint.h"
#include"ntt.h"
using namespace std;

class fps {
public:
	using T = mint;
	vector<T>dat;
	fps() {}
	fps(int size) {
		dat.resize(size + 1);
	}
	fps(vector<T>v) { swap(dat, v); }
	static fps one(int n) {
		return fps(vector<T>(n + 1, 1));
	}
	T& operator[](int i) {
		return dat[i];
	}
	void resize(int n) {
		dat.resize(n + 1, T(0));
	}
	void clamp(int n) {
		if (n + 1 < dat.size()) dat.resize(n + 1);
	}
	fps prefix(int n) const {
		fps res = fps(n);
		for (int i = min(n, size()); i >= 0; i--) {
			res.dat[i] = dat[i];
		}
		return res;
	}
	int size() const {
		return int(dat.size()) - 1;
	}
	inline T get(int i) const {
		return dat[i];
	}
	fps inv(int n) const {
		n++;
		fps res = fps(vector<T>(1, T(1) / dat[0]));
		while ((res.size() + 1) < n) {
			int m = min((res.size() + 1) * 2, n);
			fps t = (prefix(m - 1) * res);
			t.resize(m - 1);
			for (auto& g : t.dat) g = -g;
			t[0] += T(2);
			res = (res * t);
			res.resize(m - 1);
		}
		return res;
	}
	void operator+=(const fps& b) {
		if (size() < b.size()) resize(b.size());
		for (int i = 0; i <= min(size(), b.size()); i++) {
			dat[i] += b.get(i);
		}
	}
	void operator-=(const fps& b) {
		if (size() < b.size()) resize(b.size());
		for (int i = 0; i <= min(size(), b.size()); i++) {
			dat[i] -= b.get(i);
		}
	}
	void operator*=(const fps& b) {
		int n = max(size(), b.size());
		dat = convolution(dat, b.dat);
		resize(n);
	}
	void operator*=(const T& b) {
		for (auto& g : dat) g *= b;
	}
	void operator/=(const fps& b) {
		int n = max(size(), b.size());
		(*this) *= b.inv(n);
		resize(n);
	}
	void operator/=(const T& b) {
		for (auto& g : dat) g /= b;
	}
	fps operator+(const fps& b) {
		fps ret = *this;
		ret += b;
		return ret;
	}
	fps operator-(const fps& b) {
		fps ret = *this;
		ret -= b;
		return ret;
	}
	fps operator*(const fps& b) {
		fps ret = *this;
		ret *= b;
		return ret;
	}
	fps operator*(const T& b) {
		fps ret = *this;
		ret *= b;
		return ret;
	}
	fps operator/(const fps& b) {
		fps ret = *this;
		ret /= b;
		return ret;
	}
	fps operator/(const T& b) {
		fps ret = *this;
		ret /= b;
		return ret;
	}
	friend ostream& operator<<(ostream& os, const fps& v) {
		os << "[ ";
		for (size_t i = 0; i < v.dat.size(); i++) os << v.dat[i] << (i == v.dat.size() - 1 ? "" : " ");
		os << " ]";
		return os;
	}
	fps pow(long long x, int clamp = -1) {
		fps res = fps(vector<T>({ 1 }));
		fps v = *this;
		while (x > 0) {
			if ((x & 1) == 1) {
				res *= v;
				if (~clamp && clamp < res.size()) res.resize(clamp);
			}
			x >>= 1;
			if (x > 0) v *= v;
			if (~clamp && clamp < v.size()) v.resize(clamp);
		}
		return res;
	}
	fps diff() {
		fps ret(max(0, size() - 1));
		for (int i = 1; i <= size(); i++) ret[i - 1] = dat[i] * i;
		return ret;
	}
	fps integral() {
		fps ret(size() + 1);
		for (int i = 0; i <= size(); i++) ret[i + 1] = dat[i] / T(i + 1);
		return ret;
	}
	fps log(int n) {
		fps res = (diff() * inv(n - 1)).integral();
		res.clamp(n);
		return res;
	}
	fps exp(int n) {
		fps res = fps(vector<T>(1, T(1)));
		fps one = fps(vector<T>(1, T(1)));
		while (res.size() < n) {
			int m = min((res.size() + 1) * 2, n + 1);
			res = res * (one - res.log(m - 1) + prefix(m - 1));
			res.resize(m - 1);
		}
		return res;
	}
};

fps merge_fps(vector<fps>v, int n) {
	priority_queue<pair<int, int>, vector<pair<int, int>>, greater<pair<int, int>>>p;
	vector<int>sz(v.size());
	for (int i = 0; i < v.size(); i++) {
		p.push(make_pair(v[i].size(), i));
	}
	while (p.size() > 1) {
		auto a = p.top();p.pop();
		auto b = p.top();p.pop();
		v[a.second] = v[a.second] * v[b.second];
		v[a.second].clamp(n);
		vector<fps::T>().swap(v[b.second].dat);
		p.push(make_pair(v[a.second].size(), a.second));
	}
	return v[p.top().second];
}


fps conv(const fps& a, const fps& b) {
	return fps(convolution(a.dat, b.dat));
}