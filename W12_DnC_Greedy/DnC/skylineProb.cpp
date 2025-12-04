#include <bits/stdc++.h>
using namespace std;

struct Building {
    int left, right, height;
};

struct Point {
    int x, height;
};

vector<Point> mergeSkylines(vector<Point> &left, vector<Point> &right) {
    vector<Point> merged;
    int h1 = 0, h2 = 0, i = 0, j = 0;

    while (i < left.size() && j < right.size()) {
        int x;
        if (left[i].x < right[j].x) {
            x = left[i].x;
            h1 = left[i++].height;
        } else if (right[j].x < left[i].x) {
            x = right[j].x;
            h2 = right[j++].height;
        } else {
            x = left[i].x;
            h1 = left[i++].height;
            h2 = right[j++].height;
        }

        int maxHeight = max(h1, h2);
        if (merged.empty() || merged.back().height != maxHeight)
            merged.push_back({x, maxHeight});
    }

    while (i < left.size())
        merged.push_back(left[i++]);
    while (j < right.size())
        merged.push_back(right[j++]);

    return merged;
}

vector<Point> skyline(vector<Building> &buildings, int l, int r) {
    if (l > r)
        return {};
    if (l == r) {
        return {{buildings[l].left, buildings[l].height},
                {buildings[l].right, 0}};
    }

    int mid = (l + r) / 2;
    auto leftSky = skyline(buildings, l, mid);
    auto rightSky = skyline(buildings, mid + 1, r);
    return mergeSkylines(leftSky, rightSky);
}

// Driver
int main() {
    vector<Building> buildings = {
        {2, 9, 10}, {3, 7, 15}, {5, 12, 12}, {15, 20, 10}, {19, 24, 8}};

    auto result = skyline(buildings, 0, buildings.size() - 1);
    cout << "Skyline (x, height):\n";
    for (auto [x, h] : result)
        cout << "(" << x << ", " << h << ")\n";

    return 0;
}
