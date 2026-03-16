#include <iostream>
#include <fstream>
#include <string>

/*
函数 caesarEncryptChar
	功能：对字符进行相应加密处理
	参数：
		text 字符
		key 密钥
	返回值：加密后的字符
*/
char caesarEncryptChar(char text, int key);

/*
函数 CaesarEncrypt
	功能：对字符串进行第一步加密
	参数：
		plaintext 存储明文的字符串
		keys 存储凯撒密码密钥的数组
		keyNum 凯撒密码密钥个数
	返回值：凯撒加密的结果
*/
std::string CaesarEncrypt(const std::string plaintext, const int keys[], int keyNum);

/*
函数 TransEncrypt
	功能：对字符串进行第二步加密
	参数：
		caesartext 第一步加密得到的字符串
	返回值：ASCII 转换加密得到的结果
*/
std::string TransEncrypt(const std::string caesartext);

int main()
{
	// 1. 读取文件 plaintext.in，存储在 plaintext 字符串中
	std::ifstream ifile("plaintext.in");

	if (!ifile) {
		std::cout << "文件 plaintext.in 读取失败" << std::endl;
		return 1;
	}

	std::string plaintext;

	while (std::getline(ifile, plaintext))
	{
		// 2. 对字符串进行加密
		const int key[] = { 5, 9, 8, -4, 3, 2 };
		const int KEYNUM = 6;
		std::string step1Text = CaesarEncrypt(plaintext, key, KEYNUM);
		std::string step2Text = TransEncrypt(plaintext);

		// 3. 将加密字符串在控制台输出并保存到 ciphertext.out
		std::ofstream ofile("ciphertext.out");
		std::cout << step2Text << std::endl;
		ofile << step2Text;
	}

	return 0;
}

char caesarEncryptChar(char text, int key)
{
	// 大写字母
	if (text >= 'A' && text <= 'Z') 
	{
		if (key < 0) {
			int offset = (text - 'A' + key) % 26;
			if (offset < 0) offset += 26; 
			return 'A' + offset;
		}
		else
			return 'A' + (text - 'A' + key) % 26;
	}
	// 小写字母
	else if (text >= 'a' && text <= 'z')
	{
		if (key < 0) {
			int offset = (text - 'a' + key) % 26;
			if (offset < 0) offset += 26;
			return 'a' + offset;
		}
		else
			return 'a' + (text - 'a' + key) % 26;
	}
	// 数字
	else if (text >= '0' && text <= '9')
	{
		if (key < 0) {
			int offset = (text - '0' + key) % 10;
			if (offset < 0) offset += 10;
			return '0' + offset;
		}
		else
			return '0' + (text - '0' + key) % 10;
	}
	// 其余字符
	else return text;
}

std::string CaesarEncrypt(const std::string plaintext, const int keys[], int keyNum)
{
	std::string result;
	for (int i = 0; i < plaintext.length(); i++)
	{
		char text = plaintext[i];
		int currentkey = keys[i % keyNum];

		// 针对相应的字符进行加密操作
		result.push_back(caesarEncryptChar(text, currentkey));
	}
	return result;
}

std::string TransEncrypt(const std::string caesartext)
{
	std::string result;
	for (int i = 0; i < caesartext.length(); i++)
	{
		unsigned char text = caesartext[i];
		if ((text >= '0' && text <= '9') || (text >= 'A' && text <= 'Z') || (text >= 'a' && text <= 'z'))
		{
			// 将ASCII码转换为3位字符串
			int asciiValue = static_cast<int>(text);

			// 百位
			int hundred = asciiValue / 100;
			result.push_back(hundred + '0');

			// 十位
			int ten = (asciiValue % 100) / 10;
			result.push_back(ten + '0');

			// 个位
			int one = asciiValue % 10;
			result.push_back(one + '0');
		}
		else
			result.push_back(text);
	}

	return result;
}