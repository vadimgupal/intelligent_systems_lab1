#include <iostream>
#include <vector>
#include <queue>
#include <chrono>

using namespace std;
using namespace std::chrono;

vector<int> number1(int a, int b) {
	queue<int> q;
	vector<int> result(b+1,-1);
	vector<bool> visited(b+1);
	q.push(a);
	visited[a] = true;
	while (!q.empty()) {
		int current = q.front();
		q.pop();
		if (current == b) break;
		if (current + 3 <= b && !visited[current + 3]) {
			visited[current + 3] = true;
			q.push(current + 3);
			result[current + 3] = current;
		}
		if (current * 2 <= b && !visited[current * 2]) {
			visited[current * 2] = true;
			q.push(current * 2);
			result[current * 2] = current;
		}
	}
	return result;
}

void print(int a, int b, vector<int> (*func)(int,int)) {
	auto start = steady_clock::now();
	vector<int> vec = func(a, b);
	auto end = steady_clock::now();
	int count = 0;
	int cur = b;
	if (vec[b] != -1) {
		while (cur != a) {
			cur = vec[cur];
			if (cur == -1) {
				count = 0;
				break;
			}
			count++;
		}
	}
	auto ms = duration_cast<microseconds>(end - start).count();
	cout << "count operation=" << count << endl;
	cout << "execution time=" << ms << endl;
}

vector<int> number2(int a, int b) {
	int l = 0;
	int r = max(a, b) * 2 + 16;
	int n = r - l + 1;
	auto inside = [&](int x) { return x >= l && x <= r; };
	
	if (!inside(a) || !inside(b)) return {};
	
	vector<int> result(n, -1);
	vector<bool> visited(n, false);
	queue<int> q;
	
	q.push(a);
	visited[a] = true;

	while (!q.empty()) {
		int current = q.front();
		q.pop();
		int command1 = current + 3;
		int command2 = current * 2;
		int command3 = current - 2;
		if (current == b) break;
		if (inside(command1) && !visited[command1]) {
			visited[command1] = true;
			q.push(command1);
			result[command1] = current;
		}
		if (inside(command2) && !visited[command2]) {
			visited[command2] = true;
			q.push(command2);
			result[command2] = current;
		}
		if (inside(command3) && !visited[command3]) {
			visited[command3] = true;
			q.push(command3);
			result[command3] = current;
		}
	}
	return result;
}

vector<int> number3(int a, int b) {
	queue<int> q;
	q.push(b);
	vector<int>result(b + 1,-1);
	vector<bool>visited(b + 1);
	visited[b] = true;
	while (!q.empty()) {
		int current = q.front();
		q.pop();
		if (current - 3 >= 0 && !visited[current - 3]) {
			q.push(current - 3);
			visited[current - 3] = true;
			result[current - 3] = current;
		}
		if (current % 2 == 0 && current / 2 >= 0 && !visited[current / 2]) {
			q.push(current / 2);
			visited[current / 2] = true;
			result[current / 2] = current;
		}
		if (current == a) break;
	}
	vector<int> norm(b + 1, -1);
	if (a <= b && result[a] != -1) {
		for (int cur = a; cur != b; cur = result[cur]) {
			int par = result[cur];
			if (par == -1) break;
			norm[par] = cur; // у узла par “предок вниз” — это cur
		}
	}

	return norm;
}

vector<int> number4(int a, int b) {
	queue<int> q1;
	q1.push(a);
	vector<int>result1(b + 1, -1);
	vector<bool>visited1(b + 1);
	visited1[a] = true;

	queue<int> q2;
	q2.push(b);
	vector<int>result2(b + 1, -1);
	vector<bool>visited2(b + 1);
	visited2[b] = true;

	int middle = -1;
	
	while (!q1.empty() && !q2.empty() && middle == -1) {
		// разворачиваем один уровень из q1
		int qs = q1.size();
		while (qs-- && middle == -1) {
			int cur1 = q1.front(); q1.pop();
			for (int nx : {cur1 + 3, cur1 * 2}) {
				if (nx <= b && !visited1[nx]) {
					visited1[nx] = true;
					result1[nx] = cur1;
					q1.push(nx);
					if (visited2[nx]) { middle = nx; break; }
				}
			}
		}

		// разворачиваем один уровень из q2
		qs = q2.size();
		while (qs-- && middle == -1) {
			int cur2 = q2.front(); q2.pop();
			for (int nx : {cur2 - 3, (cur2 % 2 == 0 ? cur2 / 2 : -1)}) {
				if (nx >= 0 && !visited2[nx]) {
					visited2[nx] = true;
					result2[nx] = cur2;
					q2.push(nx);
					if (visited1[nx]) { middle = nx; break; }
				}
			}
		}
	}

	if (middle == -1) return vector<int>(b + 1, -1);

	vector<int>left;
	for (int cur = middle; cur != -1; cur = result1[cur]) left.push_back(cur);
	reverse(left.begin(), left.end());

	if (left.empty() || left.front() != a) return vector<int>(b + 1, -1);

	vector<int>right;
	for (int cur = result2[middle]; cur != -1; cur = result2[cur]) right.push_back(cur);
	
	vector<int> full = left;
	full.insert(full.end(), right.begin(), right.end());

	vector<int> parentDown(b + 1, -1);
	for (int i = 1; i < full.size(); i++) {
		int prev = full[i - 1];
		int cur = full[i];
		parentDown[cur] = prev;
	}
	return parentDown;
}

int main()
{
	vector<pair<int, int>> input = { {1,100},{2,55},{2,100},{1,97},{2,1000},{3,1001},{3,3001},{2,10000001} };
	for (pair<int, int> x : input) {
		int a = x.first;
		int b = x.second;
		cout << "---------------number1--------------------" << endl;
		cout << "a=" << a << " b=" << b << endl;
		print(a, b, number1);
		cout << "---------------number2--------------------" << endl;
		cout << "a=" << a << " b=" << b << endl;
		print(a, b, number2);
		cout << "---------------number3--------------------" << endl;
		cout << "a=" << a << " b=" << b << endl;
		print(a, b, number3);
		cout << "---------------number4--------------------" << endl;
		cout << "a=" << a << " b=" << b << endl;
		print(a, b, number4);
	}
	
}