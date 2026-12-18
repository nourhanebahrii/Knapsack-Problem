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
int main(){
 cout<<"n,id,capacity,cells,status,top_us,bottom_us,profit,weight,ids\n";
 for(int n:{10,20,30,50,75,100,150,250,400,650,1000,1600,2500,4000,10000}){
  string t=to_string(n);while(t.size()<4)t="0"+t;
  string b="knapsack_dataset_students/knapsack_n"+t+"/";
  vector<Knapsack> v;
  if(!loadDataset(b+"instances_n"+t+".csv",b+"items_n"+t+".csv",v)||v.size()!=1000)return 2;
  for(auto& k:v){
   L cells=(n+1LL)*(k.capacity+1LL);
   cout<<n<<','<<k.id<<','<<k.capacity<<','<<cells<<',';
   if(cells>600000){cout<<"CELL_LIMIT,,,,,\n";continue;}
   double time_us[2]={}; Solution ans[2];
   for(int r=0;r<3;r++)for(int j=0;j<2;j++){
    int m=(k.replicate+r+j)%2;
    auto start=chrono::steady_clock::now();
    auto x=dp(k,m==0);
    auto stop=chrono::steady_clock::now();
    time_us[m]+=chrono::duration<double,micro>(stop-start).count()/3;
    set<int> used; L w=0,p=0;
    for(int i:x.selectedItems){
     assert(used.insert(i).second);
     auto it=find_if(k.items.begin(),k.items.end(),[&](Item t){return t.index==i;});
     assert(it!=k.items.end());w+=it->weight;p+=it->profit;
    }
    assert(p==x.maxProfit&&w==x.totalWeight&&w<=k.capacity);
    ans[m]=move(x);
   }
   assert(ans[0].maxProfit==ans[1].maxProfit&&ans[0].selectedItems==ans[1].selectedItems);
   cout<<"OK,"<<time_us[0]<<','<<time_us[1]<<','<<ans[0].maxProfit<<','<<ans[0].totalWeight<<',';
   for(int i:ans[0].selectedItems)cout<<i<<' ';
   cout<<'\n';
  }
  cout.flush();cerr<<n<<endl;
 }
}
