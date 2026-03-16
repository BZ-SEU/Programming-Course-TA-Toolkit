#define _CRT_SECURE_NO_WARNINGS
//实现C风格字符串排序
#include <iostream>
#include <fstream>
#include <cstring>

//str比较函数,判断str1是否比str2大
//规则:由小到大, 先按字符串长度, 长度长的字符串较大; 长度相同时按常规字符串比较规则
bool strcompare(const char* str1, const char* str2) {
	size_t str1_len = strlen(str1);
	size_t str2_len = strlen(str2);
	if (str1_len == str2_len) {//长度不同时,比较字符串
		return strcmp(str1, str2) > 0;
	}
	else {//长度不同,比较长度
		return str1_len > str2_len;
	}
}

//str交换函数(采用字符串拷贝
void strswap(char* str1, char* str2) {
	char temp[21];
	//交换拷贝
	strcpy(temp,str1);
	strcpy(str1,str2);
	strcpy(str2,temp);
}


//str排序函数,从小到大排序
void sort(char* str1, char* str2, char* str3) {
	if (strcompare(str1, str2)) {
		strswap(str1, str2);
	}
	if (strcompare(str1, str3)) {
		strswap(str1, str3);
	}
	if (strcompare(str2, str3)) {
		strswap(str2, str3);
	}
}



int main() {
	using std::cout, std::cin, std::endl;
	//文件读取输出初始化
	std::fstream strdata, strout;//data是输入,out是输出
	strdata.open("strdata.in",std::ios::in);
	strout.open("StrSortRes_cstr.out", std::ios::out);
	//异常判断
	if (!strdata || !strout) {
		cout << "文件打开失败!";
		return 1;
	}
	//循环读取文件内容,依次判断
	int n = 0;
	strdata >> n;
	for (int i = 0; i < n; i++) {
		//由于字符串长度不超过20,数组开21(多一位存\0)
		char str1[21], str2[21], str3[21];
		strdata >> str1 >> str2 >> str3;//读取字符串
		cout << "输入字符串: " << endl;
		cout << str1 << '\t' << str2 << '\t' << str3 << endl;
		//调用函数sort进行排序
		sort(str1, str2, str3);
		//输出
		cout << "排序后字符串: " << endl;
		cout << str1 << '\t' << str2 << '\t' << str3 << endl;
		strout << str1 << '\t' << str2 << '\t' << str3 << endl;
	}

	//关闭文件
	strdata.close();
	strout.close();
	return 0;
}