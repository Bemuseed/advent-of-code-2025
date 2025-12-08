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

vector<string>
GetColumns(ifstream &Stream)
{
    vector<string> Lines = GetLines(Stream);
    vector<string> Columns;

    string col;
    for(int j=0; j<Lines[0].size(); j++)
    {
        col = "";
        for(int i=0; i<Lines.size(); i++)
        {
            col += Lines[i][j];
        }
        Columns.push_back(col);
    }
    return Columns;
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

bool
IsEmpty(string str)
{
    for(int i=0; i<str.size(); i++)
    {
        if(str[i] != ' ')
        {
            return false;
        }
    }
    return true;
}

int main()
{
    ifstream Stream;
    Stream.open("puzzleinput.txt");
    vector<string> FileColumns = GetColumns(Stream);

    cout << VecStrToStr(FileColumns) << endl;

    uint64_t TotalSum = 0;
    vector<int> Set;
    for(int i=FileColumns.size()-1; i >= 0; i--)
    {
        if(FileColumns[i].back() == '*')
        {
            Set.push_back(stoi(FileColumns[i].substr(0, FileColumns[i].size()-1)));
            cout << VecIntToStr(Set) << " -> ";
            uint64_t Sum = 1;
            for(int j=0; j < Set.size(); j++)
            {
                Sum *= Set[j];
            }
            TotalSum += Sum;
            Set.clear();
            cout << Sum << endl;
        }
        else if(FileColumns[i].back() == '+')
        {
            Set.push_back(stoi(FileColumns[i].substr(0, FileColumns[i].size()-1)));
            cout << VecIntToStr(Set) << " -> ";
            uint64_t Sum = 0;
            for(int j=0; j < Set.size(); j++)
            {
                Sum += Set[j];
            }
            TotalSum += Sum;
            Set.clear();
            cout << Sum << endl;
        }
        else if(!IsEmpty(FileColumns[i]))
        {
            Set.push_back(stoi(FileColumns[i]));
        }
    }

    cout << TotalSum << endl;
        
    return(0);
}
