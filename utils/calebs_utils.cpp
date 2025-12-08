#include <cstdint>
#include <fstream>
#include <vector>

using namespace std;

struct string_arr
{
    string* Strings;
    int Size;
};

vector<string>
GetLines(ifstream &Stream)
{
    vector<string> output;
    string Line;
    while(getline(Stream, Line))
    {
        output.push_back(Line);
    }
    return output;
}

void
ZeroIntArray(int* Array, int Size)
{
    for(int i=0; i<Size; i++)
    {
        Array[i] = 0;
    }
}

uint64_t
Pow(uint64_t Mantissa, uint64_t Exponent)
{
    uint64_t Result = 1;
    for(int i=0; i<Exponent; i++)
    {
        Result *= Mantissa;
    }
    return Result;
}

string
ArrayToString(const int* Array, int Size)
{
    if(Size == 0)
    {
        return "[]";
    }

    string outp = "[" + to_string(Array[0]);
    for(int i=1; i<Size; i++)
    {
        outp += ", " + to_string(Array[i]);
    }
    outp += "]";
    return outp;
}

string
VecIntToStr(vector<int> vec)
{
    if(vec.size() == 0)
    {
        return "[]";
    }
    string outp = "[" + to_string(vec[0]);
    for(int i=1; i<vec.size(); i++)
    {
        outp += ", " + to_string(vec[i]) + "";
    }
    return outp + "]";
    
}
