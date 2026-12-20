#include<iostream>
#include<vector>
#include<queue>

const int INF =0x3f3f3f3f;
using namespace std;

int prim(const vector<vector<pair<int,int>>>& G,int n){
    //n个顶点构成的图
    vector<bool> vis(n,false);
    vector<int> key(n,INF);
    //维护一个把v拉入生成树的最小代价数组,意思是对于每个点从0到n都对应着一个加入生成树的最小代价
    //对于朴素prim而言,一共要遍历n次,每次添加一个顶点进入生成树.每次挑选的点都要像dijkstra一样重新更新它的邻接点
    //所以它和dij算法的时间复杂度类似都是n方
    //同样的也都可以用小根堆进行优化
    priority_queue<pair<int,int>,vector<pair<int,int>>,greater<pair<int,int>>> heap;
    //维护一个小根堆，pair<weight,node>,用于适配greater
    key[0]=0;
    heap.emplace(0,0);
    int sum=0;
    while(!heap.empty()){
        auto [a,b] =heap.top();
        heap.pop();
        if(vis[b]) continue;
        vis[b]=true;
        sum+=a;
        for(auto [v,u]:G[b]){
            if((!vis[v])&&key[v]>u){
                key[v]=u;
                heap.emplace(u,v);
            }
        }
    }
    return sum;
    
}
int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n,en;
    cin >> n >> en;
    vector<vector<pair<int,int>>> G(n+1);//引入虚拟顶点所以多了一个
    for(int i=0;i<n;++i){
        int a;
        cin >> a;
        G[n].emplace_back(i,a);
        G[i].emplace_back(n,a);
    }//每个点都填充连线虚拟顶点的虚拟边
    for(int i=0;i<en;++i){
        int a,b,c;
        cin >> a >> b >> c;
        G[a].emplace_back(b,c);
        G[b].emplace_back(a,c);
    }//每个点之间的边,pair<node,weight>
    cout << prim(G,n+1);
    return 0;
}