#include <fstream>
#include <iostream>
#include <string>
#include <cstdint>
#include "../utils/calebs_utils.cpp"

int
main()
{
    ifstream Stream;
    Stream.open("puzzleinput.txt");
    file_lines FileLines = GetLines(Stream);

    uint64_t JoltageSum = 0;
    int JoltageLength = 12;
    int JoltageDigits[JoltageLength];
    string Line;
    int CurrentDigit;
    uint64_t LineTotalJoltage;

    for(int LineNum=0; LineNum<FileLines.Size; LineNum++)
    {
        LineTotalJoltage = 0;
        Line = FileLines.Lines[LineNum];
        cout << Line << endl;
        ZeroIntArray(JoltageDigits, JoltageLength);
        for(int I=0; I<JoltageLength; I++)
        {
            JoltageDigits[I] = I;
        }
        
        for(int K=1; K < Line.size(); K++)
        {
            for(int J=0; J<JoltageLength; J++)
            {
                if(stoi(Line.substr(K, 1)) > stoi(Line.substr(JoltageDigits[J], 1))
                   && (JoltageLength-(J+1)) <= (Line.size()-(K+1))
                   && (K > JoltageDigits[J]))
                {
                    for(int X=0; J+X<JoltageLength; X++)
                    {
                        JoltageDigits[J+X] = K+X;
                    }
                    break;
                }
            }
        }
        
        for(int i=0; i<JoltageLength; i++)
        {
            LineTotalJoltage += stoi(Line.substr(JoltageDigits[i], 1)) * Pow(10, (JoltageLength-(i+1)));
        }
        cout << "Line total joltage = " << LineTotalJoltage << endl;
        JoltageSum += LineTotalJoltage;
    }
    cout << "TOTAL total voltage = " << JoltageSum << endl;
}
