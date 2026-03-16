#include<iostream>
#include<cmath>
#include<random>
using namespace std;
double rnd(double a,double b){
   // cout<<rand()*1.0/(RAND_MAX)*(b-a)+a<<endl;
    return rand()*1.0/(RAND_MAX)*(b-a)+a;
}
//生成a到b之间的随机数
double s(double x){
    return sin(x/50)+0.1*rnd(-1,1);
}
//生成信号，x是n,返回信号原始值
void Createdata(double sig[],int n){
    if(n==0){
        for(int i=1;i<=100;i++){
            sig[i]=(s(0)+s(0)+s(0)+s(0)+s(0))/5.0;
            cout<<sig[i]<<" ";
        }
        return;
    }
    double cpy[101]={};
    for(int i=1;i<=100;i++){
        cpy[i]=s(n);
    }
    for(int i=1;i<=100;i++){
        switch (i){
            case 1:
            sig[i]=cpy[i];
            break;
            case 2:
            sig[i]=(cpy[i-1]+cpy[i])/2.0;
            break;
            case 3:
            sig[i]=(cpy[i-2]+cpy[i-1]+cpy[i])/3.0;
            break;
            case 4:
            sig[i]=(cpy[i-3]+cpy[i-2]+cpy[i-1]+cpy[i])/4.0;
            break;
            default:
            sig[i]=(cpy[i-4]+cpy[i-3]+cpy[i-2]+cpy[i-1]+cpy[i])/5.0;
           //cout<<sig[i]<<" ";
            break;    
        }
    }
}
//产生数据 数组地址，n为信号公式中的n值，无返回值
void Mean(double sig[],int N){
    double mean=0.0;
    for(int i=1;i<=N;i++){
        mean+=sig[i];
    }
    mean/=N;
    cout<<"均值为:"<<mean<<endl;
}
//计算均值，数组地址，N为数据个数，无返回值
void Variance(double sig[],int N){
    double mean=0.0;
    for(int i=1;i<=N;i++){
        mean+=sig[i];
    }
    mean/=N;
    double variance=0.0;
    for(int i=1;i<=N;i++){
        variance+=(sig[i]-mean)*(sig[i]-mean);
    }
    variance/=N;
    cout<<"方差为:"<<variance<<endl;
}
//计算方差，数组地址，N为数据个数，无返回值
void StdDeviation(double sig[],int N){
    double mean=0.0;
    for(int i=1;i<=N;i++){
        mean+=sig[i];
    }   
    mean/=N;
    double variance=0.0;
    for(int i=1;i<=N;i++){
        variance+=(sig[i]-mean)*(sig[i]-mean);
    }
    variance/=N;
    double stddev=sqrt(variance);
    cout<<"标准差为:"<<stddev<<endl;
}
//计算标准差，数组地址，N为数据个数，无返回值
int main(){
    srand(0);
    int n;
    cout<<"请输入n的大小:"<<endl;
    int N;
    cin>>n;
    cout<<"请输入产生数据的大小"<<endl;
    cin>>N;
    double sig[101]={};
    Createdata(sig,n);
    Mean(sig,N);
    Variance(sig,N);
    StdDeviation(sig,N);
    return 0;
}