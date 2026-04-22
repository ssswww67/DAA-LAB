#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

bool compare(vector<int> a, vector<int> b){
	return a[1] < b[1];
}

int activitySelection(vector<int> start, vector<int> finish){
	vector<vector<int>> arr;
	for (int i = 0; i < start.size(); i++){
		arr.push_back({start[i], finish[i]});
	}

	sort(arr.begin(), arr.end(), compare);
	int count = 1;
	int j = 0;
	for (int i = 1; i < arr.size(); i++){
		if (arr[i][0] > arr[j][1]){
			count++;
			j = i;
		}
	}

	return count;
}

int main(){
	int n;
	cout << "Enter total number of activities : ";
	cin >> n;

	vector<int> start;
	vector<int> finish;
	for (int i = 0; i < n; i++)	{
		int temp;
		cout << "Enter start time of activity " << i + 1 << " : ";
		cin >> temp;
		start.push_back(temp);
		cout << "Enter finish time of activity " << i + 1 << " : ";
		cin >> temp;
		finish.push_back(temp);
	}

	int count = activitySelection(start, finish);
	cout << "\nTotal Activity Selected : " << count << endl;
}
