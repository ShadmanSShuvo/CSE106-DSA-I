#include <algorithm>
#include <string>
#include <vector>
using namespace std;
bool isValidSubstring(const std::string &s, int start, int end) {
    std::vector<int> lower(26, 0), upper(26, 0);
    for (int i = start; i <= end; ++i) {
        if (islower(s[i]))
            lower[s[i] - 'a']++;
        else
            upper[s[i] - 'A']++;
    }
    for (int i = 0; i < 26; ++i) {
        if (lower[i] > 0 && upper[i] == 0)
            return false;
        if (upper[i] > 0 && lower[i] == 0)
            return false;
    }
    return true;
}

std::string findLongestValidSubstring(const std::string &s, int start, int end) {
    if (start > end)
        return "";

    // Check if the entire substring is valid
    if (isValidSubstring(s, start, end)) {
        return s.substr(start, end - start + 1);
    }

    // Divide into two halves
    int mid = start + (end - start) / 2;

    // Recursively check left and right halves
    std::string left = findLongestValidSubstring(s, start, mid);
    std::string right = findLongestValidSubstring(s, mid + 1, end);

    // Check substrings crossing the middle
    std::string cross = "";
    int maxLen = 0;
    for (int i = start; i <= mid; ++i) {
        for (int j = mid + 1; j <= end; ++j) {
            if (j - i + 1 > maxLen && isValidSubstring(s, i, j)) {
                maxLen = j - i + 1;
                cross = s.substr(i, maxLen);
            }
        }
    }

    // Return the longest valid substring
    int leftLen = left.length();
    int rightLen = right.length();
    int crossLen = cross.length();

    if (crossLen >= leftLen && crossLen >= rightLen)
        return cross;
    if (leftLen >= rightLen && leftLen >= crossLen)
        return left;
    return right;
}

std::string longestValidSubstring(const std::string &s) {
    if (s.empty())
        return "";
    return findLongestValidSubstring(s, 0, s.length() - 1);
}



std::string longestValidSubstring(const std::string &s);

int main() {
    std::string input = "xyYAAYaxy,XZa";
    std::string result = longestValidSubstring(input);
    std::cout << result << std::endl; // Outputs: yYAAYa
    return 0;
}