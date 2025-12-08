#include <fstream>
#include <iostream>
#include "../utils/calebs_utils.cpp"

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
main()
{
    ifstream Stream("puzzleinput.txt");
    vector<string> FileLines = GetLines(Stream);
    vector<vector<uint64_t>> BeamMap(FileLines.size(), vector<uint64_t>(FileLines[0].size(), 0));
    

    for(int i=0; i<FileLines[0].size(); i++)
    {
        if(FileLines[0][i] == 'S')
        {
            BeamMap[0][i] = 1;
        }
        else
        {
            BeamMap[0][i] = 0;
        }
    }

    for(int j=1; j<FileLines.size(); j++)
    {
        for(int k=0; k<FileLines[j].size(); k++)
        {
            if(FileLines[j][k] == '.')
            {
                BeamMap[j][k] += BeamMap[j-1][k];
            }
            else if (FileLines[j][k] == '^')
            {
                BeamMap[j][k-1] += BeamMap[j-1][k];
                BeamMap[j][k+1] += BeamMap[j-1][k];
            }
        }
    }

    for(int i=0; i<FileLines.size(); i++)
    {
        for(int j=0; j<FileLines[0].size(); j++)
        {
            if(BeamMap[i][j] != 0)
            {
                cout << BeamMap[i][j];
            }
            else
            {
                cout << FileLines[i][j];
            }
        }
        cout << endl;
    }

    uint64_t TimeLines = 0;
    for(int i=0; i<BeamMap.back().size(); i++)
    {
        if(BeamMap.back()[i])
        {
            TimeLines += BeamMap.back()[i];
        }
    }
                

    cout << endl << "TimeLines = " << TimeLines << endl;

    return 0;
}
