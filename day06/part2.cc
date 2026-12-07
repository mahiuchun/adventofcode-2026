#include <algorithm>
#include <cstdlib>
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

  vector<int> corners = {1, 2, 3};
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

  int bl = -1, br = -1, tl = -1;
  for (int i = 3; i < 7; i++) {
    int d1 = dists[corners[i]][0];
    int d2 = dists[corners[i]][1];
    int d3 = dists[corners[i]][2];
    if (d2 - d1 == 11 && d3 - d1 == 14) bl = i;
    if (d2 - d1 == 47 && d2 - d3 == 51) br = i;
    if (d1 - d2 == 47 && d3 - d2 == 51) tl = i;
  }
  // cerr << "bl=" << bl << ", br=" << br << ", tl=" << tl << "\n";

  int left_len = dists[corners[bl]][tl];
  int bot_len = dists[corners[bl]][br];
  int dx = 987654321, dy = 987654321;
  for (const auto &e : adj) {
    if (e.second.size() >= 4) continue;
    auto comps = dists[e.first];
    if (comps[bl] + comps[br] == bot_len) dy = min(dy, comps[0]);
    if (comps[bl] + comps[tl] == left_len) dx = min(dx, comps[1]);
  }

  int ox = 29 - dx;
  int oy = 30 - dy;
  int orig = -1;
  for (int i = 3; i < 7; i++) {
    auto comps = dists[corners[i]];
    int d1 = abs(ox - 47) + abs(oy - 30);
    int d2 = abs(ox - 29) + abs(oy - 59);
    int d3 = abs(ox - 56) + abs(oy - 35);

    if (d1 == comps[0] && d2 == comps[1] && d3 == comps[2]) {
      orig = i;
      // cerr << "orig=" << orig << "\n";
    }
  }
  
  auto comps = dists[2026];
  for (int x = -100; x <= 100; x++) {
    for (int y = -100; y <= 100; y++) {
      int d1 = abs(x - 47) + abs(y - 30);
      int d2 = abs(x - 29) + abs(y - 59);
      int d3 = abs(x - 56) + abs(y - 35);
      int dd = abs(x - ox) + abs(y - oy);
      if (d1 == comps[0] && d2 == comps[1] && d3 == comps[2] && dd == comps[orig]) {
        cout << x << "," << y << "\n";
      }
    }
  }
}
