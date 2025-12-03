#include <iostream>
#include <cstdint>
#include <fstream>
#include <string>
#include <sstream>

using namespace std;

bool
ValidID(string id)
{
    if(id.length() % 2 != 0)
    {
        return true;
    }
    if(id.substr(0, id.length()/2) == id.substr(id.length()/2))
    {
        cout << id << ", ";
        return false;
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
        cout << endl;
    }

    cout << InvalidCount << endl;
}
