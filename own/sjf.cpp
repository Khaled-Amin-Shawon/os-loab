#include<bits/stdc++.h>
using namespace std;
int main(){
    int n;  cin>>n;
    vector<tuple<int ,int, int, int , int , int >>p;
    for(int i=0; i<n; i++){
        int at, bt;
        cout<<"for p"<<i+1<<" at & bt: "; cin>>at>>bt;
        p.push_back(make_tuple(i+1, at,bt,0,0,0));
    }
    int curt=0, count=0;
    vector<bool>completed(n,false);
    float twt=0, ttat=0;
    cout<<"\n Gannt chart\n";
    while(count<n){
        int ind=-1, min_bt=INT_MAX;
        for(int i=0; i<n; i++){
            int at=get<1>(p[i]);
            int bt=get<2>(p[i]);
            if(!completed[i] && at<=curt && bt< min_bt){
                min_bt=bt;  ind=i;
            }
        }
        if(ind!=-1){
            int at=get<1>(p[ind]);
            int bt=get<2>(p[ind]);
            if(curt<at) curt=at;
            int ct=curt+bt;
            int wt=curt-at;
            int tat=wt+bt;
            curt=ct;
            completed[ind]=true;
            count++;
            p[ind]=make_tuple(get<0>(p[ind]), at, bt, ct, wt, tat);
            cout<<"[P"<<get<0>(p[ind])<<" & t="<<curt<<"] ";
            twt+=wt;
            ttat+=tat;
        }
        else{
            curt++;
        }
    }
    cout<<"\n\nProcess\tAT\tBT\tCT\tWT\tTAT\n";
    for(auto &p: p){
        cout<<"P"<<get<0>(p)<<"\t"<<get<1>(p)<<"\t"<<get<2>(p)<<"\t"<<get<3>(p)<<"\t"<<get<4>(p)<<"\t"<<get<5>(p)<<"\n";
    }
    cout<<"\nAverage Waiting Time: "<<twt/n;
    cout<<"\nAverage Turnaround Time: "<<ttat/n<<"\n";
    return 0;
}