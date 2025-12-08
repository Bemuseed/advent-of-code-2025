#include <iostream>
#include <fstream>
#include <string>
#include <sstream>
#include "../utils/calebs_utils.cpp"

using namespace std;

int
main()
{
    ifstream Stream;
    Stream.open("puzzleinput.txt");
    vector<string> FileLines = GetLines(Stream);

    int MidSplit = 0;
    for(int i=0; i<FileLines.size(); i++)
    {
        if(FileLines[i] == "")
        {
            MidSplit = i;
        }
    }

    int FreshCount = 0;
    uint64_t Range1, Range2;
    char Buff;
    for(int i=MidSplit+1; i<FileLines.size(); i++)
    {
        for(int j=0; j<MidSplit; j++)
        {
            istringstream sstream = istringstream(FileLines[j]);
            sstream >> Range1 >> Buff >> Range2;
            
            if(Range1 <= stoll(FileLines[i])
               && stoll(FileLines[i]) <= Range2)
            {
                FreshCount++;
                break;
            }
        }
    }

    cout << FreshCount << endl;

    return 0;
}
