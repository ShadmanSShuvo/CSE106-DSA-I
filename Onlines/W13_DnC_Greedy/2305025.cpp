#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

int monotonicTriplet(vector<int> &a, int l, int r)
{

    if (l == r)
        return -1;

    int m = (l + r) / 2;
    int flag = (m < (a.size() - 2) && ((a[m] > a[m + 1] && a[m + 1] > a[m + 2]) || (a[m] < a[m + 1] && a[m + 1] < a[m + 2]))) ? 1 : 0;
    int left=monotonicTriplet(a, l, m);
    if (left != -1)
            return left;
    else if (flag)
        return m;
    else
        return monotonicTriplet(a, m+1, r);
    
}
int main()
{
    vector<int> a;
    int n;
    cin >> n;
    for (int i = 0; i < n; i++)
    {
        int t;
        cin >> t;
        a.push_back(t);
    }

    cout << monotonicTriplet(a, 0, n - 1);

    return 0;
}
