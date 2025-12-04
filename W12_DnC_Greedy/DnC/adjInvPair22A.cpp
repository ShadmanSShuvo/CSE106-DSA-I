#include <bits/stdc++.h>

using namespace std;

int cAIP(string s) {
    if (s.length() <= 1) // Base case: string length 0 or 1
        return 0;
    int m = s.length() / 2;
    string a = s.substr(0, m);
    string b = s.substr(m);
    // Only compare s[m] and s[m + 1] if m + 1 is within bounds
    int cost = (m + 1 < s.length() && s[m] > s[m + 1]) ? 1 : 0;
    return cAIP(a) + cAIP(b) + cost;
}

int main(int argc, char const *argv[]) {
    string s = "dcbabgdhdgshh";
    cout << cAIP(s) << endl;
    return 0;
}

// #include <bits/stdc++.h>

// using namespace std;

// int cAIP(string s) {
    
// 	if(s.length()<=1)
// 		return 0;
//     int m = s.length() / 2;
//     string a = s.substr(0, m);
//     string b = s.substr(m);
//     return cAIP(a) + cAIP(b) + (s[m-1] > s[m] ? 1 : 0);
// }
// int main(int argc, char const *argv[]) {
//     string s = "abcdedcd";
//     cout << cAIP(s) << endl;
//     return 0;
// }