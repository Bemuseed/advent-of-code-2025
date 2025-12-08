#include <iostream>
#include <fstream>
#include <string>
#include <sstream>
#include "../utils/calebs_utils.cpp"

using namespace std;

struct range
{
    int64_t Start;
    int64_t End;
};

int64_t
max(int64_t x, int64_t y)
{
    if(x > y)
    {
        return x;
    }
    else
    {
        return y;
    }
}

int
Partition(vector<range> *Range, int Lo, int Hi)
{
    range pivot = Range->at(Lo);
    int i = Lo - 1;
    int j = Hi + 1;

    while(true)
    {
        do { i++; }
        while(Range->at(i).Start < pivot.Start);

        do { j--; }
        while(Range->at(j).Start > pivot.Start);

        if(i >= j) { return j; }

        range temp = Range->at(i);
        Range->at(i) = Range->at(j);
        Range->at(j) = temp;
    }
}

void
RangeQuicksort(vector<range> *Range, int Lo, int Hi)
{
    if(Lo >= 0 && Hi >= 0 && Lo < Hi)
    {
        int p = Partition(Range, Lo, Hi);

        RangeQuicksort(Range, Lo, p);
        RangeQuicksort(Range, p + 1, Hi);
    }
    return;
}

void
RangeQuicksort(vector<range> *Range)
{
    RangeQuicksort(Range, 0, Range->size()-1);
}

int
main()
{
    ifstream Stream;
    Stream.open("puzzleinput.txt");
    vector<string> FileLines = GetLines(Stream);

    int RangesEnd = 0;
    for(int i=0; i<FileLines.size(); i++)
    {
        if(FileLines[i] == "")
        {
            RangesEnd = i;
        }
    }

    int64_t L, H;
    char Buff;
    vector<range> Ranges;
    for(int i=0; i<RangesEnd; i++)
    {
        istringstream SStream(FileLines[i]);
        SStream >> L >> Buff >> H;
        Ranges.push_back({L, H});
    }

    for(int i=0; i<Ranges.size(); i++)
    {
        cout << Ranges[i].Start << "-" << Ranges[i].End << endl;
    }
    RangeQuicksort(&Ranges);
    for(int i=0; i<Ranges.size(); i++)
    {
        cout << Ranges[i].Start << "-" << Ranges[i].End << endl;
    }
        

    for(int i=0; i<Ranges.size()-1; i++)
    {
        if(Ranges[i].End >= Ranges[i+1].Start)
        {
            Ranges[i+1].Start = Ranges[i].Start;
            if(Ranges[i].End > Ranges[i+1].End)
            {
                Ranges[i+1].End = Ranges[i].End;
            }
            Ranges.erase(Ranges.begin()+i);
            i--;
        }
    }

    cout << "We went from " << RangesEnd << " ranges to " << Ranges.size() << "." << endl;

    cout << endl;
    uint64_t FreshCount = 0;
    for(int i=0; i<Ranges.size(); i++)
    {
        cout << Ranges[i].Start << "-" << Ranges[i].End << endl;
        FreshCount += (Ranges[i].End - Ranges[i].Start) + 1;
    }
    cout << "Fresh food count: " << FreshCount << endl;

    return 0;
}
