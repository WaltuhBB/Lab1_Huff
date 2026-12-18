#include <iostream>
#include <fstream>
#include <map>
#include <queue>
#include <vector>

using namespace std;

struct NODE
{
    int freq;
    unsigned char symb;
    
    NODE* left;
    NODE* right;
};

struct compareNODE
{
    bool operator () (NODE* a, NODE* b) const
    {
        return a->freq > b->freq;
    }
};

void countFreq(ifstream& F, map<unsigned char, int>& m)
{
    char c;
    while (F.get(c)) m[(unsigned char)c]++;
}

NODE* buildTree(map<unsigned char, int>& m)
{
    priority_queue<NODE*, vector<NODE*>, compareNODE> pq;
    
    //creating a queue
    map<unsigned char, int>::iterator ptrM;
    for (ptrM = m.begin(); ptrM != m.end(); ptrM++)
    {
        NODE* nnode = new NODE;
        
        nnode->symb = ptrM->first;
        nnode->freq = ptrM->second;
        nnode->left = nullptr;
        nnode->right = nullptr;

        pq.push(nnode);
    }

    //creating a tree
    while (pq.size() != 1)
    {
        NODE* nnode = new NODE;
        
        NODE* tmp1 = pq.top();
        pq.pop();
        NODE* tmp2 = pq.top();
        pq.pop();

        nnode->freq = tmp1->freq + tmp2->freq;
        nnode->left = tmp1;
        nnode->right = tmp2;

        pq.push(nnode);
    }

    NODE* root = pq.top();
    pq.pop();

    return root;
}

void printTree(NODE* root)
{
    if (root != nullptr)
    {
        printTree(root->left);
        printTree(root->right);

        cout << root->symb << " : " << root->freq << '\n';
    }
}

int main()
{
    char file_name[] = "test1.txt";
    
    map<unsigned char, int> freq_map;
    {
        ifstream F (file_name, ios::binary);
        countFreq(F, freq_map);
        F.close();
    }

    NODE* root = buildTree(freq_map);

    cout << '\n';
    printTree(root);

    return 0;
}