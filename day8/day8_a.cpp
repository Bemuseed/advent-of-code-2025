#include <iostream>
#include <fstream>
#include <sstream>
#include <cmath>
#include "../utils/calebs_utils.cpp"

//Evil global

struct coord
{
    uint64_t X;
    uint64_t Y;
    uint64_t Z;
    int CircuitNo;
};

struct coord_pair
{
    coord* A;
    coord* B;
    double Distance;
};

static vector<coord*> Coords;

int
max(int X, int Y)
{
    if(X > Y)
    {
        return X;
    }
    return Y;
}

uint64_t
square(uint64_t x)
{
    return x * x;
}

double
StraightDistance(coord* A, coord* B)
{
    return abs(sqrt(square(A->X - B->X)
                + square(A->Y - B->Y)
                    + square(A->Z - B->Z)));
}

int
main()
{
    ifstream Stream("puzzleinput.txt");
    vector<string> FileLines = GetLines(Stream);

    istringstream SStream;
    char Buff;
    for(int i=0; i<FileLines.size(); i++)
    {
        coord* C = new coord;
        SStream = istringstream(FileLines[i]);
        SStream >> C->X >> Buff >> C->Y >> Buff >> C->Z;
        Coords.push_back(C);
    }

    vector<vector<coord*>> Circuits;
    vector<coord_pair> AllPairs;
    for(int i=0; i<Coords.size(); i++)
    {
        Circuits.push_back(vector<coord*>(1, Coords[i]));
        Coords[i]->CircuitNo = i;
        cout << Coords[i]->X << ", " << Coords[i]->Y << ", "
             << Coords[i]->Z << ": " << Coords[i]->CircuitNo << endl;
        for(int j=i+1; j<Coords.size(); j++)
        {
            coord_pair Pair = {Coords[i], Coords[j], StraightDistance(Coords[i], Coords[j])};
            AllPairs.push_back(Pair);
        }
    }

    int ConnectedPairs = 0;
    while(ConnectedPairs < 1000 && AllPairs.size() > 0)
    {
        int ClosestPair = 0;
        for(int i=0; i<AllPairs.size(); i++)
        {
            if(AllPairs[i].Distance < AllPairs[ClosestPair].Distance)
            {
                ClosestPair = i;
            }
        }

        coord* A = AllPairs[ClosestPair].A;
        coord* B = AllPairs[ClosestPair].B;
        AllPairs.erase(AllPairs.begin() + ClosestPair);

        if(A->CircuitNo != B->CircuitNo)
        {
            int CircuitA = A->CircuitNo;
            int CircuitB = B->CircuitNo;
            for(int i=0; i<Circuits[CircuitB].size(); i++)
            {
                Circuits[CircuitB][i]->CircuitNo = CircuitA;
                Circuits[CircuitA].push_back(Circuits[CircuitB][i]);
            }
            Circuits[CircuitB].clear();
        }
        ConnectedPairs++;
    }

    cout << endl << endl;
    for(int i=0; i<Coords.size(); i++)
    {
        cout << Coords[i]->X << ", " << Coords[i]->Y << ", " << Coords[i]->Z << ": " << Coords[i]->CircuitNo << endl;
    }

    cout << endl;
    int Top1 = 0;
    int Top2 = 0;
    int Top3 = 0;
    
    for(int i=0; i<Circuits.size(); i++)
    {
        cout << "Circuit no. " << i << " has " << Circuits[i].size() << " coords in it." << endl;
        if(Circuits[i].size() > Top1)
        {
            Top1 = Circuits[i].size();
        }
        else if(Circuits[i].size() > Top2)
        {
            Top2 = Circuits[i].size();
        }
        else if(Circuits[i].size() > Top3)
        {
            Top3 = Circuits[i].size();
        }
    }
    int Total = Top1 * Top2 * Top3;
    cout << Total << endl;

}
