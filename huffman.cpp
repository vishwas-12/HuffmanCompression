#include <iostream>
#include <queue>
#include <unordered_map>
#include <vector>

using namespace std;

struct Node
{
    char ch;
    int freq;
    Node *left, *right;

    Node(char c, int f) : ch(c), freq(f), left(nullptr), right(nullptr) {}
};

struct Compare
{
    bool operator()(Node *a, Node *b)
    {
        return a->freq > b->freq;
    }
};

void buildHuffmanCodes(Node *root, string code, unordered_map<char, string> &huffmanCodes)
{
    if (!root)
        return;

    if (!root->left && !root->right)
    {
        huffmanCodes[root->ch] = code;
    }

    buildHuffmanCodes(root->left, code + "0", huffmanCodes);
    buildHuffmanCodes(root->right, code + "1", huffmanCodes);
}

string encode(const string &text, unordered_map<char, string> &huffmanCodes)
{
    string encodedString = "";
    for (char ch : text)
    {
        encodedString += huffmanCodes[ch];
    }
    return encodedString;
}

string decode(Node *root, const string &encodedString)
{
    string decodedString = "";
    Node *current = root;

    for (char bit : encodedString)
    {
        if (bit == '0')
        {
            current = current->left;
        }
        else
        {
            current = current->right;
        }

        if (!current->left && !current->right)
        {
            decodedString += current->ch;
            current = root;
        }
    }

    return decodedString;
}

int main()
{
    string text = "huffman encoding";

    unordered_map<char, int> freq;
    for (char ch : text)
    {
        freq[ch]++;
    }

    priority_queue<Node *, vector<Node *>, Compare> pq; // min heap->ele with highest freq are held last

    for (auto pair : freq)
    {
        pq.push(new Node(pair.first, pair.second));
    }

    // huffmann tree build
    while (pq.size() != 1)
    {
        Node *left = pq.top();
        pq.pop();
        Node *right = pq.top();
        pq.pop();

        Node *sum = new Node('\0', left->freq + right->freq);
        sum->left = left;
        sum->right = right;

        pq.push(sum);
    }

    Node *root = pq.top();

    unordered_map<char, string> huffmanCodes;
    buildHuffmanCodes(root, "", huffmanCodes);

    cout << "Huffman Codes:\n";
    for (auto pair : huffmanCodes)
    {
        cout << pair.first << ": " << pair.second << "\n";
    }

    string encodedString = encode(text, huffmanCodes);
    cout << "\nEncoded String:\n"
         << encodedString << "\n";

    string decodedString = decode(root, encodedString);
    cout << "\nDecoded String:\n"
         << decodedString << "\n";

    return 0;
}
