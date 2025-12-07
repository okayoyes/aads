#include <iostream>
#include <vector>
#include <string>
using namespace std;

vector<int> buildLPS(const string &pat) {
    int m = pat.size();
    vector<int> lps(m, 0);
    int len = 0;
    int i = 1;
    while (i < m) {
        if (pat[i] == pat[len]) {
            len++;
            lps[i] = len;
            i++;
        } else {
            if (len != 0) {
                len = lps[len - 1];
            } else {
                lps[i] = 0;
                i++;
            }
        }
    }
    return lps;
}

void KMPSearch(const string &text, const string &pat) {
    int n = text.size();
    int m = pat.size();
    vector<int> lps = buildLPS(pat);

    int i = 0, j = 0;
    bool found = false;
    while (i < n) {
        if (text[i] == pat[j]) {
            i++; j++;
        }
        if (j == m) {
            cout << "Pattern found at index " << i - j << "\n";
            found = true;
            j = lps[j - 1];
        } else if (i < n && text[i] != pat[j]) {
            if (j != 0) j = lps[j - 1];
            else i++;
        }
    }
    if (!found) cout << "Pattern not found\n";
}

int main() {
    string text, pat;
    cout << "Enter text: ";
    getline(cin, text);
    if (text.empty()) getline(cin, text); // handle leftover newline
    cout << "Enter pattern: ";
    getline(cin, pat);

    KMPSearch(text, pat);
    return 0;
}
