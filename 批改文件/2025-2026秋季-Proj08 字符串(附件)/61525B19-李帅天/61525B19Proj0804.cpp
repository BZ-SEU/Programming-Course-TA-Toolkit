//字符串明文两重加密及测试
#include<iostream>      
#include<string>
#include<fstream>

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
	pdestext = psourtext;                                                 //首先将密文初始化为明文的内容
	int i{ 0 };
	for (int j = 0; j < psourtext.length(); j++) {                        //进入循环，对每个明文进行第一重加密
		int move = key[i];                                                //move为凯撒密码中位移的长度
		if (move >= 0) {                                                  //move>0的情况，分大小写字母和数字考虑
			if (pdestext[j] >= 'A' && pdestext[j] <= 'Z') {
				pdestext[j] = 'A' + (pdestext[j] - 'A' + move) % 26;      //这里(pdestext[j] - 'A'）为明文字符相对于A的位置偏移，再加上move就是加密后的偏移，偏移加上‘A’就是加密后的字符；
			}															  //（%26）是为了实现当超出范围时从头循环计数；以下同理
			else if (pdestext[j] >= 'a' && pdestext[j] <= 'z') {
				pdestext[j] = 'a' + (pdestext[j] - 'a' + move) % 26;
			}
			else if (pdestext[j] >= '0' && pdestext[j] <= '9') {
				pdestext[j] = '0' + (pdestext[j] - '0' + move) % 10;
			}
			else continue;                                                //空格或符号的情况，不进行加密，保持原字符，且不占用“密钥”；
		}
		if (move < 0) {                                                   //move<0的情况，同样分大小写字母和数字考虑
			if (pdestext[j] >= 'A' && pdestext[j] <= 'Z') {
				pdestext[j] = 'Z' - ('Z' - pdestext[j] - move) % 26;
			}
			else if (pdestext[j] >= 'a' && pdestext[j] <= 'z') {
				pdestext[j] = 'z' - ('z' - pdestext[j] - move) % 26;
			}
			else if (pdestext[j] >= '0' && pdestext[j] <= '9') {
				pdestext[j] = '9' - ('9' - pdestext[j] - move) % 10;
			}
			else continue;
		}
		i = (i + 1) % keynum;                                             //i依次循环重复使用
	}
}

/**
 * @brief              实现ASCII码转换加密算法
 * @param psourtext    待加密字符串
 * @param pdestest     密文字符串
**/
void TransEncrypt(string& pdestext, string psourtext)
{
	pdestext.clear();                                                      //先清空pdestext字符串，在函数中直接利用string的+添加元素
	for (int i = 0; i < psourtext.length(); i++) {                         //进入循环，对每个明文进行第二重加密
		int ascii = static_cast<unsigned char>(psourtext[i]);              //每个字符对应的ascii码
		if (ascii >= 32 && ascii <= 47) {                                  //空格或符号的情况，不进行加密，保持原字符
			pdestext += psourtext[i];
		}
		else {
			int hud = ascii / 100, ten = (ascii % 100) / 10, one = ascii % 10;//字母或数字的情况，依次添加该字符ascii码的个位、十位、百位
			pdestext += ('0' + hud);
			pdestext += ('0' + ten);
			pdestext += ('0' + one);
		}
	}
}

int main()
{
	const int code[] = { 5, 9, 8, -4, 3, 2 };		//凯撒加密密钥数组
	ifstream ifile("plaintext.in");                 //打开文件
	while (!ifile) {
		cout << "File open error!";
		return 1;
	}
	ofstream ofile("ciphertext.out");
	string msg;                        //明文
	getline(ifile, msg);               //通过getline读取一行文本，作为明文（msg）
	while (!msg.empty()) {             //循环，直到没有文本
		string mid;                    //第一重加密后的字符串
		string pdestext;               //第二重加密后的字符串（密文）
		cout << "Plaintext: " << msg << endl;
		ofile << "Plaintext: " << msg << endl;
		CaesarEncrypt(mid, msg, code, sizeof(code) / sizeof(int));//第一重加密
		cout << "Step1 Ciphertext: " << mid << endl;
		ofile << "Step1 Ciphertext: " << mid << endl;
		TransEncrypt(pdestext, mid);                              //第二重加密
		cout << "Step2 Ciphertext: " << pdestext << endl;
		ofile << "Step2 Ciphertext: " << pdestext << endl;
		cout << '\n';
		ofile << '\n';
		getline(ifile, msg);           //读取下一行文本
	}
	ofile.close();
	return 0;
}