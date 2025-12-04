#include <bits/stdc++.h>
bool func(vector<int> bills) {
  int five = 0, ten = 0, twenty = 0;
  int i = 0;
  while (i < bills.size()) {
    if (bills[i] == 5) {
      five++;
    }
    if (bills[i] == 10) {
      ten++;
      if (five == 0)
        return false;
      five--;
    }
    if (bills[i] == 20) {
      twenty++;
      if (five == 0)
        return false;
      if (five < 3 && ten == 0)
        return false;
      if (five >= 1 && ten >= 1) {
        five--;
        ten--;
      } else if (ten == 0 && five >= 3) {
        five -= 3;
      }
    }
    // cout << five << ten << twenty << endl;
    i++;
  }

  return true;
}
int main(int argc, char const *argv[]) {
  vector<int> bills = {5, 5, 20, 5, 10, 20, 10, 5, 20};
  cout << func(bills) << '\n';
  return 0;
}
