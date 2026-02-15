#include<iostream>
#include<vector>
#include<list>
#include<unordered_set>
using namespace std ;

vector<list<int>> graph;
int v;
unordered_set<int> visited;
void add_edge(int src,int dest,bool bi_dir = true){
    graph[src].push_back(dest);
    if(bi_dir){
        graph[dest].push_back(src);
    }
}
bool dfs(int curr,int end){
    if (curr == end) return true;
    visited.insert(curr); // mark visited
    // now go to all neighbours of curr
    for(auto neighbour: graph[curr]){
        if(not visited.count(neighbour)) { // visited.count(neighbour)==0 ensures we only visit nodes that haven't been 
            //visited before to prevent infinite loops in cyclic graphs
            bool result = dfs(neighbour,end);
            if(result==true) return true;
        } 
    }
    return false;
}
bool any_path(int src ,int dest){
    return dfs(src,dest);
}
int main (){
    cout<<"no of vertices";
    cin>>v; // no of vertices
    graph.resize(v,list<int>());
    int e;
    cout<<"no of edges";
    cin>>e;
    visited.clear();
    while(e--){
        int src,dest;
        cin>>src>>dest;
        add_edge(src,dest);
    }
    int x,y;
    cout<<"enter the source";
    cin>>x;
    cout<<"enter the dest";
    cin>>y;
    cout<<any_path(x,y)<<"\n";
}