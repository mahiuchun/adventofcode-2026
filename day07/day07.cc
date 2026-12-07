#include <iostream>
#include <sstream>
#include <string>
#include <unordered_map>
#include <utility>

using namespace std;

pair<int, int> parse(const string &s) {
  int i;
  for (i = 0; i < s.size(); i++) {
    if (s[i] == ',') break;
  }
  pair<int, int> res;
  res.first = stoi(s.substr(0, i));
  res.second = stoi(s.substr(i + 1));
  return res;
}

pair<int, int> resolve(const string &key, unordered_map<string, string>& f) {
  string line = f.at(key);
  stringstream ss(line);
  string tok;
  ss >> tok;  // key
  ss >> tok;  // "is"
  ss >> tok;
  if (tok == "at") {
    ss >> tok;
    return parse(tok);
  } else if (tok == "between") {
    ss >> tok;
    auto p1 = resolve(tok, f);
    ss >> tok;  // "and"
    ss >> tok; 
    auto p2 = resolve(tok, f);
    pair<int, int> res;
    res.first = (p1.first + p2.first) / 2;
    res.second = (p1.second + p2.second) / 2;
    return res;
  } else {
    auto delta = parse(tok);
    ss >> tok;  // "from"
    ss >> tok;
    auto from = resolve(tok, f);
    from.first += delta.first;
    from.second += delta.second;
    return from;
  }
}

int main() {
  string line;
  unordered_map<string, string> f;
  while (getline(cin, line)) {
    stringstream ss(line);
    string key;
    ss >> key;
    f[key] = line;
  }

  auto ans = resolve("SHOVEL", f);
  cout << ans.first << "," << ans.second << "\n";
}
