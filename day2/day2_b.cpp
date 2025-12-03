#include <iostream>
#include <cstdint>
#include <fstream>
#include <string>
#include <sstream>

using namespace std;

bool
ValidID(string id)
{
    string sub;
    int subsize;
    bool equal;
    for(int i=2; i<=id.length(); i++)
    {
        if(id.length() % i == 0)
        {
            equal = true;
            subsize = id.length() / i;
            sub = id.substr(0, subsize);
            for(int j=1; j<i; j++)
            {
                if(sub != id.substr(subsize*j, subsize))
                {
                    equal = false;
                    break;
                }
            }
            if(equal)
            {
                cout << id << ", ";
                return false;
            }
        }
    }
    return true;
}

int
main()
{
    uint64_t InvalidCount = 0;
    ifstream stream;
    stream.open("puzzleinput.txt");

    uint64_t num1, num2;
    char dash, comma;

    string snum;
    while(true)
    {
        if(!(stream >> num1 >> dash >> num2)) { break; }
        stream  >> comma;

        cout << num1 << "-" << num2 << " -> ";
        for(uint64_t num=num1; num<=num2; num++)
        {
            snum = to_string(num);
            if(!ValidID(snum)) InvalidCount += num;
        }
        cout << endl << endl;
    }

    cout << InvalidCount << endl;
}
