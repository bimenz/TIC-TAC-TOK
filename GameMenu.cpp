#include "GameLauncher.h"

using namespace std;

int main() {
	vector<string> GameNames={"InfinityXO","ConnectFour","PyramidXO","Misere", "SUS", "FourByFour",
		"Numerical XO","Diamond","Memory"};

	int choice,exit=0;

	while(!exit){
		cout<<"\nChoose a Game\n";

		for(int i=0;i<GameNames.size();i++){
			cout<< i+1<<'.'<<GameNames[i]<<'\n';
		}

		cout<<"0.exit\n";
		cin>>choice;

		switch (choice) {
			case 0:
				exit=1;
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
				launchFourByFour();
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

			default:
				cout<<"INVALID\n";
				break;
		}
	}
}
