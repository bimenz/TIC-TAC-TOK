#pragma once
//incomplete
int dx[4]={1,0,1,1};
int dy[4]={0,1,1,-1};

int score(pair<int,int>lst,vector<vector<char>> board){
    auto [x,y]=lst;
    char sym=board[x][y];
    int cx,cy;
    int ConnectedCells[4]={1,1,1,1};
    for(int i=0;i<4;i++){
        for(auto sign:{-1,1}){
            cx=x+sign*dx[i],cy=y+sign*dy[i];
            for(int j=0;j<3;j++){
                if(cx<0 || cx>=6 || cy<0 || cy>=7 || board[cx][cy]!=sym)break;
                ConnectedCells[i]++;
                cx+=sign*dx[i],cy+=sign*dy[i];
            }
        }
    }
    int sum=0;
    for(int i=0;i<4;i++){
        if(ConnectedCells[i]==2) sum+=10;
        else if(ConnectedCells[i]==3) sum+=100;
        else if(ConnectedCells[i]>=4) sum+=1000000000;
    }
    sum+=5-abs(3-y);
    return sum;
}

