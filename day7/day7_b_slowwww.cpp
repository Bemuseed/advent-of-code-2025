#include <fstream>
#include <iostream>
#include "../utils/calebs_utils.cpp"

static vector<string> FileLines;
static vector<vector<int>> ValMap;
bool
IsNum(char c)
{
    if('0' <= c  && c <= '9')
    {
        return true;
    }
    return false;
}

int
TraverseSubtree(int i, int j)
{
    uint64_t Timelines = 1;

    int x = i;
    int y = j;
    while(++x < FileLines.size())
    {
        if(FileLines[x][y] == '^')
        {
            Timelines = TraverseSubtree(x, y-1) + TraverseSubtree(x, y+1);
            break;
        }
        else if(FileLines[x][y] == 'X')
        {

            Timelines = ValMap[x][y];
            break;
        }
    }
    ValMap[i][j] = Timelines;
    FileLines[i][j] = 'X';
    return Timelines;
}

int
main()
{
    ifstream Stream("puzzleinput.txt");
    FileLines = GetLines(Stream);
    ValMap = vector<vector<int>>(FileLines.size(), vector<int>(FileLines[0].size(), 0));
    
    uint64_t Timelines = 0;
    for(int i=0; i<FileLines[0].size(); i++)
    {
        if(FileLines[0][i] == 'S')
        {
            Timelines = TraverseSubtree(0, i);
        }
    }

    cout << Timelines << endl;
    
    return 0;
}
