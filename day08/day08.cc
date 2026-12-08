#include <iostream>
#include <string>

using namespace std;

int main() {
  string tok, pass;
  cin >> tok;  // "Seed:"
  cin >> pass;
  cin >> tok;  // "Password"
  cin >> tok;  // "start:"
  int start;
  cin >> start;
  cin >> tok;  // "Password"
  cin >> tok;  // "length:"
  int len;
  cin >> len;

  int N = 1;
  int i = 0;
  while (pass.size() < start + len - 1) {
    for (int j = i + N - 1; j >= i; j--) pass.push_back(pass[j]);
    i += 1;
    N += 1;
  }

  cout << pass.substr(start - 1, len) << "\n";
}
