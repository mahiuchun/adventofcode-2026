// To compile:
// $ c++ -std=c++20 part2.cc
#include <iostream>
#include <string>
#include <unordered_map>
#include <unordered_set>

using namespace std;

int main() {
  string s, line;
  long ans = 0;
  while (cin >> line) {
    s += line;
  }
  do {
    int lo = 0;
    for (int mid = 1; mid <= s.size(); mid++) {
      bool valid = true;
      unordered_map<int, int> idx;
      for (int i = 0; i < s.size(); i++) {
        if (s[i] == '?') continue;
        if (!idx.contains(i % mid)) {
          idx[i % mid] = s[i];
        } else if (idx[i % mid] != s[i]) {
          valid = false;
          break;
        }
      }
      if (valid) {
        lo = mid;
        break;
      }
    }
    if (lo == 0) {
      cerr << "something is wrong for " << s << "\n";
    }
    ans += lo;
  } while (0);
  cout << ans << "\n";
}
