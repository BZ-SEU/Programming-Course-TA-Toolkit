//inc
#include <iostream>
#include <fstream>
#include <cstring>
//sort
bool Compare(char* str1,char* str2){
    if(strlen(str1)>strlen(str2)){
        return 1;
    }
    else if(strlen(str1)<strlen(str2)){
        return 0;
    }
    else{
        for(int i=0;str1[i]!='\0'&&str2[i]!='\0';i++){
            if(str1[i]>str2[i]){
                return 1;
            }
            else if(str1[i]<str2[i]){
                return 0;
            }
        }
        return 0;
    }
}
void sort(char* str1,char* str2,char * str3,char *& strMax,char *& strMid,char *& strMin){
    if (Compare(str1,str2)){
        if(Compare(str2,str3)){
            strMax=str1;
            strMid=str2;
            strMin=str3;
        }
        else{
            strMax=str1;
            strMid=str3;
            strMin=str2;
        }
    }
    else{
        if(Compare(str1,str3)){
            strMax=str2;
            strMid=str1;
            strMin=str3;
        }
        else{
            strMax=str2;
            strMid=str3;
            strMin=str1;
        }
    }
    return;
}
int main(){
    std::ifstream infile("strdata.in");
    std::ofstream outfile("StrSortRes_cstr.out");
    if(!infile.is_open()||!outfile.is_open()){
        std::cout<<"open file error"<<std::endl;
        return 1;
    }
    char * strMax;
    char * strMid;
    char * strMin;
    char str1[100];
    char str2[100];
    char str3[100];
    int n=0;
    infile>>n;
    for(int i=0;i<n;i++){
        infile>>str1>>str2>>str3;
        sort(str1,str2,str3,strMax,strMid,strMin);
        outfile<<strMin<<" ";
        outfile<<strMid<<" ";
        outfile<<strMax<<std::endl;
    }
    return 0;
}