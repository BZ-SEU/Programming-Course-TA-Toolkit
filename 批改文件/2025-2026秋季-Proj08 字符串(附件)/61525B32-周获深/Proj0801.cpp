#include<iostream>
#define _CRT_SECURE_NO_WARNINGS
#include<cstring>
#include<fstream>
using namespace std;
int main(){
    int T;
    ifstream fin("strdata.in");
    ofstream fout("StrSortRes_cstr.out");
    fin>>T;
    while(T--){
        char str1[25],str2[25],str3[25];
        fin>>str1>>str2>>str3;
        fout<<"原始字符串："<<str1<<"  "<<str2<<"  "<<str3<<endl;
        int len1=strlen(str1);
        int len2=strlen(str2);
        int len3=strlen(str3);
        //3个字符串排序
        char* arr[3]={str1,str2,str3};
        for(int i=0;i<2;i++){
            for(int j=0;j<2-i;j++){
                if(strcmp(arr[j],arr[j+1])>0){
                    char* temp=arr[j];
                    arr[j]=arr[j+1];
                    arr[j+1]=temp;
                }
            }
        }
        fout<<"排序后字符串：";
        fout<<arr[0]<<"  "<<arr[1]<<"  "<<arr[2]<<endl<<endl;
        //cout << arr[0] << "  " << arr[1] << "  " << arr[2] << endl << endl;
    } 
    return 0;
}