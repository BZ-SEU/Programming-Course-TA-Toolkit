#include<iostream>
#include<fstream>
using namespace std;

//获取字符长度
int mystrlen(char* arr) {
	int i = 0;
	while (arr[i] != '\0') {
		i++;
	}
	return i;
}

//把arr2复制给arr1，arr1应该不小于arr2
void mystrcopy(char* arr1, const char* arr2) {
	int i = 0;
	while (arr2[i] != '\0') {
		arr1[i] = arr2[i];
		i++;
	}
	arr1[i] = '\0';
}

//交换长度不一样的arr，把小的放在前面
void exchange(char* arr1, char* arr2) {
	int len1 = mystrlen(arr1);
	int len2 = mystrlen(arr2);
	char temp[21];
	mystrcopy(temp, arr1);
	if (len1 > len2) {
		int i = 0;
		while (arr2[i] != '\0') {
			arr1[i] = arr2[i];
			i++;
		}
		arr1[i] = '\0';
		int j = 0;
		while (temp[j] != '\0') {
			arr2[j] = temp[j];
			j++;
		}
		arr2[j] = '\0';
	}
}

//两组arr长度相同，从小到大排序
void small(char* arr1, char* arr2) {
	int i = 0;
	if (arr1[i] == arr2[i] && arr1[i] != '\0' && arr2[i] != '\0') {
		i++;
	}
	else {
		if (arr1[i] > arr2[i]) {
			int count = 0;
			while (arr1[count] != '\0') {
				count++;
			}
			char* arr3 = new char[count+1];
			mystrcopy(arr3, arr1);
			mystrcopy(arr1, arr2);
			mystrcopy(arr2, arr3);
			delete[]arr3;
		}
	}
}

//三组进行排序
void Sort(char* arr1, char* arr2, char* arr3) {
	exchange(arr1, arr2);
	exchange(arr2, arr3);
	exchange(arr1, arr2);
}


int main() {
	//读文件
	ifstream fin("D:\\C++作业\\Project08\\Proj08-assets\\strdata.in");
	if (!fin.is_open()) {
		cout << "错误：无法打开文件！请检查路径是否正确。" << endl;
		return 1;
	}
	//获取行数
	int line;
	fin >> line;
	char arr1[21], arr2[21], arr3[21];

	for (int i = 0; i < line; i++) {
		//读取字符
		fin >> arr1 >> arr2 >> arr3;
		char origin1[21], origin2[21], origin3[21];
		mystrcopy(origin1, arr1);
		mystrcopy(origin2, arr2);
		mystrcopy(origin3, arr3);
		
		//获取长度
		int len1 = mystrlen(arr1);
		int len2 = mystrlen(arr2);
		int len3 = mystrlen(arr3);

		//处理字符长度一样的情况
		if (len1 == len2) {
			small(origin1, origin2);
		}
		if (len2 == len3) {
			small(origin2, origin3);
		}
		if (len1 == len3) {
			small(origin1, origin3);
		}
		//排序
		Sort(origin1, origin2, origin3);
		cout << origin1 << "  " << origin2 << "  " << origin3 << endl;
	}
	fin.close();


	return 0;
}