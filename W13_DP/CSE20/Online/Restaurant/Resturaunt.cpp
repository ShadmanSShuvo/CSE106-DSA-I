#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;

struct Restaurant { int distance, profit; };

class RestaurantLocations {
    vector<Restaurant> restaurant;
    vector<int> dp;
    int k,n;

    public:
    RestaurantLocations(const vector<Restaurant> &restaurant, int k){
        this->restaurant = restaurant; 
        this->k = k; 
        n = restaurant.size();
    }

    static bool compare(Restaurant r1, Restaurant r2){
        return r1.distance < r2.distance;
    }

    int max_expected_profit(vector<int>& locations) {
        dp.resize(n + 1, 0);
        sort(restaurant.begin(), restaurant.end(), compare);
        for (int i = 1; i <= n; i++) {
            dp[i] = restaurant[i-1].profit;
            for (int j = 1; j < i; j++) {
                if (restaurant[i-1].distance - restaurant[j-1].distance >= k) {
                    dp[i] = max(dp[i], dp[j] + restaurant[i-1].profit);
                }
            }
        }
        int max_profit = dp[n];
        int i = n;
        while (i > 0) {
            if (dp[i] == max_profit) {
                locations.push_back(i);
                max_profit -= restaurant[i-1].profit;
            }
            i--;
        }
        reverse(locations.begin(), locations.end());
        return dp[n];
    }


};

int main() {
    vector<Restaurant> restaurant;
    restaurant.push_back({1, 1});
    restaurant.push_back({2, 3});
    restaurant.push_back({4, 6});
    restaurant.push_back({6, 5});
    restaurant.push_back({9, 1});

    RestaurantLocations rl(restaurant, 3);
    vector<int> locations;
    int max_profit = rl.max_expected_profit(locations);

    cout << "Locations: ";
    for (int loc : locations) cout << loc << " ";
    cout << endl;
    cout << "Total Profit: " << max_profit << endl;

    return 0;
}