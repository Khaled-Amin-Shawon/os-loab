#include<bits/stdc++.h>
using namespace std;

int main(){
    int n;
    cout<<"Enter the number of Processes: ";
    cin>>n;

    vector<tuple<int, int, int ,int , int , int>>processes;
    for(int i=0;i<n; i++){
        int at, bt;
        cout<<"for p"<<i+1<<" at & bt: ";
        cin>>at>>bt;
        processes.push_back(make_tuple(i+1,at,bt,0,0,0));
    }

    sort(processes.begin(), processes.end(),[](auto &a, auto&b){
        return get<1>(a) < get<1>(b);
    });

    int curT=0;
    float twt=0, ttat=0;
    cout<<"\n Gannt chart\n";
    for(int i=0;i<n;i++){
        int id = get<0>(processes[i]);
        int at= get<1>(processes[i]);
        int bt= get<2>(processes[i]);
        if(curT<at) curT=at;
        int ct=curT+bt;
        int wt=curT-at;
        int tat= wt+bt;
        curT+=bt;
        processes[i]=make_tuple(id,at,bt,ct,wt,tat);
        cout<<"[P"<<id<<" & t="<<curT<<"] ";
        twt+=wt;
        ttat+=tat;
    }
    cout<<"\n\nProcess\tAT\tBT\tCT\tWT\tTAT\n";
    for(auto &p: processes){
        cout<<"P"<<get<0>(p)<<"\t"<<get<1>(p)<<"\t"<<get<2>(p)<<"\t"<<get<3>(p)<<"\t"<<get<4>(p)<<"\t"<<get<5>(p)<<"\n";
    }
    cout<<"\nAverage Waiting Time: "<<twt/n;
    cout<<"\nAverage Turnaround Time: "<<ttat/n<<"\n";
    return 0;
}