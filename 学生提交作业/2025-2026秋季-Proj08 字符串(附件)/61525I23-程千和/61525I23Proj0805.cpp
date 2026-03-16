//字符串明文两重加密及测试
#include<fstream>
#include<iostream>
#include<cstring>
#include<string>
using namespace std;

/**
 * @brief            实现凯撒密码加密算法
 * @param psourtext  待加密字符串
 * @param key        加密密钥
 * @param keynum     密钥个数
 * @param pdestext   密文字符串
**/
void CaesarEncrypt(string& pdestext, string psourtext, const int* key, int keynum)
{
	int j=0;
	for(size_t i = 0;i<psourtext.length();i++){
		if(psourtext[i]<='9'&&psourtext[i]>='0'){
			//双重取余确保循环索引
			pdestext.push_back('0'+((psourtext[i]-'0'+key[j])%10+10)%10);
		}
		else if(psourtext[i]<='z'&&psourtext[i]>='a'){
			pdestext.push_back('a'+((psourtext[i]-'a'+key[j])%26+26)%26);
		}
		else if(psourtext[i]<='Z'&&psourtext[i]>='A'){
			pdestext.push_back('A'+((psourtext[i]-'A'+key[j])%26+26)%26);
		}
		else{
			pdestext.push_back(psourtext[i]);
		}
		//更新秘钥下标
		j=(j+1)%keynum;
	}
	return;
}

/**
 * @brief              实现ASCII码转换加密算法
 * @param psourtext    待加密字符串
 * @param pdestest     密文字符串
**/
void TransEncrypt(string& pdestext, string psourtext)
{
	int code=0;
	int digit1,digit2,digit3;
	for(size_t i =0;i<psourtext.length();i++){
		//只加密需要加密的内容
		if((psourtext[i]<='9'&&psourtext[i]>='0')||(psourtext[i]<='z'&&psourtext[i]>='a')||(psourtext[i]<='Z'&&psourtext[i]>='A')){
			//逐位计算
			code=(int)psourtext[i];
			digit3='0'+code%10;
			code=code/10;
			digit2='0'+code%10;
			code=code/10;
			digit1='0'+code%10;
			pdestext.push_back(digit1);
			pdestext.push_back(digit2);
			pdestext.push_back(digit3);
		}
		//其他的也要加进去
		else pdestext.push_back(psourtext[i]);
	}
	
	return;

}

int main()
{	
	
	// Your Code
	using namespace std;
	ifstream infile("plaintext.in");
	ofstream outfile("ciphertext.out");
	if(!infile.is_open()||!outfile.is_open()){
		cout<<"fail on opening file";
	}
	cout<<"coding start..."<<endl;
	string text1,text2,text3;
	const int key[] = { 5, 9, 8, -4, 3, 2 };
	//在读到末尾之前
	while(getline(infile,text1)){
		//两次加密
		CaesarEncrypt(text2,text1,key,sizeof key/ sizeof (int));
		TransEncrypt(text3,text2);
		outfile<<text3<<endl;
		//清理
		text1="";
		text2="";
		text3="";
	}
	cout<<"coding has been done.";

	return 0;
}


