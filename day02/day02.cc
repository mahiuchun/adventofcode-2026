#include <iostream>
#include <string>

using namespace std;

int tbl[128];

int main() {
  tbl['r'] = 0;
  tbl['o'] = 1;
  tbl['y'] = 2;
  tbl['g'] = 3;
  tbl['b'] = 4;
  tbl['v'] = 5;

  string s;
  cin >> s;
  long ans = 0;

  int j = 0;
  for (int i = 0; i < s.size(); i++) {
    int k = tbl[s[i]];
    int dist = k - j;
    if (dist <= 0) dist += 6;
    // cerr << "roygbv"[j] << " " << dist << "\n";
    ans += dist;
    j += dist;
    j %= 6;
  }

  cout << ans << "\n";
}
