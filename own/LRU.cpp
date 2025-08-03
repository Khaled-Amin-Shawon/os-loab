#include<bits/stdc++.h>
using namespace std;

int LRU(vector<int>&pages, int capacity){
    int faults=0;
    unordered_map<int, list<int>:: iterator> pageMap;
    list<int>lrulist;
    for(int page : pages){
        if(pageMap.find(page)==pageMap.end()){
            if(lrulist.size()== capacity){
                int old = lrulist.back();
                lrulist.pop_back();
                pageMap.erase(old);
            }
            lrulist.push_front(page);
            pageMap[page]= lrulist.begin();
            faults++;
        }
        else{
            lrulist.erase(pageMap[page]);
            lrulist.push_front(page);
            pageMap[page]=lrulist.begin();
        }
        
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
    cout<<"Page Faults: "<<LRU(pages,capacity)<<"\n";
    cout<<"Page Faults: "<<lruPageReplacement(pages,capacity)<<"\n";
    return 0;
}