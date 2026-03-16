#include<iostream>
#include<queue>
using namespace std;
struct{
    int x;
    int y;
    int z;
    bool isUsed;
}hole[1005];
int main(){
    int T;
    cin>>T;
    while(T--){//每组数据
        int n,h,r;
        cin>>n>>h>>r;queue<int> q;
        for(int i=0;i<n;i++){
            cin>>hole[i].x>>hole[i].y>>hole[i].z;
            hole[i].isUsed=false;
            if(hole[i].z<=r){
                q.push(i);
                hole[i].isUsed=true;
            }
        }
        int bl=0;
        while(!q.empty()){
            int now=q.front();
            //出口
            if(hole[now].z+r>=h){
                //cout<<"Yes"<<endl;
                bl=1;
                break;
            }
            q.pop();
            for(int i=0;i<n;i++){
                if(!hole[i].isUsed){
                    int dx=hole[now].x-hole[i].x;
                    int dy=hole[now].y-hole[i].y;
                    int dz=hole[now].z-hole[i].z;
                   // cout<<"Checking hole "<<i<<": dx="<<dx<<", dy="<<dy<<", dz="<<dz<<endl;
                    if(dx*dx+dy*dy+dz*dz<=4*r*r){
                        hole[i].isUsed=true;
                        q.push(i);//加入队列
                       // cout<<i<<endl;
                    }
                }
            }
        }
        if(bl)cout<<"Yes"<<endl;
        else cout<<"No"<<endl;
    }
}
//BFS广搜，复杂度O（T*N*N）
//优化的话可以双向广搜
//进度这么快了吗qwq，下一步不会开始跑最小生成树和最大流吧
//还可以用动态规划做，但是在数字比较大的时候更低效
//也可以用并查集做，最后判断首层和顶层的集合是否相交就行，复杂度和BFS差不多

