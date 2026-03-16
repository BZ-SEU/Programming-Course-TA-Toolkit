#include <iostream>
#include <cstdlib>
void CalConv(double* fs,double*& ResultArr,double* flt,int fm_w,int ResultLen,int fm_f,int fm_s,int ResultIndex){
    double Sum=0;
    int OriginIndex=ResultIndex*fm_s;
    for(int OperatorIndex=0;OperatorIndex<fm_f;OperatorIndex++){
        Sum+=flt[OperatorIndex]*fs[OriginIndex];
        OriginIndex++;
    }
    ResultArr[ResultIndex]=Sum;
}
/*
@br1ef将卷积后的新特征存储在动态数组中，并将该数组首地址做为函数的返回值
@param fs原始特征信号在内存空间中存放的首地址
@param flt卷积核存放的首地址
@param fm w原始特征信号长
@param fm f卷积核长度
@param fm s卷积步长
@return double*卷积后的新特征数组首地址
*/
double*conv(double*fs,double*flt,int fm_w,int fm_f,int fm_s){
    double* ResultArr;
    int ResultLen=(fm_w-fm_f)/fm_s;
    ResultArr= new double[ResultLen];
    for(int ResultIndex=0;ResultIndex<ResultLen;ResultIndex++){
        CalConv(fs,ResultArr,flt,fm_w,ResultLen,fm_f,fm_s,ResultIndex);
    }
    return ResultArr;
}
int main(){
    using namespace std;
    double flt[4]={-2.5,0,1,1.5};
    int fm_f=4;
    double fs[20]={0};
    int fm_w=20;
    int fm_s=2;
    for(int Index=0;Index<fm_w;Index++){
        //fs[Index]=1+(double)rand()*19.0/RAND_MAX;       
        fs[Index] = 1 + rand() % 20;
    }
    double* ResultArr;
    ResultArr=conv(fs,flt,fm_w,fm_f,fm_s);
    cout<<"Filter:\n";
    for(int Index=0;Index<fm_f;Index++){
        cout<<flt[Index]<<"\t";
    }
    cout<<endl;
    cout<<"Origin:\n";
    for(int Index=0;Index<fm_w;Index++){
        cout<<fs[Index]<<"\t";
    }
    cout<<endl;
    cout<<"Result:";
    for(int Index=0;Index<(fm_w-fm_f)/fm_s;Index++){
        cout<<ResultArr[Index]<<"\t";
    } 
    return 0;
}