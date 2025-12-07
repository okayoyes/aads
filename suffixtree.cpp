#include <iostream>
#include <map>
#include <vector>
#include <string>
using namespace std;

struct Node {
    map<char, Node*> next;
    vector<int> indices;   // starting positions of suffixes that go through this node
};

class SuffixTrie {
public:
    Node *root;
    SuffixTrie() {
        root = new Node();
    }

    void insertSuffix(const string &s, int start) {
        Node *curr = root;
        for (int i = start; i < (int)s.size(); ++i) {
            char c = s[i];
            if (!curr->next[c]) curr->next[c] = new Node();
            curr = curr->next[c];
            curr->indices.push_back(start);
        }
    }

    void build(const string &s) {
        for (int i = 0; i < (int)s.size(); ++i) {
            insertSuffix(s, i);
        }
    }

    // search for pattern occurrences using the trie
    vector<int> search(const string &pat) {
        Node *curr = root;
        for (char c : pat) {
            if (!curr->next[c]) return {};
            curr = curr->next[c];
        }
        return curr->indices;
    }
};

int main() {
    string text;
    cout << "Enter text: ";
    getline(cin, text);
    if (text.empty()) getline(cin, text);

    SuffixTrie trie;
    trie.build(text);
    cout << "Suffix trie built.\n";

    string pat;
    cout << "Enter pattern to search: ";
    getline(cin, pat);

    vector<int> occ = trie.search(pat);
    if (occ.empty()) {
        cout << "Pattern not found\n";
    } else {
        cout << "Pattern found at indices: ";
        for (int x : occ) cout << x << " ";
        cout << "\n";
    }
    return 0;
}
