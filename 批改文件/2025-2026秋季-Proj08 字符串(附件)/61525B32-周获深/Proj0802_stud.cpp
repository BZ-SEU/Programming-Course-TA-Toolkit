//�ַ����������ؼ��ܼ�����

#include<iostream>      
#include<cstring>
using namespace std;

/**
 * @brief            ʵ�ֿ�����������㷨
 * @param psourtext  �������ַ���
 * @param key        ������Կ
 * @param keynum     ��Կ����
 * @param pdestext   �����ַ���
**/
void CaesarEncrypt(char* pdestext, const char* psourtext, const int* key, int keynum)
{
	// Your Code
	for (int i = 0; i < strlen(psourtext); i++){
		pdestext[i] = psourtext[i] + key[i%keynum];
		if(psourtext[i]<='z'&&psourtext[i]>='a'){
			if(pdestext[i]>'z'){
				pdestext[i]-=26;
			}
		}
		else if(psourtext[i]<='Z'&&psourtext[i]>='A'){
			if(pdestext[i]>'Z'){
				pdestext[i]-=26;
			}
		}
		else if(psourtext[i]<='9'&&psourtext[i]>='0'){
			if(pdestext[i]>'9'){
				pdestext[i]-=10;
			}
		}
	}
	pdestext[keynum] = '\0';			//？  下标错
}

/**
 * @brief              ʵ��ASCII��ת�������㷨
 * @param psourtext    �������ַ���
 * @param pdestest     �����ַ���
**/
void TransEncrypt(char* pdestext, const char* psourtext)
{
	// Your Code
	int i = 0,cnt=0;
	while (psourtext[i] != '\0'){
		int num=(int)psourtext[i];
		if(num<10){
			pdestext[cnt++]='0';
		}
		if(num<100){
			pdestext[cnt++]='0';
		}
		char *temp = new char[4];
		int j = 0;
		while(num){
			temp[j++]=num%10+'0';
			num /= 10;
		}
		for(int k=j-1;k>=0;k--){
			pdestext[cnt++]=temp[k];
		}
		delete[] temp;
		i++;
	}
	pdestext[cnt] = '\0';
}

int main()
{	
	const int code[] = { 5, 9, 8, 4, 3, 2 };		//����������Կ����
	const char msg[] = "ABuio1987";					//�����ַ���
	char *resmsg = new char[10];
	// Your Code
	CaesarEncrypt(resmsg, msg, code, 6);
	cout<<"Plaintext: "<<msg<<endl;
	cout<<"Step1 Ciphertext: "<<resmsg<<endl;
	char *fresmsg = new char[28];
	TransEncrypt(fresmsg, resmsg);
	cout<<"Step2 Ciphertext: "<<fresmsg<<endl;
	cout<<endl;
	delete[] resmsg;
	delete[] fresmsg;

	return 0;
}

/*
����⣺���ؼ��ܵ����Ķ�̬�����ڴ�ռ��С�����ȷ���ģ�
��


*/
