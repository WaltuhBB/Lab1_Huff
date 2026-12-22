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
        nnode->symb = 0;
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
    char file_name[] = "test3.txt"; //comp.bin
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
            ofstream ouF ("comp.bin", ios::binary);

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
        ifstream inF(file_name, ios::binary);
        ofstream ouF("decomp.txt", ios::binary);

        char char_in = 0;

        int Fsize = 0;
        int unique;

        cout << "Reading header...\n";
        
        inF.get(char_in);
        Fsize |= (unsigned char)char_in << 24;
        inF.get(char_in);
        Fsize |= (unsigned char)char_in << 16;
        inF.get(char_in);
        Fsize |= (unsigned char)char_in << 8;
        inF.get(char_in);
        Fsize |= (unsigned char)char_in;
        
        inF.get(char_in);
        unique = (unsigned char)char_in + 1;

        if (Fsize > 0 && ((unique >= 1) && (unique <= 256)))
        {
            int SizeCheck = 0;
            
            map<unsigned char, int> freq_map;
            for (int i = 0; i < unique; i++)
            {
                char c;
                int freq;

                inF.get(c);
                freq_map[(unsigned char)c] = 0;
                
                inF.get(char_in);
                freq_map[(unsigned char)c] |= (unsigned char)char_in << 24;
                inF.get(char_in);
                freq_map[(unsigned char)c] |= (unsigned char)char_in << 16;
                inF.get(char_in);
                freq_map[(unsigned char)c] |= (unsigned char)char_in << 8;
                inF.get(char_in);
                freq_map[(unsigned char)c] |= (unsigned char)char_in;

                SizeCheck += freq_map[(unsigned char)c];
            }

            if (Fsize == SizeCheck)
            {
                cout << "Building binary tree...\n";

                NODE* root = buildTree(freq_map);

                cout << "Decoding...\n";

                if (root->left == nullptr && root->right == nullptr)
                {
                    for (int i = 0; i < Fsize; i++) ouF.put(root->symb);
                }
                else
                {
                    NODE* current = root;
                    int decoded_count = 0;
                    unsigned char buff = 0;
                    int bit_count = 8;
                    
                    while (decoded_count < Fsize)
                    {
                        if (bit_count == 8)
                        {
                            if (!inF.get(char_in)) break;
                            buff = (unsigned char)char_in;
                            bit_count = 0;
                        }

                        int bit = (buff >> (7 - bit_count)) & 1;
                        bit_count++;

                        if (bit == 0) current = current->left;
                        else current = current->right;

                        if (current->left == nullptr && current->right == nullptr)
                        {
                            ouF.put((char)current->symb);
                            decoded_count++;
                            current = root;
                        }
                    }
                }

                cout << "Deleting tree...\n";

                deleteTree(root);
            }
            else cout << "Incorrect header\n";
        }
        else cout << "Incorrect header\n";

        inF.close();
        ouF.close();
    }
    
    return 0;
}