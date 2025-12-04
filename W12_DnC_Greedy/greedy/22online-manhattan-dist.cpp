#include <stdc++.h>
typedef struct {
    int x;
    int y;
} Point;

typedef struct {
    Point a;
    Point b;
    int d;
} dist;

int main(int argc, char const *argv[])
{
    int n;
    cin >> n;
    Point points[n];
    for (int i = 0; i < n; i++) {
        cin >> points[i].x >> points[i].y;
    }

    dist dists[n*(n-1)/2];
    int cnt=0;
    for(int i=0; i<n-2; i++){
        for(int j=i+1; j<n-1; j++){
            dists[cnt].a = points[i];
            dists[cnt].b = points[j];
            dists[cnt].d =
                abs(points[i].x - points[j].x) + abs(points[i].y - points[j].y);
        }
    }

    return 0;
}

/*
pair<int, int> *points;
    points = new pair<int,int>[n];
    for (int i = 0; i < n; i++)
    {
        cin >> points[i].first >> points[i].second ;
    }

    pair<pair<int,int>, int> dist;
*/