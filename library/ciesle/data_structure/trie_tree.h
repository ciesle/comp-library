#pragma once
#include<bits/stdc++.h>
using namespace std;
/*
頂点数、辺、ある頂点のノードリストをタプルとして返す
頂点は抽象的な概念で、そこから伸びる辺が文字に対応する。
行き先が-1の場合、その頂点はない。
辺の番号が文字に対応している。
ノードリストは重いので、不要なら消すのもあり
*/

namespace Trie_Tree {
	constexpr char base = 'a';
}
tuple<int, vector<array<int, 26>>, vector<vector<int>>>trie_tree(vector<string>& s) {
	int n = s.size(), m = 1;
	constexpr char char_size = 26;
	vector<array<int, 26>>e(1, array<int, 26>());
	e[0].fill(-1);
	vector<vector<int>>pos(1);
	for (int i = 0;i < n;i++) {
		int t = 0;
		for (int j = 0;j < s[i].size();j++) {
			if (e[t][s[i][j] - Trie_Tree::base] < 0) {
				e.emplace_back(array<int, 26>());
				e.back().fill(-1);
				pos.emplace_back();
				e[t][s[i][j] - Trie_Tree::base] = m;
				t = m++;
			}
			else t = e[t][s[i][j] - Trie_Tree::base];
		}
		pos[t].emplace_back(i);
	}
	return forward_as_tuple(m, e, pos);
}

//pos idx, length of matched prefix
pair<int, int>trace_trie_tree(vector<array<int, 26>>& e, string& s) {
	int t = 0;
	for (int i = 0; i < s.size(); i++) {
		if (e[t][s[i] - Trie_Tree::base] == -1) return make_pair(t, i);
		t = e[t][s[i] - Trie_Tree::base];
	}
	return make_pair(t, s.size());
}