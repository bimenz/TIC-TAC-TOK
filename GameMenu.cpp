#ifndef GameMenu_H
#define GameMenu_H

#include "GameLauncher.h"
using namespace std;

int main(){
    vector<string> GameNames={"InfinityXO"};


    cout<<"\nChoose a Game\n";
    for(int i=0;i<GameNames.size();i++){
        cout<< i+1<<'.'<<GameNames[i]<<'\n';
    }
    cout<<"0.exit\n";
    int choice; cin>>choice;
    switch (choice){
    case 0:
        break;
    case 1:
        launchINF();
        break;
    
    default:
        cout<<"INVALID\n";
        break;
    }
}

#endif // GameMenu_H
