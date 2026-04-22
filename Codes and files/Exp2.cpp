#include <iostream>
#include <vector>

using namespace std;

void merge(vector<int> &arr, int left, int mid, int right)
{
 	vector<int> temp(right - left + 1);
	int i = left, j = mid + 1, k = 0;
	while (i <= mid && j <= right)
	{
		if (arr[i] <= arr[j])
		{
			temp[k++] = arr[i++];
		}
		else
		{
			temp[k++] = arr[j++];
		}
	}
	while (i <= mid)
		temp[k++] = arr[i++];
	while (j <= right)
		temp[k++] = arr[j++];
	for (int i = left, k = 0; i <= right; i++, k++)
	{
		arr[i] = temp[k];
	}
}

void mergeSort(vector<int> &arr, int left, int right)
{
	if (left >= right)
	{
		return;
	}
	int mid = left + (right - left) / 2;
	mergeSort(arr, left, mid);
	mergeSort(arr, mid + 1, right);
	merge(arr, left, mid, right);
}

void countingSort(vector<int> &arr)
{
	int n = arr.size();
	int maxVal = 0;
	for (int i = 0; i < n; i++)
		maxVal = max(maxVal, arr[i]);

	vector<int> cntArr(maxVal + 1, 0);
	for (int i = 0; i < n; i++)
		cntArr[arr[i]]++;
	for (int i = 1; i <= maxVal; i++)
		cntArr[i] += cntArr[i - 1];

	vector<int> ans(n);
	for (int i = n - 1; i >= 0; i--)
	{
		ans[cntArr[arr[i]] - 1] = arr[i];
		cntArr[arr[i]]--;
	}
 	for (int i = 0; i < n; i++)
		arr[i] = ans[i];
}

int main()
{
	vector<int> arr1;
	vector<int> arr2;
	cout << "Enter number of elements: ";
	int n;
	cin >> n;

	cout << "Enter elements: ";
	for (int i = 0; i < n; i++)
	{
		int element;
		cin >> element;
		arr1.push_back(element);
		arr2.push_back(element);
	}

	cout << endl << "Original array: ";
	for (int i = 0; i < n; i++)
		cout << arr1[i] << " ";
	cout << endl;

	mergeSort(arr1, 0, n - 1);
	cout << endl << "Sorted array using Merge Sort: ";
	for (int i = 0; i < n; i++)
		cout << arr1[i] << " ";
	cout << endl;

	cout << endl
		 << endl
		 << "Original array: ";
	for (int i = 0; i < n; i++)
		cout << arr2[i] << " ";
	cout << endl;

	countingSort(arr2);
	cout << endl << "Sorted array using Counting Sort: ";
	for (int i = 0; i < n; i++)
		cout << arr2[i] << " ";
	cout << endl;

	return 0;
}
