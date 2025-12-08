#include <fstream>
#include <iostream>
#include "../utils/calebs_utils.cpp"

int
main()
{
    ifstream Stream("puzzleinput.txt");
    vector<string> FileLines = GetLines(Stream);

    for(int i=0; i<FileLines[0].size(); i++)
    {
        cout << FileLines[0][i];
        if(FileLines[0][i] == 'S')
        {
            FileLines[0][i] = '|';
            cout << FileLines[0][i];
        }
    }

    int BeamSplits = 0;
    for(int j=1; j<FileLines.size(); j++)
    {
        for(int k=0; k<FileLines[j].size(); k++)
        {
            if(FileLines[j-1][k] == '|')
            {
                if(FileLines[j][k] == '.')
                {
                    FileLines[j][k] = '|';
                }
                else if (FileLines[j][k] == '^')
                {
                    BeamSplits++;
                    FileLines[j][k-1] = '|';
                    FileLines[j][k+1] = '|';
                }
            }
        }
    }

    for(int i=0; i<FileLines.size(); i++)
    {
        cout << FileLines[i] << endl;
    }

    cout << endl << "Splits = " << BeamSplits << endl;

    return 0;
}
