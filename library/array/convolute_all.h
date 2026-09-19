#include <bits/stdc++.h>
using namespace std;
#include "ntt.h"

template<typename T>
vector<T> convolute_all(vector<vector<T>>& a) {
	using pi = pair<int, int>;
	priority_queue<pi, vector<pi>, greater<pi>> q;
	rep(i, a.size()) q.push(pi{ a[i].size(), i });
	while (q.size() > 1) {
		pi u = q.top();q.pop();
		pi v = q.top();q.pop();
		a[u.second] = convolution(a[u.second], a[v.second]);
		q.push(pi{ a[u.second].size(), u.second });
	}
	return a[q.top().second];
}
