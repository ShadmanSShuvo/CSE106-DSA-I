#include <bits/stdc++.h>
using namespace std;

struct Point {
    double x, y;
};

bool compareX(Point a, Point b) { return a.x < b.x; }

bool compareY(Point a, Point b) { return a.y < b.y; }

double dist(Point a, Point b) {
    return hypot(a.x - b.x, a.y - b.y); // Euclidean
}

double bruteForce(Point P[], int n) {
    double minDist = DBL_MAX;
    for (int i = 0; i < n; ++i)
        for (int j = i + 1; j < n; ++j)
            minDist = min(minDist, dist(P[i], P[j]));
    return minDist;
}

double stripClosest(vector<Point> &strip, double d) {
    double minDist = d;
    sort(strip.begin(), strip.end(), compareY);

    for (int i = 0; i < strip.size(); ++i)
        for (int j = i + 1;
             j < strip.size() && (strip[j].y - strip[i].y) < minDist; ++j)
            minDist = min(minDist, dist(strip[i], strip[j]));

    return minDist;
}

double closestUtil(Point Px[], Point Py[], int n) {
    if (n <= 3)
        return bruteForce(Px, n);

    int mid = n / 2;
    Point midPoint = Px[mid];

    Point Pyl[mid + 1], Pyr[n - mid - 1];
    int li = 0, ri = 0;
    for (int i = 0; i < n; ++i) {
        if (Py[i].x <= midPoint.x)
            Pyl[li++] = Py[i];
        else
            Pyr[ri++] = Py[i];
    }

    double dl = closestUtil(Px, Pyl, mid);
    double dr = closestUtil(Px + mid, Pyr, n - mid);
    double d = min(dl, dr);

    vector<Point> strip;
    for (int i = 0; i < n; ++i)
        if (abs(Py[i].x - midPoint.x) < d)
            strip.push_back(Py[i]);

    return min(d, stripClosest(strip, d));
}

double closestPair(Point P[], int n) {
    Point Px[n], Py[n];
    for (int i = 0; i < n; ++i)
        Px[i] = Py[i] = P[i];

    sort(Px, Px + n, compareX);
    sort(Py, Py + n, compareY);

    return closestUtil(Px, Py, n);
}

// Driver
int main() {
    Point P[] = {{2, 3}, {12, 30}, {40, 50}, {5, 1}, {12, 10}, {3, 4}};
    int n = sizeof(P) / sizeof(P[0]);
    cout << "Closest distance = " << closestPair(P, n) << endl;
    return 0;
}
