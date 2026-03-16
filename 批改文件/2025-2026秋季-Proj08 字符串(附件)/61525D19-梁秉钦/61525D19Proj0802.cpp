#include<iostream>
using namespace std;

//获取字符串长度
int mystrlen(const char* arr1) {
	int i = 0;
	while (arr1[i] != '\0') {
		i++;
	}
	return i;
}

//arr1代表密文，arr2代表key,length代表arr2长度
void CaesarEncrypt(char* arr1, const int arr2[], int length) {
	int count = 0;

	while (arr1[count] != '\0') {
		count++;
	}

	for (int i = 0; i < count; i++) {
		//处理大写字母
		if (arr1[i] >= 65 && arr1[i] <= 90) {
			int temp = arr1[i] - 'A';
			int j = i % length;
			arr1[i] = 'A' + (temp + arr2[j]) % 26;
		}
		//处理小写字母
		if (arr1[i] >= 97 && arr1[i] <= 122) {
			int temp = arr1[i] - 'a';
			int j = i % length;
			arr1[i] = 'a' + (temp + arr2[j]) % 26;
		}
		//处理0到9
		if (arr1[i] >= 48 && arr1[i] <= 57) {
			int temp = arr1[i] - '0';
			int j = i % length;
			arr1[i] = '0' + (temp + arr2[j]) % 10;
		}
	}
}

//ASCII转换，arr2表示最终结果
void TransEncrypt(char* arr1, char* arr2) {
	int length = mystrlen(arr1);
	int j = 0;
	for (int i = 0; i < length; i++) {
		if (arr1[i] < 100) {
			int temp = arr1[i];
			arr2[j] = '0';
			arr2[j + 1] = temp;
			j += 2;
		}
		else {
			int temp = arr1[i];
			arr2[j] = temp;
			j++;
		}
	}
	arr2[j] = '\0';
}


int main() {
	//获取相关参数
	const int code[] = { 5, 9, 8, 4, 3, 2 };		//凯撒加密密钥数组
	const char* msg = "ABuio1987";
	int space = mystrlen(msg);//获取密文的长度
	int length = sizeof(code) / sizeof(int);//获取密码的长度

	char* initial = new char[space + 1];
	for (int i = 0; i < space; i++) {
		initial[i] = msg[i];
	}
	initial[space] = '\0';

	cout << "Plaintext:" << initial << endl;
	CaesarEncrypt(initial, code, length);
	cout << "Step1 Ciphertext:" << initial << endl;

	char* arr2 = new char[2 * space + 1];
	TransEncrypt(initial, arr2);
	int* arr3 = new int[2 * space + 1];
	int count = 0;
	int	j = 0;
	while (arr2[j] != '\0') {
		if (arr2[j] == '0') {
			arr3[count] = 0;
			count++;
		}
		else {
			arr3[count] = int(arr2[j]);
			count++;
		}
		j++;
	}
	cout << "Step2 Ciphertext:";
	for (int i = 0; i < count; i++) {
		cout << arr3[i];
	}

	delete[]initial;
	delete[]arr2;
	delete[]arr3;
	return 0;
}
//第一重加密的密文大小与原文一致，第二重加密的大小<=2*length;
