//求球体表面积、体积和重量
#include <iostream>
using namespace std;
int main()
{
    float a = 0, b=0,c=0,d=0,e=0,A= 0;
    cout << "各科成绩 a，b，c，d，e: ";
    cin >> a >>b >>c >>d >>e ;
    A  = (a + b + c + d + e)/5;
    cout << "平均成绩为: " << A << endl;
    return 0;
}