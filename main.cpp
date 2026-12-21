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

int countFreq(ifstream& F, map<unsigned char, int>& m)
{
    char c;
    int Fsize = 0;

    while (F.get(c))
    {
        m[(unsigned char)c]++;
        Fsize++;
    }

    return Fsize;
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

void deleteTree(NODE* root)
{
    if (root != nullptr)
    {
        deleteTree(root->left);
        deleteTree(root->right);

        delete root;
    }
}

int main()
{
    char file_name[] = "test3.txt";
    int mode = 1;

    if (mode == 1)
    {
        int Fsize = 0;
        map<unsigned char, int> freq_map;

        {
            cout << "Counting frequencies...\n";
            
            ifstream F (file_name, ios::binary);
            Fsize = countFreq(F, freq_map);
            F.close();
        }

        cout << "Building binary tree...\n";
        
        NODE* root = buildTree(freq_map);
        map<unsigned char, vector<bool> > code_map;
        vector<bool> code;

        cout << "Building code map...\n";

        genCodeMap(root, code, code_map);

        int header_size = 0;
        header_size += sizeof(int) + sizeof(unsigned char); // file_size + unique_bites
        header_size += freq_map.size() * (sizeof(int) + sizeof(unsigned char)); // + freqMap_size

        if (Fsize > header_size)
        {    
            ifstream inF (file_name, ios::binary);
            ofstream ouF ("comp.bin", ios::app | ios::binary);

            // creating header

            ouF.put(Fsize >> 24);
            ouF.put(Fsize >> 16);
            ouF.put(Fsize >> 8);
            ouF.put(Fsize);

            unsigned char unique_count = freq_map.size() - 1;
            ouF.put(unique_count);

            map<unsigned char, int>::iterator ptrM;
            for (ptrM = freq_map.begin(); ptrM != freq_map.end(); ptrM++)
            {
                ouF.put(ptrM->first);

                ouF.put((ptrM->second) >> 24);
                ouF.put((ptrM->second) >> 16);
                ouF.put((ptrM->second) >> 8);
                ouF.put(ptrM->second);
            }

            // encoding
            
            char char_in;
            unsigned char buff = 0;
            int bit_count = 0;

            cout << "Encoding...\n";

            while (inF.get(char_in))
            {
                unsigned char idx = char_in;
                for (int i = 0; i < code_map[idx].size(); i++)
                {
                    buff = buff << 1;
                    if (code_map[idx][i]) buff |= 1;
                    bit_count++;

                    if (bit_count == 8)
                    {
                        ouF.put(buff);
                        buff = 0;
                        bit_count = 0;
                    }
                }
            }

            if (bit_count > 0)
            {
                buff = buff << (8 - bit_count);
                ouF.put(buff);
            }

            cout << "Deleting tree...\n";

            deleteTree(root);

            inF.close();
            ouF.close();

            cout << "Done\n";
        }
        else
        {
            deleteTree(root);
            cout << "Header is bigger than file\n";
        }
    }
    else
    {
        //TODO: Decoding
        cout << "Decoding is not implemented yet\n";
    }
    return 0;
}