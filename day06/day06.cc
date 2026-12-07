#include <deque>
#include <iostream>
#include <string>
#include <unordered_map>
#include <vector>

using namespace std;

int main() {
  unordered_map<int, vector<int>> adj;

  string s;
  while (cin >> s) {
    int i = 0;
    while (s[i] != '-') i++;
    int u = stoi(s.substr(0, i));
    i++;
    int j = i;
    while (i < s.size()) {
      if (s[i] == ',') {
        int v = stoi(s.substr(j, i));
        adj[u].push_back(v);
        adj[v].push_back(u);
        j = i + 1;
      }
      i++;
    }
    int v = stoi(s.substr(j));
    adj[u].push_back(v);
    adj[v].push_back(u);
  }

  vector<int> corners;
  for (const auto& e : adj) {
    if (e.second.size() == 2) {
      corners.push_back(e.first);
      // cerr << e.first << "\n";
    }
  }

  unordered_map<int, vector<int>> dists;
  for (auto c : corners) {
    unordered_map<int, int> dist = {{c, 0}};
    deque<int> q = {c};
    int d = 0;
    while (!q.empty()) {
      int sz = q.size();
      for (int i = 0; i < sz; i++) {
        int u = q.front();
        q.pop_front();
        for (int v : adj[u]) {
          auto it = dist.find(v);
          if (it != dist.end()) continue;
          dist[v] = d + 1;
          q.push_back(v);
        }
      }
      d += 1;
    }
    for (const auto &e : dist) {
      dists[e.first].push_back(e.second);
    }
  }

  for (const auto &e : dists) {
    bool middle = true;
    for (int d : e.second) {
      if (d != e.second[0]) {
        middle = false;
        break;
      }
    }
    if (middle) cout << e.first << "\n";
  }
}
