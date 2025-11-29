#include "GameLauncher.h"
using namespace std;

int main()
{
    vector<string> GameNames = {"Infinity XO", "ConnectFour", "Pyramid XO", "Misere XO", "SUS", "Word XO", "Numerical XO"};
    int choice, exit = 0;
    while (!exit)
    {
        cout << "\nChoose a Game\n";
        for (int i = 0; i < GameNames.size(); i++)
        {
            cout << i + 1 << '.' << GameNames[i] << '\n';
        }
        cout << "0.exit\n";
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

        default:
            cout << "INVALID\n";
            break;
        }
    }
}