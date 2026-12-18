#include <iostream>
#include <fstream>
#include <map>

using namespace std;

//23:00

void countFreq(ifstream& F, map<unsigned char, int>& m)
{
    char c;
    while (F.get(c)) m[(unsigned char)c]++;
}

int main()
{
    ifstream F("test1.txt", ios::binary);
    map<unsigned char, int> m;

    cout << "starting count\n";

    countFreq(F, m);
    F.close();

    cout << "count ended\n";

    map<unsigned char, int>::iterator ptrM;
    for (ptrM = m.begin(); ptrM != m.end(); ptrM++)
    {
        cout << ptrM->first << " : " << ptrM->second;
        cout << '\n';
    }

    return 0;
}