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
  for (int a = 1; a <= min(M, N) - 1; a++) {
    for (int b = 0; b <= min(M, N) - 1; b++) {
      for (int i = 0; i < M; i++) {
        for (int j = 0; j < N; j++) {
          int i1 = i, j1 = j;
          int i2 = i1 + a, j2 = j1 + b;
          if (i2 >= M || j2 >= N) continue; 
          int i3 = i2 - b, j3 = j2 + a;
          if (i3 < 0 || j3 >= N) continue;
          int i4 = i3 - a, j4 = j3 - b;
          if (i4 < 0 || j4 >= N) continue;
          if (m[i1][j1]=='#' && m[i2][j2]=='#' && m[i3][j3]=='#' && m[i4][j4]=='#') ans += 1;
        }
      }
    } 
  }

  cout << ans << "\n";
}
