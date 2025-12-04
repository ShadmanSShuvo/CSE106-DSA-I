#include <bits/stdc++.h>
using namespace std;

struct Node {
    char ch;
    int freq;
    Node *left;
    Node *right;
};

struct comp {
    bool operator()(Node *l, Node *r) { return l->freq > r->freq; }
};

void printCodes(Node *root, string str) {
    if (!root)
        return;
    if (root->ch != '#')
        cout << root->ch << ": " << str << "\n";
    printCodes(root->left, str + "0");
    printCodes(root->right, str + "1");
}

void huffman(vector<pair<char, int>> data) {
    priority_queue<Node *, vector<Node *>, comp> pq;

    for (auto [ch, freq] : data) {
        pq.push(new Node{ch, freq, nullptr, nullptr});
    }

    while (pq.size() > 1) {
        Node *left = pq.top();
        pq.pop();
        Node *right = pq.top();
        pq.pop();

        Node *merged = new Node{'#', left->freq + right->freq, left, right};
        pq.push(merged);
    }

    printCodes(pq.top(), "");
}

int main() {
    vector<pair<char, int>> data = {{'a', 5},  {'b', 9},  {'c', 12},
                                    {'d', 13}, {'e', 16}, {'f', 45}};
    huffman(data);
}
