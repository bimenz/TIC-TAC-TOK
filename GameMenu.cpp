#include "GameLauncher.h"

using namespace std;

int main()
{
    srand(time(0));
    vector<string> GameNames = {"InfinityXO", "ConnectFour", "PyramidXO", "Misere", "SUS", "Word XO", "Numerical XO", "Diamond", "Memory", "FourByFour", "UltimateXO", "FiveByFive", "ObstaclesXO"};
    int choice, exit = 0;
    while (!exit)
    {
        cout << "\nChoose a Game :\n\n";
        for (int i = 0; i < GameNames.size(); i++)
        {
            cout << ((i + 1) / 10 < 1 ? "0" : "") << i + 1 << ") " << GameNames[i] << '\n';
        }
        cout << "00) exit\n\n";
        cin >> choice;
        switch (choice)
        {
        case 0:
            exit = 1;
            break;
        case 1:
            launchINF();
            break;
        case 2:
            launchConnectFour();
            break;
        case 3:
            launchPyramid();
            break;
        case 4:
            launchMisere();
            break;
        case 5:
            launchSUS();
            break;
        case 6:
            launchWordXO();
            break;
        case 7:
            launchNumXO();
            break;
        case 8:
            launchDiamond();
            break;
        case 9:
            launchMemory();
            break;
        case 10:
            launchFourByFour();
            break;
        case 11:
            launchUltimateXO();
            break;
        case 12:
            launchFiveByFive();
            break;
        case 13:
            launchObstacles();
            break;

        default:
            cout << "INVALID\n";
            break;
        }
    }
}
