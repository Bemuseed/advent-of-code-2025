#include <iostream>
#include <fstream>
#include "../utils/calebs_utils.cpp"

vector<string>
GetSpaceSeparated(string input)
{
    vector<string> output;

    bool in_spaces = true;
    int word_start = 0;
    int word_len = 1;
    for(int i=0; i<input.size(); i++)
    {
        if(!in_spaces)
        {
            if(input[i] == ' ')
            {
                in_spaces = true;
                output.push_back(input.substr(word_start, word_len));
                word_len = 1;
            }
            else
            {
                word_len++;
            }
        }
        else
        {
            if(input[i] != ' ')
            {
                in_spaces = false;
                word_start = i;
            }
        }
    }
    if(!in_spaces)
    {
        output.push_back(input.substr(word_start, word_len));
    }
    return output;
}

string
VecStrToStr(vector<string> vec)
{
    if(vec.size() == 0)
    {
        return "[]";
    }
    string outp = "['" + vec[0] + "'";
    for(int i=1; i<vec.size(); i++)
    {
        outp += ", '" + vec[i] + "'";
    }
    return outp + "]";
    
}

int main()
{
    ifstream Stream;
    Stream.open("puzzleinput.txt");
    vector<string> FileLines = GetLines(Stream);
    vector<vector<string>> AllUnits;

    for(int i=0; i<FileLines.size(); i++)
    {
        AllUnits.push_back(GetSpaceSeparated(FileLines[i]));
        cout << VecStrToStr(AllUnits.back()) << endl;
    }

    uint64_t TotalSum = 0;
    uint64_t LineVal = 0;
    char op;
    // We're assuming equal column length here
    for(int j=0; j<AllUnits[0].size(); j++)
    {
        LineVal = stoi(AllUnits[0][j]);
        op = AllUnits.back()[j][0];
        for(int i=1; i<AllUnits.size() - 1; i++)
        {
            if(op == '+')
            {
                LineVal += stoi(AllUnits[i][j]);
            }
            else if(op == '*')
            {
                LineVal *= stoi(AllUnits[i][j]);
            }
        }
        cout << "Column " << j << " val is " << LineVal << endl;
        TotalSum += LineVal;
    }
    cout << "Total sum: " << TotalSum << endl;
}
