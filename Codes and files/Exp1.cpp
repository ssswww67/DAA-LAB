#include <iostream>
#include <vector>
#include <algorithm>
#include <ctime>

using namespace std;

vector<int> bruteForceUnion(vector<int> setA, vector<int> setB) {
	int i;
	int j;
	for (i = 0; i < setA.size(); i++) {
		for (j = 0; j < setB.size(); j++) {
			if (setA[i] == setB[j]) {
				break;
			}
		}
		if (j >= setB.size()) {
			setB.push_back(setA[i]);
		}
	}
	return setB;
}

vector<int> bruteForceIntersection(vector<int> setA, vector<int> setB) {
	vector<int> res;
	for (auto a : setA) {
		for (auto b : setB) {
			if (a == b) {
				res.push_back(a);
				break;
			}
		}
	}
	return res;
}

vector<int> unionSet(vector<int>& setA, vector<int>& setB) {
	vector<int> res;
	sort(setA.begin(), setA.end());
	sort(setB.begin(), setB.end());
	int i = 0, j = 0;
	int sizeA = setA.size();
	int sizeB = setB.size();

	while (i < sizeA && j < sizeB) {
		if (setA[i] < setB[j]) {
			res.push_back(setA[i++]);
		} else if (setA[i] > setB[j]) {
			res.push_back(setB[j++]);
		} else {
			res.push_back(setA[i++]);
			j++;
		}
	}

	if (sizeA > sizeB) {
		for (; i < sizeA; i++) {
			res.push_back(setA[i]);
		}
	} else {
		for (; j < sizeB; j++) {
			res.push_back(setB[j]);
		}
	}

	return res;
}

vector<int> intersectionSet(vector<int>& setA, vector<int>& setB) {
	vector<int> res;
	sort(setA.begin(), setA.end());
	sort(setB.begin(), setB.end());
	int i = 0, j = 0;
	int sizeA = setA.size();
	int sizeB = setB.size();

	while (i < sizeA && j < sizeB) {
		if (setA[i] < setB[j]) {
			i++;
		} else if (setA[i] > setB[j]) {
			j++;
		} else {
			res.push_back(setA[i]);
			i++;
			j++;
		}
	}

	return res;
}

int main() {
	clock_t start1 = clock();
	double duration;
	vector<int> setA = {1, 45, 10, 9, 89, 26, 43};
	vector<int> setB = {1, 24, 30, 12, 7, 99, 89, 63};

	vector<int> resUnionBruteForce = bruteForceUnion(setA, setB);
	cout << "Brute Force Union: " << endl;
	for (auto elem : resUnionBruteForce) {
		cout << elem << " ";
	}
	clock_t end1 = clock();
	duration = ((double)(end1 - start1) / CLOCKS_PER_SEC);
	cout << endl << "Time Taken : " << duration << endl;
	cout << endl;

	clock_t start2 = clock();
	vector<int> resUnion = unionSet(setA, setB);
	cout << "Optimal Approach Union: " << endl;
	for (auto elem : resUnion) {
		cout << elem << " ";
	}
	cout << endl;
	clock_t end2 = clock();
	duration = ((double)(end2 - start2) / CLOCKS_PER_SEC);
	cout << "Time Taken : " << duration << endl;
	cout << endl;

	clock_t start3 = clock();
	vector<int> resInterBrute = bruteForceIntersection(setA, setB);
	cout << "Brute Force Intersection : " << endl;
	for (auto elem : resInterBrute) {
		cout << elem << " ";
	}
	clock_t end3 = clock();
	duration = ((double)(end3 - start3) / CLOCKS_PER_SEC);
	cout << endl << "Time Taken : " << duration << endl;
	cout << endl;

	clock_t start4 = clock();
	vector<int> resInter = intersectionSet(setA, setB);
	cout << "Optimal Approach Intersection : " << endl;
	for (auto elem : resInter) {
		cout << elem << " ";
	}
	cout << endl;
	clock_t end4 = clock();
	duration = ((double)(end4 - start4) / CLOCKS_PER_SEC);
	cout << "Time Taken : " << duration << endl;
}
