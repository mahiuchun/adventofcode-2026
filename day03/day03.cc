#include <algorithm>
#include <iostream>
#include <string>
#include <vector>

using namespace std;

int main() {
  int M = 0, N;
  string s;
  vector<string> m;
  while (cin >> s) {
    m.push_back(s);
    M += 1;
    N = s.size();
  }

  int ans = 0;
  for (int a = 1; a <= min(M, N); a++) {
    for (int i = 0; i < M - a; i++) {
      for (int j = 0; j < N - a; j++) {
        if (m[i][j] == '#' && m[i+a][j] == '#' && m[i][j+a] == '#' && m[i+a][j+a] == '#') ans++;
      }
    } 
  }

  cout << ans << "\n";
}
