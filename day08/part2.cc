#include <algorithm>
#include <climits>
#include <iostream>
#include <string>
#include <vector>

using namespace std;

string solve(long i, long j, const string &seed, const vector<long> &src, const vector<long> &dst) {
  if (i == j) return "";
  string ans;
  if (i < seed.size()) {
    if (j <= seed.size()) {
       ans = seed.substr(i, j - i);
    } else {
      ans = seed.substr(i, seed.size() - i);
      ans += solve(seed.size(), j, seed, src, dst);
    }
  } else {
    int k = 0;
    while (dst[k + 1] <= i) k += 1; 
    long right = min(dst[k + 1], j);
    ans = solve(src[k] + dst[k + 1] - right, src[k] + k + 1 + dst[k] - i, seed, src, dst);
    reverse(ans.begin(), ans.end());
    if (right < j) ans += solve(right, j, seed, src, dst);
  }
  return ans;
}

int main() {
  string tok, pass;
  cin >> tok;  // "Seed:"
  cin >> pass;
  cin >> tok;  // "Password"
  cin >> tok;  // "start:"
  long start;
  cin >> start;
  cin >> tok;  // "Password"
  cin >> tok;  // "length:"
  long len;
  cin >> len;
  start += 100000000000000L;

  long N = 1;
  vector<long> src = {0};
  vector<long> dst = {long(pass.size())};
  
  while (dst.back() < start + len - 1) {
    src.push_back(N);
    dst.push_back(dst.back() + N);
    N += 1;
  }
  src.push_back(N);
  dst.push_back(LONG_MAX);

  cout << solve(start - 1, start + len - 1, pass, src, dst) << "\n";
}
