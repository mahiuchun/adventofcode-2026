#include <iostream>
#include <string>

using namespace std;

int tbl[128];
int counts[6];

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

  for (int i = 0; i < s.size(); i++) {
    counts[tbl[s[i]]] += 1;
  }

  int j = 0;
  for (int i = 0; i < s.size(); i++) {
    int best = 6;
    while (counts[(j + best) % 6] == 0) {
      best -= 1;
    }
    counts[(j + best) % 6]--;
    j += best;
    j %= 6;
    ans += best;
  }

  cout << ans << "\n";
}
