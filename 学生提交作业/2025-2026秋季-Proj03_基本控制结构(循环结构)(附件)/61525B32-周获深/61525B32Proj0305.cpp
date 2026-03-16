#include<iostream>
int main()
{
    using namespace std;
    cout<<"input n(n<50):";
    long long n;cin>>n;
    long long s[51],sum[51]={};
    s[0]=1;
    for(int i=1;i<=n;++i)
    s[i]=i*s[i-1],sum[i]=sum[i-1]+s[i];
    cout<<"sum=";
    for(int i=n;i>1;--i)
    cout<<i<<"!+";
    cout<<"1="<<sum[n]<<endl;

}