#include <fstream>
#include <iostream>
#include "../utils/calebs_utils.cpp"

using namespace std;

static file_lines FileLines;

char
GetCharSafe(int i, int j)
{
    if(-1 < i && i < FileLines.Size
       && -1 < j && j < FileLines.Lines[0].size())
    {
        return FileLines.Lines[i][j];
    }
    return 0;
}

int main()
{
    ifstream Stream;
    Stream.open("puzzleinput.txt");

    int AccessibleRolls = 0;
    FileLines = GetLines(Stream);

    int Neighbours;
    int Removed = 1;
    while(Removed != 0)
    {
        Removed = 0;
        for(int i=0; i<FileLines.Size; i++)
        {
            for(int j=0; j<FileLines.Lines[i].size(); j++)
            {
                if(FileLines.Lines[i][j] == '@')
                {
                    Neighbours = 0;
                    if(GetCharSafe(i-1, j-1) == '@')
                    {
                        Neighbours++;
                    }
                    if(GetCharSafe(i-1, j) == '@')
                    {
                        Neighbours++;
                    }
                    if(GetCharSafe(i-1, j+1) == '@')

                    {
                        Neighbours++;
                    }
                    if(GetCharSafe(i, j-1) == '@')
                    {
                        Neighbours++;
                    }
                    if(GetCharSafe(i, j+1) == '@')
                    {
                        Neighbours++;
                    }
                    if(GetCharSafe(i+1, j-1) == '@')
                    {
                        Neighbours++;
                    }
                    if(GetCharSafe(i+1, j) == '@')
                    {
                        Neighbours++;
                    }
                    if(GetCharSafe(i+1, j+1) == '@')
                    {
                        Neighbours++;
                    }

                    cout << Neighbours;

                    if(Neighbours < 4)
                    {
                        FileLines.Lines[i][j] = 'x'; // REMOVE
                        Removed++;
                        AccessibleRolls++;
                    }
                }
                else
                {
                    cout << '.';
                }
            }
            cout << endl;
        }
        cout << endl << "Removed: " << Removed << endl;
    }
    
    cout << endl << AccessibleRolls << endl;
}
