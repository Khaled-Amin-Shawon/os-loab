#include<bits/stdc++.h>
using namespace std;

int FIFO(vector<int>&pages, int capacity){
    int faults=0;
    set<int>s;
    queue<int>q;
    
    for(int i=0; i<pages.size(); i++){
        cout<< i<<" "<< pages[i]<<" ";
        if(s.find(pages[i])==s.end()){
            if(s.size()==capacity){
                int old = q.front();
                q.pop();
                s.erase(old);
            }
            s.insert(pages[i]);
            q.push(pages[i]);
            faults++;
            cout<<faults;
        }
        cout<<endl;
    }
    return faults;
}
int main(){
    int n;  cin>>n;
    vector<int>pages(n);
    cout<<"Enter page Strring : ";
    for( int i=0; i<n; i++){
        cin>>pages[i];
    }
    cout<<"Enter frame capacity : ";
    int capacity;  cin>>capacity;
    cout<<"Page Faults: "<<FIFO(pages,capacity)<<"\n";
    return 0;
}