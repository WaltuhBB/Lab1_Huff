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
    if (m.empty()) return nullptr;
    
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

void genCodeMap
(
    NODE* root,
    vector<bool>& code, 
    map<unsigned char, vector<bool> >& m
)
{       
    if (root != nullptr)
    {
        if (root->left)
        {
            code.push_back(0);
            genCodeMap(root->left, code, m);
            code.pop_back();
        }

        if (root->right)
        {
            code.push_back(1);
            genCodeMap(root->right, code, m);
            code.pop_back();
        }

        if (!root->left && !root->right)
        {
            if (code.size() == 0) code.push_back(0);
            m[root->symb] = code;
        }
    }
}

// void printTree(NODE* root)
// {
//     if (root != nullptr)
//     {
//         printTree(root->left);
//         printTree(root->right);

//         cout << root->symb << " : " << root->freq << '\n';
//     }
// }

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
    map<unsigned char, vector<bool> > code_map;
    vector<bool> code;

    genCodeMap(root, code, code_map);

    map<unsigned char, vector<bool> >::iterator ptrM;
    for (ptrM = code_map.begin(); ptrM != code_map.end(); ptrM++)
    {
        cout << ptrM->first << " : ";
        for (int i = 0; i < (ptrM->second).size(); i++)
        {
            cout << (ptrM->second)[i] << ' ';
        }
        cout << '\n';
    }

    return 0;
}