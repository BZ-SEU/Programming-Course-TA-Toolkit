//字符串明文两重加密及测试

#include<iostream>      
#include<cctype>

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
	// Your Code
	//循环加密,遇到'\0'停止
	int i = 0;
	for (int j = 0; psourtext[i] != '\0'; i++, j++) {
		int ascII = static_cast<int>(psourtext[i]) + key[j];
		//对ascII进行边界控制
		if (isdigit(psourtext[i])) {//是数字
			if (ascII > '9') {//超过9
				ascII = '0' + (ascII - '0') % 10;//取余防止超出太多
			}
		}
		else {
			if (isupper(psourtext[i])) {//是大写字母
				if (ascII > 'Z') {
					ascII = 'A' + (ascII - 'A') % ('Z' - 'A' + 1);
				}
			}
			else {//是小写
				if (ascII > 'z') {
					ascII = 'a' + (ascII - 'a') % ('z' - 'a' + 1);
				}
			}
		}
		pdestext[i] = static_cast<char>(ascII);
		if (j + 1 == keynum) {//密钥越界重来
			j = -1;
		}
	}
	//添加\0
	pdestext[i] = '\0';
}

/**
 * @brief              实现ASCII码转换加密算法
 * @param psourtext    待加密字符串
 * @param pdestest     密文字符串
**/
void TransEncrypt(char* pdestext, const char* psourtext)
{
	// Your Code
	//循环读取每个待加密字符,进行加密
	int i = 0;
	for (; psourtext[i] != '\0'; i++) {
		//获取ascII码并加工
		int ascnum = static_cast<int>(psourtext[i]);
		//获取每一位数
		for (int j = 2, temp = ascnum; j >= 0; j--) {
			pdestext[i * 3 + j] = static_cast<char>((temp % 10)%static_cast<int>('0') + static_cast<int>('0'));
			temp /= 10;
		}
	}
	pdestext[i * 3] = '\0';
}

int main()
{
	const int code[] = { 5, 9, 8, 4, 3, 2 };		//凯撒加密密钥数组
	const char msg[] = "ABuio1987";					//明文字符串

	// Your Code
	//先凯撒加密
	//创建动态数组
	char* pdestext1 = nullptr;//凯撒密文
	pdestext1 = new char[sizeof(msg)];		//? pdestext1 = new char[strlen(msg)+1]{};  更好
	if (!pdestext1) {
		cout << "内存申请失败!";
		exit(1);
	}
	CaesarEncrypt(pdestext1, msg, code, sizeof(code) / sizeof(code[0]));

	//再ascII码加密
	char* pdestext2 = nullptr;//ascII密文
	pdestext2 = new char[sizeof(msg) * 3];	//？ 同上
	if (!pdestext2) {
		cout << "内存申请失败!";
		exit(1);
	}
	TransEncrypt(pdestext2, pdestext1);

	//输出
	cout << "Plaintext: " << msg << endl;
	cout << "Step1 Ciphertext: " << pdestext1 << endl;
	cout << "Step2 Ciphertext: " << pdestext2 << endl;

	//回收动态数组
	delete[] pdestext1, pdestext2;
	return 0;
}

/*
简答题：两重加密的密文动态数组内存空间大小是如何确定的？
答:
	对于第一步的凯撒密码,其加密过程并不会改变char元素的个数,按输入大小创建即可
	对于第二步的ascII码加密,所有输入字符都会被转换为三位数字,乘三即可

*/