#include <bits/stdc++.h>


bool func(std::vector<int> &v){
	int maxIdx = 0;
	for (int i = 0; i < v.size(); ++i)
	{
		if(i>maxIdx) return false;
		if((i+v[i]) < maxIdx) continue; // If current index + jump length is less than maxIdx, we can skip this index
		maxIdx = std::max(maxIdx , v[i] + i); // Update maxIdx to the farthest reachable index
		
	}
	return true;
}
int main(int argc, char const *argv[])
{
	std::vector<int> v={2,1,2,4,1,1,0,2,5,2};
	cout << func(v) << endl;
	return 0;
}