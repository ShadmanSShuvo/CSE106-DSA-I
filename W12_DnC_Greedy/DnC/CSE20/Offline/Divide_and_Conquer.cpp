#include <iostream>
#include <vector>
#include <utility>
using namespace std;

class InvertedPairs {
private:
    int size;
    vector<int> arr;
    vector<pair<int, int>> pairs;

public:
    InvertedPairs(int n) { size = n; } //constructor

    ~InvertedPairs(){ //destructor
            arr.clear();
            pairs.clear();
        }

    int countInvertedPairs(int l, int r) {
        if (l == r) return 0;

        int mid = (l + r) / 2;
        int count = countInvertedPairs(l, mid) + countInvertedPairs(mid + 1, r);

        int i = l;
        int j = mid + 1;
        vector<int> temp;

        while (i <= mid && j <= r) {
            if (arr[i] <= arr[j]) {
                temp.push_back(arr[i]);
                i++;
            } else {
                temp.push_back(arr[j]);                
                count += mid - i + 1;
                for (int k = i; k <= mid; k++) {
                    pairs.push_back(make_pair(arr[k], arr[j]));
                }
                j++;
            }
        }

        while (i <= mid) {
            temp.push_back(arr[i]);
            i++;
        }

        while (j <= r) {
            temp.push_back(arr[j]);
            j++;
        }

        for (int i = l, j = 0; i <= r; i++, j++) {
            arr[i] = temp[j];
        }

        return count;
    }

    void input(int x) {
        arr.push_back(x);
    }

    void print() {
        int count = countInvertedPairs(0, arr.size() - 1);
        cout << count << endl;
        cout << "The inverted pairs are ";
        for (int i = 0; i < count; i++) {
            cout << "(" << pairs[i].first << "," << pairs[i].second << ")";
            if (i != count - 1) cout << ", ";
        }
        cout << endl;
    }
};