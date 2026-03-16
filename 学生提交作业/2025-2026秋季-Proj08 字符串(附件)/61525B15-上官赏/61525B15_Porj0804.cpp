//基于std::string的加密plus版
#include <iostream>
#include <fstream>
#include <string>
#include <cctype>
#include <cstdlib>

//凯撒加密函数
void CaesarEncrypt(std::string line, std::string& res, const int* key, int keynum) {
	//循环依次读取string字符,进行加密
	size_t n = line.size();//字符数n
	for (int i = 0, j = 0; i < n; i++) {
		char tok = line[i];//当前字符
		//1.1如果不是字母/数字,跳过
		if (!isalnum(tok)) {
			res.push_back(tok);
			continue;
		}
		//1.2对于时字母/数字,分情况处理:
		int ascII = static_cast<int>(tok) + key[j];
		if (isdigit(tok)) {
			//1.2.1是数字:
			if (ascII > '9') {//1.2.1.1超过9
				ascII = '0' + (ascII - '0') % 10;//取余防止超出太多
			}
			else if (ascII < '0') {//1.2.1.2小于0
				ascII = '9' - ('0' - ascII - 1) % 10;
			}
		}
		else if (isupper(tok)) {
			//1.2.2是大写字符
			if (ascII > 'Z') {
				ascII = 'A' + (ascII - 'A') % ('Z' - 'A' + 1);
			}
			else if (ascII < 'A') {
				ascII = 'Z' - ('A' - ascII - 1) % ('Z' - 'A' + 1);
			}
		}
		else {
			//1.2.3是小写字符
			if (ascII > 'z') {
				ascII = 'a' + (ascII - 'a') % ('z' - 'a' + 1);
			}
			else if (ascII < 'a') {
				ascII = 'z' - ('a' - ascII - 1) % ('z' - 'a' + 1);
			}
		}
		tok = static_cast<char>(ascII);
		res.push_back(tok);
		//1.3密钥处理
		if (j + 1 == keynum) {//1.3.1密钥越界重来
			j = 0;
		}
		else j++;
	}

}
//ascII码加密
void TransEncrypt(std::string input, std::string& res) {
	size_t n = input.size();
	for (int i = 0; i < n; i++) {
		char tok = input[i];
		//如果不是字母/数字
		if (!isalnum(tok)) {
			res.push_back(tok);
			continue;
		}
		//是字母/数字:
		int ascII = static_cast<int>(tok);
		if (ascII < 100) {
			res.append("0" + std::to_string(ascII));
		}
		else {
			res.append(std::to_string(ascII));
		}
	}
}

int main() {
	//1.1密钥初始化
	const int key[] = { 5,9,8,-4,3,2 };
	//{ -3,-3,-3,-3,-3,-3 };
	//1.2文件读取初始化
	std::ifstream inputfile("plaintext.in");
	std::ofstream outputfile("ciphertext.out");
	//1.2.1异常处理
	if (!inputfile || !outputfile) {
		std::cout << "文件打开失败!";
		return 1;
	}
	//2.1循环一行一行读取,并加密
	std::string line;
	while (std::getline(inputfile, line)) {//读取到文件末尾时会自动退出循环
		std::string res, res2;//每一次加密的结果
		CaesarEncrypt(line, res, key, sizeof(key) / sizeof(key[0]));
		TransEncrypt(res, res2);
		res2 += '\n';//运算符重载拼接字符串太好用了

		//3.1输出
		outputfile << res2 << std::endl;
		std::cout << "行输入: " << line << std::endl;
		std::cout << "凯撒转换: " << res << std::endl;
		std::cout << "ASC转换: " << res2 << std::endl;
		outputfile << res2;
	}
	//4.1收尾
	outputfile.close();
	return 0;
}

/*设计思路:
	大部分在代码里用注释写了,但是这里还是讲一下
	我是采用循环一行一行读取,逐步加密,存储
	具体实现细节,凯撒就是分情况讨论,然后对于特殊符号! / ,等直接跳过
	ascII也是分情况讨论,不过采取字符串拼接方便首位加0
	没了
*/