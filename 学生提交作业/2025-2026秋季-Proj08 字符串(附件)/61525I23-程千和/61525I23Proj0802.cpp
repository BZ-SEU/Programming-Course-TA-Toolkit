//字符串明文两重加密及测试

#include<iostream>
#include<cstring>
using namespace std;

/**
 * @brief            实现凯撒密码加密算法
 * @param psourtext  待加密字符串
 * @param key        加密密钥
 * @param keynum     密钥个数
 * @param pdestext   密文字符串
**/
void CaesarEncrypt(char* pdestext, const char* psourtext, const int* key, int keynum)
{
	int j=0;
	for(int i = 0;i<strlen(psourtext);i++){
		if(psourtext[i]<='9'&&psourtext[i]>='0'){
			pdestext[i]='0'+(psourtext[i]-'0'+key[j])%10;
		}
		else if(psourtext[i]<='z'&&psourtext[i]>='a'){
			pdestext[i]='a'+(psourtext[i]-'a'+key[j])%26;
		}
		else if(psourtext[i]<='Z'&&psourtext[i]>='A'){
			pdestext[i]='A'+(psourtext[i]-'A'+key[j])%26;
		}
		else{
			pdestext[i]=psourtext[i];
		}
		j=(j+1)%keynum;
	}
	pdestext[strlen(psourtext)]='\0';
	return;
}

/**
 * @brief              实现ASCII码转换加密算法
 * @param psourtext    待加密字符串
 * @param pdestest     密文字符串
**/
void TransEncrypt(char* pdestext, const char* psourtext)
{
	int code=0;
	for(int i =0;i<strlen(psourtext);i++){
		code=(int)psourtext[i];
		pdestext[i*3+2]='0'+code%10;
		code=code/10;
		pdestext[i*3+1]='0'+code%10;
		code=code/10;
		pdestext[i*3]='0'+code%10;
	}
	pdestext[strlen(psourtext)*3]='\0';
	return;

}

int main()
{	
	const int code[] = { 5, 9, 8, 4, 3, 2 };		//凯撒加密密钥数组
	const char msg[] = "ABuio1987";					//明文字符串
	
	// Your Code
	using namespace std;
	cout<<"plainin:"<<msg<<endl;
	char * code2 = new char[strlen(msg)+1];
	CaesarEncrypt(code2,msg,code,sizeof code/ sizeof (int));
	cout<<"step1:"<<code2<<endl;
	char * code3 = new char[strlen(msg)*3+1];
	TransEncrypt(code3,code2);
	cout<<"step2:"<<code3<<endl;

	delete[] code2;
	delete[] code3;

	return 0;
}

/*
简答题：两重加密的密文动态数组内存空间大小是如何确定的？
答：
count the lenth of msg and add 1 for \\0
and sep 2 needs trible.

*/
