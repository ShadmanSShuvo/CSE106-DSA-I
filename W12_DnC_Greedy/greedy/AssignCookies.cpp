#include <bits/stdc++.h>
//#include<vector>
//using namespace std;
int func(vector<int> greed, vector<int> s){
	int n = greed.size();
	int m = s.size();
	int l = 0, r = 0;
	
	std::sort(greed.begin(), greed.end());
	std::sort(s.begin(), s.end());
	while(l<m && r<m){
		if (greed[l]<=s[r])
		{
			r++;
		}
		 
		l++;
	} 

	return r;
}

int main(int argc, char const *argv[])
{
	std::vector<int> greed = {1,4,2,3,2,1};
	std::vector<int> s = {2,4,1,3,2,1,2};
	cout << func(greed,s);

	return 0;
}