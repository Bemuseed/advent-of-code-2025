#include <cstdint>
#include <fstream>

using namespace std;

struct file_lines
{
    string* Lines;
    int Size;
};

file_lines
GetLines(ifstream &Stream)
{
    string Line;
    uint64_t NumLines = 0;
    while(getline(Stream, Line))
    {
        NumLines++;
    }
    Stream.clear(ios::eofbit);
    Stream.seekg(0, ios::beg);

    string* Lines = new string[NumLines];
    for(int i=0; i<NumLines; i++)
    {
        getline(Stream, Line);
        Lines[i] = Line;
    }

    file_lines FileLines;
    FileLines.Lines = Lines;
    FileLines.Size = NumLines;
    return FileLines;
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
