#include <algorithm>
#include <iostream>
#include <vector>
#include <utility>

using namespace std;

int counts[1000];

int main() {
  int x;
  while (cin >> x) {
    counts[x] += 1;
  }
  
  vector<pair<int, int>> vp;
  for (int i = 0; i < 1000; i++) {
    if (counts[i] > 0) {
      vp.push_back(make_pair(-counts[i], i));
    }
  }
  sort(vp.begin(), vp.end());
  
  long ans = 1;
  ans *= vp[0].second;
  ans *= vp[1].second;
  ans *= vp[2].second;

  cout << ans << "\n";
}
