#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

string LongestCommonSubsequence(string p, string q)
{
	int m = p.size();
	int n = q.size();
	vector<vector<int>> LCS(m + 1, vector<int>(n + 1, 0));

	for (int i = 1; i <= p.size(); i++)
	{
		for (int j = 1; j <= q.size(); j++)
		{
			if (p[i - 1] == q[j - 1])
			{
				LCS[i][j] = 1 + LCS[i - 1][j - 1];
			}
			else
			{
				LCS[i][j] = max(LCS[i][j - 1], LCS[i - 1][j]);
			}
		}
	}

	string ans = "";
	while (m > 0 && n > 0)
	{
		if (p[m - 1] == q[n - 1])
		{
			ans += p[m - 1];
			m--;
			n--;
		}
		else if (LCS[m - 1][n] > LCS[m][n - 1])
		{
			m--;
		}
		else
		{
			n--;
		}
	}

	reverse(ans.begin(), ans.end());
	return ans;
}

int main()
{
	string p;
	string q;
	cout << "Enter a string : ";
	cin >> p;
	cout << "Enter second string : ";
	cin >> q;

	string ans = LongestCommonSubsequence(p, q);
	cout << "\n\nLongest Common Subsequence is : " << ans << endl;
	cout << "Length is : " << ans.size() << endl
		 << endl;
}