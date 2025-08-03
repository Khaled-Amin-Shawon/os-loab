#include<bits/stdc++.h>
using namespace std;

void Best_fit(vector<int>&p , vector<int>block){
    int n=p.size(), m=block.size();
    vector<int>alocation(n,-1);
    for(int i=0; i<n; i++){
       int bestInd=-1;
        for(int j=0; j<m ; j++){
            cout<<p[i]<<" "<<block[j]<<" ";
            if(block[j]>=p[i]){
                if(bestInd==-1 || block[j]< block[bestInd]){
                    bestInd=j;
                }
            }
        }
        if(bestInd!=-1){
            alocation[i]=bestInd;
            block[bestInd]-=p[i];
        }
        cout<<endl;
    }
    for(int i=0; i<n; i++){
        if(alocation[i]!=-1)
        cout<<"process"<<i<<" is alocated in block"<<alocation[i]+1<<endl;
        else
        cout<<"process"<<i<<" is not alocated in any block"<<endl;
    }
}
int main(){
    int n,m;
    cin>>n>>m;
    vector<int>p(n),block(m);
    for(int i=0; i<n; i++){
        cin>>p[i];
    }
    for(int i=0; i<m; i++){
        cin>>block[i];
    }
    Best_fit(p,block);
}