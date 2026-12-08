#include<bits/stdc++.h>
using namespace std;

template <typename T>
class Segtree;

template <typename T>
struct debug_segtree_access : Segtree<T> {
	static int size(const Segtree<T>& value) {
		return value.*&debug_segtree_access::n;
	}
};

template <typename T>
void print_debug(Segtree<T>& value, vector<int> hist = vector<int>(), int idx = -1, int indent = 0);

template <typename T>
struct is_vector : std::false_type {};
template <typename T, typename A>
struct is_vector<std::vector<T, A>> : std::true_type {};

template <typename T>
struct is_pair : std::false_type {};
template <typename T, typename U>
struct is_pair<std::pair<T, U>> : std::true_type {};

template <typename T>
struct is_map : std::false_type {};
template <typename K, typename V, typename C, typename A>
struct is_map<std::map<K, V, C, A>> : std::true_type {};

template <typename T>
struct is_set : std::false_type {};
template <typename K, typename C, typename A>
struct is_set<std::set<K, C, A>> : std::true_type {};

template <typename T>
int preflight_debug(const T& value) {
	int ret = 0;
	if constexpr (is_vector<T>::value) ret = value.empty() ? 1 : preflight_debug(value[0]) + 1;
	return ret;
}
template <typename T>
void print_debug(const T& value, vector<int>hist = vector<int>(), int idx = -1, int indent = 0) {
	if constexpr (is_vector<T>::value) {
		int dept = preflight_debug(value);
		if (idx == 0)  cerr << endl;
		cerr << string(indent, ' ');
		if (dept > 1 && ~idx) {
			cerr << "(";
			for (int i = 0;i < hist.size();i++) cerr << hist[i] << (i == hist.size() - 1 ? ")" : ", ");
		}
		cerr << "[ ";
		for (size_t i = 0; i < value.size(); ++i) {
			hist.push_back(i);
			print_debug(value[i], hist, (i == 0 ? 0 : (i == value.size() - 1 ? 2 : 1)), indent + 2);
			hist.pop_back();
		}
		if (dept > 1) cerr << string(indent, ' ');
		cerr << "]" << ((idx == 0 || idx == 1) ? "," : "") << endl;
	}
	else if constexpr (is_pair<T>::value) {
		cerr << "{ first: ";
		print_debug(value.first);
		cerr << "second: ";
		print_debug(value.second);
		cerr << "} ";
	}
	else if constexpr (is_map<T>::value) {
		cerr << "{ ";
		for (auto itr = value.begin(); itr != value.end(); ++itr) {
			if (itr != value.begin()) cerr << ", ";
			print_debug(itr->first);
			cerr << ": ";
			print_debug(itr->second);
		}
		cerr << "} ";
	}
	else if constexpr (is_set<T>::value) {
		cerr << "{ ";
		for (auto itr = value.begin(); itr != value.end(); ++itr) {
			if (itr != value.begin()) cerr << ", ";
			print_debug(*itr);
		}
		cerr << "} ";
	}
	else {
		cerr << value << " ";
	}
}

template <typename T, size_t N>
int preflight_debug(const T(&arr)[N]) {
	int ret = 0;
	ret = preflight_debug(arr[0]) + 1;
	return ret;
}
template <typename T, size_t N>
void print_debug(const T(&arr)[N], vector<int>hist = vector<int>(), int idx = -1, int indent = 0) {
	int dept = preflight_debug(arr);
	if (idx == 0)  cerr << endl;
	cerr << string(indent, ' ');
	if (dept > 1 && ~idx) {
		cerr << "(";
		for (int i = 0;i < hist.size();i++) cerr << hist[i] << (i == hist.size() - 1 ? ")" : ", ");
	}
	cerr << "[ ";
	for (size_t i = 0; i < N; ++i) {
		hist.push_back(i);
		print_debug(arr[i], hist, (i == 0 ? 0 : (i == N - 1 ? 2 : 1)), indent + 2);
		hist.pop_back();
	}
	if (dept > 1) cerr << string(indent, ' ');
	cerr << "]" << ((idx == 0 || idx == 1) ? "," : "") << endl;
}


template <typename T>
void print_debug(Segtree<T>& value, vector<int> hist, int idx, int indent) {
	vector<T> elements;
	for (int i = 0; i < debug_segtree_access<T>::size(value); ++i) elements.push_back(value.query(i, i + 1));
	print_debug(elements, hist, idx, indent);
}

template <typename... Args>
void debug(Args&&... args) {
	((print_debug(args), cerr << ' '), ...);
	cerr << endl;
}
