#include <iostream>
#include <string>
#include <vector>

using namespace std;

#define d 256
#define NO_OF_CHARS 256

void searchRabinKarp(const string& pat, const string& txt) {
    int m = pat.length();
    int n = txt.length();
    int q = 101; 
    int p = 0; 
    int t = 0; 
    int h = 1;

    for (int i = 0; i < m - 1; i++) {
        h = (h * d) % q;
    }

    for (int i = 0; i < m; i++) {
        p = (d * p + pat[i]) % q;
        t = (d * t + txt[i]) % q;
    }

    for (int i = 0; i <= n - m; i++) {
        if (p == t) {
            int j;
            for (j = 0; j < m; j++) {
                if (txt[i + j] != pat[j]) {
                    break;
                }
            }
            if (j == m) {
                cout << "Pattern found at index " << i << " (Rabin-Karp)\n";
            }
        }

        if (i < n - m) {
            t = (d * (t - txt[i] * h) + txt[i + m]) % q;
            if (t < 0) {
                t = (t + q);
            }
        }
    }
}

int getNextState(const string& pat, int m, int state, int x) {
    if (state < m && x == pat[state]) {
        return state + 1;
    }

    for (int ns = state; ns > 0; ns--) {
        if (pat[ns - 1] == x) {
            int i;
            for (i = 0; i < ns - 1; i++) {
                if (pat[i] != pat[state - ns + 1 + i]) {
                    break;
                }
            }
            if (i == ns - 1) {
                return ns;
            }
        }
    }
    return 0;
}

void computeTF(const string& pat, int m, vector<vector<int>>& TF) {
    for (int state = 0; state <= m; ++state) {
        for (int x = 0; x < NO_OF_CHARS; ++x) {
            TF[state][x] = getNextState(pat, m, state, x);
        }
    }
}

void searchFiniteAutomata(const string& pat, const string& txt) {
    int m = pat.length();
    int n = txt.length();

    vector<vector<int>> TF(m + 1, vector<int>(NO_OF_CHARS));
    computeTF(pat, m, TF);

    int state = 0;
    for (int i = 0; i < n; i++) {
        state = TF[state][txt[i]];
        if (state == m) {
            cout << "Pattern found at index " << i - m + 1 << " (Finite Automata)\n";
        }
    }
}

int main() {
    string txt, pat;

    cout << "Enter the text (TXT): ";
    getline(cin, txt);

    cout << "Enter the pattern (PAT): ";
    getline(cin, pat);

    if (pat.length() > txt.length() || pat.empty()) {
        cout << "Invalid input. Pattern length must be less than or equal to text length, and not empty.\n";
        return 1;
    }

    cout << "\n--- Rabin-Karp Algorithm Results ---\n";
    searchRabinKarp(pat, txt);

    cout << "\n--- Finite Automata Algorithm Results ---\n";
    searchFiniteAutomata(pat, txt);

    return 0;
}