#include "DFS.h"
#include "csvReader.h"
#include <queue>
#include <chrono>
#include <algorithm>
#include <iostream>
#include <functional>
#include <set>
#include <cassert>
using namespace std;
using L=long long;
struct Node {int i,w,link; L p;};
Solution bfs(const Knapsack& k){
    queue<Node> q;
    vector<pair<int,int>> links;
    Solution s;
    int last=-1;
    q.push({0,0,-1,0});
    while(!q.empty()){
        s.peakFrames=max(s.peakFrames,q.size());
        Node x=q.front();q.pop();
        if(x.i==k.n){
            if(x.p>s.maxProfit){s.maxProfit=x.p;last=x.link;s.totalWeight=x.w;}
            continue;
        }
        Item t=k.items[x.i];
        if(x.w+t.weight<=k.capacity){
            links.push_back({t.index,x.link});
            q.push({x.i+1,x.w+t.weight,int(links.size()-1),x.p+t.profit});
        }
        q.push({x.i+1,x.w,x.link,x.p});
    }
    for(int l=last;l!=-1;l=links[l].second)s.selectedItems.push_back(links[l].first);
    reverse(s.selectedItems.begin(),s.selectedItems.end());
    s.bufferBytes=s.peakFrames*sizeof(Node)+links.capacity()*sizeof(links[0]);
    return s;
}
Solution dp(const Knapsack& k,bool top){
    auto a=k.items;
    sort(a.begin(),a.end(),[](Item x,Item y){return x.index<y.index;});
    int n=k.n,W=k.capacity;
    vector<L> d((n+1)*(W+1));
    vector<unsigned char> seen(top?d.size():0);
    auto at=[&](int i,int w){return i*(W+1)+w;};
    function<L(int,int)> F=[&](int i,int w)->L{
        if(!i||!w)return 0;
        auto j=at(i,w);
        if(seen[j])return d[j];
        auto t=a[i-1];
        L v=F(i-1,w);
        if(t.weight<=w)v=max(v,F(i-1,w-t.weight)+t.profit);
        seen[j]=1;return d[j]=v;
    };
    if(top)F(n,W);
    else for(int i=1;i<=n;i++){
        auto t=a[i-1];
        for(int w=1;w<=W;w++){
            L v=d[at(i-1,w)];
            if(t.weight<=w)v=max(v,d[at(i-1,w-t.weight)]+t.profit);
            d[at(i,w)]=v;
        }
    }
    Solution s;
    s.maxProfit=d[at(n,W)];
    int w=W;
    for(int i=n;i>0&&w;i--)if(d[at(i,w)]!=d[at(i-1,w)]){
        s.selectedItems.push_back(a[i-1].index);w-=a[i-1].weight;
    }
    reverse(s.selectedItems.begin(),s.selectedItems.end());
    s.totalWeight=W-w;
    s.bufferBytes=d.size()*sizeof(L)+seen.size();
    return s;
}
int main(int argc, char** argv){
    string root = argc > 1 ? argv[1] : "knapsack_dataset_students";
    int count = 0;
    cout<<"id,n,family,W,method,us,profit,weight,bytes,peak_frames,ids\n";
    for(int n:{10,20,30,50,75,100,150,250}){
        string t=to_string(n);while(t.size()<4)t="0"+t;
        string b=root+"/knapsack_n"+t+"/";
        vector<Knapsack> v;
        if(!loadDataset(b+"instances_n"+t+".csv",b+"items_n"+t+".csv",v))return 1;
        for(auto& k:v){
            if(k.replicate!=1 && k.replicate!=2) continue;
            if(n>20&&k.family!="greedy_trap")continue;
            ++count;
            Solution s[5]; double us[5]={};
            const char* names[]={"Recursive","Iterative","BFS","Memo","Tab"};
            for(int r=0;r<3;r++)for(int j=0;j<5;j++){
                int m=(j+r+k.replicate)%5;
                auto start=chrono::steady_clock::now();
                Solution x=m==0?recursiveDFS(k):m==1?iterativeDFS(k):m==2?bfs(k):dp(k,m==3);
                auto end=chrono::steady_clock::now();
                us[m]+=chrono::duration<double,micro>(end-start).count()/3;
                int w=0;L p=0;set<int> ids;
                for(int id:x.selectedItems){
                    assert(ids.insert(id).second);
                    auto it=find_if(k.items.begin(),k.items.end(),[&](Item t){return t.index==id;});
                    assert(it!=k.items.end());w+=it->weight;p+=it->profit;
                }
                assert(w<=k.capacity&&w==x.totalWeight&&p==x.maxProfit);
                s[m]=move(x);
            }
            for(int m=0;m<5;m++){
                auto& x=s[m];assert(x.maxProfit==s[0].maxProfit);
                cout<<k.id<<','<<n<<','<<k.family<<','<<k.capacity<<','<<names[m]<<','<<us[m]<<','<<x.maxProfit<<','<<x.totalWeight<<','<<x.bufferBytes<<','<<x.peakFrames<<',';
                for(auto id:x.selectedItems)cout<<id<<' ';
                cout<<'\n';
            }
        }
    }
    if (count != 52) {
        cerr << "Expected 52 selected instances, got " << count << endl;
        return 2;
    }
}
