#include <fstream>
#include <sstream>
#include <string>
#include <iostream>

int ZeroCount = 0;

int DoClicks(int DialPos, char Direction, int Amount)
{
    for(int i=0; i < Amount; i++)
    {
        if(Direction == 'L')
        {
            DialPos--;
        }
        else if(Direction == 'R')
        {
            DialPos++;
        }
        if(DialPos == -1)
        {
            DialPos = 99;
        }
        else if(DialPos == 100)
        {
            DialPos = 0;
        }
        if(DialPos == 0)
        {
            ZeroCount++;
        }
    }
    return DialPos;
}

int main()
{
    int MaxDial = 99;
    int DialPos = 50;

    std::ifstream stream;
    stream.open("puzzleinput.txt");

    std::string line;
    char direction;
    int amount;
    std::cout << DialPos << std::endl;
    while(std::getline(stream, line))
    {
        std::istringstream iss(line);
        if(!(iss >> direction >> amount)) { break; }

        std::cout << direction << amount << " -> ";
        DialPos = DoClicks(DialPos, direction, amount);
        std::cout << DialPos << std::endl;
    }
    std::cout << ZeroCount << std::endl;
}
