//string实现字符串明文两重加密及测试

#include<iostream>      
#include<string> 
#include<fstream> 
using namespace std;

/**
 * @brief            判断单个字符是否为空格、标点符号等
 * @param s 		 单个字符
**/
bool is_punct(char s)
{
	bool is_punct = false;
	const string punct("\n ,!.");
	for (int i = 0; i < punct.length(); i++)
		if (s == punct[i])
			is_punct = true;
	return is_punct;
}


/**
 * @brief            实现凯撒密码加密算法
 * @param psourtext 	待加密字符串
 * @param key           加密密钥
 * @param keynum        密钥个数

**/
string CaesarEncrypt(const string psourtext, const int* key, int keynum)
{
	string pdestext;//密文字符串
	int ps_length = psourtext.length();
	int key_index=0;
	for (int i = 0; i < ps_length; i++)
	{
		//空格、标点符号等其它字符不进行加密，保持原字符，且不占用“密钥”
		if (is_punct(psourtext[i])) {
			pdestext += psourtext[i];
			continue;
		}

		int j = key_index % keynum;//密钥 key[j]
		key_index++; //单独使用密钥索引，使得密钥不被标点符号等占用
		int temp= psourtext[i] + key[j];//密文字符串=明文+密钥

		//越界处理
		//1.小写字母
		if (psourtext[i] >= 'a' && psourtext[i] <= 'z')
		{
			if (temp > 'z')
				temp -= 26;
			else if (temp < 'a')
				temp += 26;
		}
		//2.大写字母
		else if (psourtext[i] >= 'A' && psourtext[i] <= 'Z')
		{
			if (temp > 'Z')
				temp -= 26;
			else if (temp < 'A')
				temp += 26;
		}
		//3.数字
		else if (psourtext[i] >= '0' && psourtext[i] <= '9')
		{
			if (temp > '9')
				temp -= 10;
			else if (temp < '0')
				temp += 10;
		}
		pdestext += static_cast<char>(temp);
		//当转换进行到“Happy”的y时，如果temp是char型变量，temp ='y' (121) + 9 = 130 > 127 发生溢出
		//所以将char的类型改为int，并在此处进行强制类型转化
	}
	return pdestext;
}

/**
 * @brief              实现ASCII码转换加密算法
 * @param psourtext    待加密字符串
**/
string TransEncrypt(const string psourtext)
{
	string pdestext;
	int ps_length = psourtext.length();
	for (int i = 0; i < ps_length; i++)
	{
		if (is_punct(psourtext[i])) {
			pdestext += psourtext[i];
			continue;
		}
		string temp;
		int askii = psourtext[i];
		temp += (askii / 100) + '0';
		temp += (askii % 100) / 10 + '0';
		temp += askii % 10 + '0';
		pdestext += temp;
	}
	return pdestext;
}

int main()
{
	ifstream ifile("E:\\Users\\27671\\OneDrive\\文档\\A C++_Code\\61525F07Proj08\\Proj08-assets\\plaintext.in");
	if (!ifile) {
		cout << "文件打开失败！";
		return 1;
	}
	ofstream ofile("E:\\Users\\27671\\OneDrive\\文档\\A C++_Code\\61525F07Proj08\\Proj08-assets\\ciphertext.out");
	const int code[] = { 5, 9, 8, -4, 3, 2 };		//凯撒加密密钥数组
	int keynum = sizeof(code) / sizeof(int);
	string msg1, msg2, msg3;					//明文字符串
	string ciphertext1, ciphertext2;
	//逐行读取明文数据
	getline(ifile, msg1);
	getline(ifile, msg2);
	getline(ifile, msg3);
	const string msg = msg1 + "\n" + msg2 + "\n" + msg3;

	ciphertext1 = CaesarEncrypt(msg, code, keynum);
	ciphertext2 = TransEncrypt(ciphertext1);
	cout << "凯撒加密的结果为：" << endl << ciphertext1 << endl;
	cout << '\n' << "ASCII转换加密的结果为：" << endl << ciphertext2 << endl;
	ofile << "凯撒加密的结果为：" << endl << ciphertext1 << endl;
	ofile << '\n' << "ASCII转换加密的结果为：" << endl << ciphertext2 << endl;

	ifile.close();
	ofile.close();
	return 0;
}
