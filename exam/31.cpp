#include<iostream>
#include<vector>
#include<queue>

const int INF=0x3f3f3f3f;
using namespace std;

vector<int> dij(const vector<vector<pair<int,int>>>& G,int n,int st){
    vector<bool> vis(n+1,false);
    vector<int> dist(n+1,INF);
    priority_queue<pair<int,int>,vector<pair<int,int>>,greater<pair<int,int>>> heap;
    //pair<weight,node>
    dist[st]=0;
    heap.emplace(0,st);
    while(!heap.empty()){
        auto [a,b]=heap.top();
        heap.pop();
        if(vis[b]) continue;
        vis[b]=true;
        for(auto [u,v]:G[b]){
            if(dist[u]>dist[b]+v){
                dist[u]=dist[b]+v;
                heap.emplace(dist[u],u);
            }
        }
    }
    return dist;
}
struct metro{
    int x,y,z;
    metro():x(0),y(0),z(0){}
    metro(int x,int y,int z):x(x),y(y),z(z){}
};
int main(){
    int n,s,t;
    while(cin >>n>>s>>t){
        vector<vector<pair<int,int>>> G(n+1);
        int m;
        cin >>m;
        while(m--){
            int a,b,c;
            cin>>a>>b>>c;
            G[a].emplace_back(b,c);
            G[b].emplace_back(a,c);
        }
        int k;
        cin >>k;
        vector<metro> Metro(k);
        for(int i=0;i<k;++i){
            int a,b,c;
            cin >>a>>b>>c;
            Metro[i]=metro(a,b,c);
        }
        vector<int> sd=dij(G,n+1,s);
        vector<int> td=dij(G,n+1,t);
        int mintime=sd[t];
        int index=-1;
        for(int i=0;i<k;++i){
            auto it=Metro[i];
            if(sd[it.x]!=INF&&td[it.y]!=INF){
                int cand = sd[it.x]+td[it.y]+it.z;
                if(cand<mintime||(cand==mintime&&it.x<index)){
                    mintime=cand;
                    index=it.x;
            }
            }
            
            if(sd[it.y]!=INF&&td[it.x]!=INF){
                int cand=sd[it.y]+td[it.x]+it.z;
                if(cand<mintime||(cand==mintime&&it.y<index)){
                    mintime=cand;
                    index=it.y;
            }
            }
            
        }
        cout<<mintime<<'\n';
        if(index==-1){
            cout<<"no metro\n";
        }else{
            cout<<index<<'\n';
        }
    }
    return 0;
}