#include <deque>
#include <format>
#include <iostream>
#include <string>
#include <unordered_set>
#include <vector>

using namespace std;

int main() {
  string tok;
  vector<string> buttons;
  while (cin >> tok) {
    // cerr << tok.substr(1, tok.size() - 2) << "\n";
    buttons.push_back(tok.substr(1, tok.size() - 2));
  }
  unordered_set<long> seen = {0};
  deque<long> q = {0};
  for (int d = 0; d < 3; d++) {
    int sz = q.size();
    for (int i = 0; i < sz; i++) {
      long x = q.front();
      q.pop_front();
      for (int j = 0; j < buttons.size(); j++) {
        long y = x;
        if (buttons[j].size() == 1) {
          int a = buttons[j][0] - '0';
          y = 10 * y + a;
        } else if (buttons[j][0] == '*') {
          int a = buttons[j][1] - '0';
          y *= a;
        } else if (buttons[j][0] == '/') {
          int a = buttons[j][1] - '0';
          y /= a;
        } else if (buttons[j] == "oct") {
          string sx = format("{:o}", x);
          y = stol(sx); 
        } else if (buttons[j] == "bksp") {
          string sx = to_string(x);
          if (sx.size() >= 2) {
            y = stol(sx.substr(0, sx.size() - 1));
          } else {
            y = 0;
          }
        } else {
          int a = buttons[j][0];
          int b = buttons[j][3];
          string sx = to_string(x);
          for (int k = 0; k < sx.size(); k++) {
            if (sx[k] == a) sx[k] = b;
          }
          y = stol(sx);
        }
        if (!seen.contains(y)) {
          q.push_back(y);
          seen.insert(y);
        }
      }
    }
  }

  long ans = 0;
  for (auto it = seen.begin(); it != seen.end(); it++) {
    ans += *it;
  }
  cout << ans << "\n";
}
