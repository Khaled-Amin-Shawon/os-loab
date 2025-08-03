#include<bits/stdc++.h>
using namespace std;

int MRU(vector<int>& pages , int capacity){
    int fault=0;
   unordered_map< int, list<int>::iterator>pageMap;
    list<int>q;
    for(int page : pages){
        if(pageMap.find(page)==pageMap.end()){
            if(q.size()==capacity){
                int old = q.front();
                q.pop_front();
                pageMap.erase(old);
            }
            q.push_front(page);
            pageMap[page]= q.begin();
            fault++;
        }
        else{
            q.erase(pageMap[page]);
            q.push_front(page);
            pageMap[page]=q.begin();
        }
    }
    return fault;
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
    cout<<"Page Faults: "<<MRU(pages,capacity)<<"\n";
    return 0;
}