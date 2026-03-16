#include <iostream>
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
    double flt1[]={0.3,0.3,0.3};
    int fm_f1=3;
    cout<<"Filter1:\n";
    for(int Index=0;Index<fm_f1;Index++){
        cout<<flt1[Index]<<"\t";
    }
    cout<<endl;
    double flt2[]={-1,1,1};
    int fm_f2=3;
    cout<<"Filter2:\n";
    for(int Index=0;Index<fm_f2;Index++){
        cout<<flt2[Index]<<"\t";
    }
    cout<<endl;
    double flt3[]={-1,1,-1};
    int fm_f3=3;
    cout<<"Filter3:\n";
    for(int Index=0;Index<fm_f3;Index++){
        cout<<flt3[Index]<<"\t";
    }
    cout<<endl;
    double fs[]={1,1,12,14,12,10,6,20,7,5,3,2,1,1,10,14,13,12,12,12,9,7,17,1,1,1,0};
    int fm_w=sizeof fs/sizeof (double);
    int fm_s=1;
    cout<<"Origin:\n";
    for(int Index=0;Index<fm_w;Index++){
        cout<<fs[Index]<<"\t";
    }
    cout<<endl;
    double* FlitedArr;
    FlitedArr=conv(fs,flt1,fm_w,fm_f1,fm_s);
    cout<<"FlitedArr:";
    for(int Index=0;Index<(fm_w-fm_f1)/fm_s;Index++){
        cout<<FlitedArr[Index]<<"\t";
    } 
    cout<<endl;
    double* UpTrendArr;
    UpTrendArr=conv(FlitedArr,flt2,fm_w,fm_f2,fm_s);
    cout<<"UpTrendArr:";
    for(int Index=0;Index<(fm_w-fm_f2)/fm_s;Index++){
        cout<<UpTrendArr[Index]<<"\t";
    } 
    cout<<endl;
    double* BurrsArr;
    BurrsArr=conv(fs,flt3,fm_w,fm_f3,fm_s);
    cout<<"BurrsArr:";
    for(int Index=0;Index<(fm_w-fm_f3)/fm_s;Index++){
        cout<<BurrsArr[Index]<<"\t";
    } 
    cout<<endl;
    int UpTrendLen = (fm_w - fm_f2) / fm_s;
    cout<<"UpTrend\n";
    bool flag=0;
    for(int Index = 0; Index < UpTrendLen; Index++){  // 从第二个元素开始判断
        if(UpTrendArr[Index] > 15 && flag==0){
            cout<<Index<<"\t";  // 输出上升的下标
            flag=1;
        }
        if(UpTrendArr[Index] <= 15)flag=0;
    }
    cout<<endl;
    cout<<"BurrsTrend\n";
    for(int Index = 0; Index < (fm_w-fm_f3)/fm_s; Index++){  // 从第二个元素开始判断
        if(BurrsArr[Index] > 0 ){
            cout<<Index<<"\t";
        }
    }
    cout<<endl;
    delete FlitedArr;           //？delete[]
    FlitedArr=nullptr;
    delete UpTrendArr;          //？delete[]
    UpTrendArr=nullptr;
    return 0;
}