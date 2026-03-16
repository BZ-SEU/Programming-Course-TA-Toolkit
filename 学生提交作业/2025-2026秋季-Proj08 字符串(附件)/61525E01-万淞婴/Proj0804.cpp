#define _CRT_SEVURE_NO_WARNINGS
#include<iostream>
#include<string>
#include<fstream>

using namespace std;

char single(char c, int key) {
	if (c >= 'A' && c <= 'Z') {
		c = 'A' + (c - 'A' + key + 26) % 26;
	}
	else if (c >= 'a' && c <= 'z') {
		c = 'a' + (c - 'a' + key + 26) % 26;
	}
	else if (c >= '0' && c <= '9') {
		c = '0' + (c - '0' + key + 10) % 10;
	}
	return c;
}
string chartoasc(char c) {
	string asc;
	int i = static_cast<int>(c);
	if (c >= 'A' && c <= 'Z' || c >= 'a' && c <= 'z' || c >= '0' && c <= '9') {
		if (i < 10) {
			asc += '0';
			asc += '0';
			asc += (i + '0');
		}
		else if (i < 100) {
			asc += '0';
			asc += ((i / 10) + '0');
			asc += ((i % 10) + '0');
		}
		else {
			asc += ((i / 100) + '0');
			asc += (((i - i / 100 * 100 - i % 10) / 10) + '0');
			asc += ((i % 10) + '0');
		}
	}
	else {
		asc += c;
	}
	return asc;
}
string CaesarEncrypt(const string line, const int* key, int keynum) {
	string temp = line;
	for (int i = 0; i < keynum; i++) {
		string line1;
		for (char c : temp) {
			line1 += single(c, key[i]);
		}
		temp = line1;
	}
	return temp;
}
string Turnasc(string result) {
	string uresult;
	for (char c : result) {
		uresult += chartoasc(c);
	}
	return uresult;
}

int main() {
	ifstream ifile;
	ifile.open("plaintext.in");
	if (!ifile) {
		cout << "file open error!\n";
		return 1;
	}
	ofstream ofile;
	ofile.open("ciphertext.out");
	string line;
	const int key[] = { 5, 9, 8, -4, 3, 2 };
	int keynum = sizeof(key) / sizeof(key[0]);
	while (getline(ifile, line)) {
		string result = CaesarEncrypt(line, key, keynum);
		string uresult = Turnasc(result);
		cout << line << endl;
		cout << uresult << endl;
		ofile << uresult << endl;
	}
	ifile.close();
	ofile.close();
	return 0;
}
//题目意思应该是每一行用同一个key加密，然后用key2,key3直到结束再转asc码；进入下一行
//是这样吗（没看懂