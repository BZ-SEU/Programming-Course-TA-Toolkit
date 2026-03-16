#include<iostream>
using namespace std;
const int size0 = 5;
enum class ORDER_TYPE { ASC, DES, UNORDER, EQUAL };
ORDER_TYPE order(int arr[], int size);
int main() {
	int arr[size0] = { 0 }, i = 0;
	cout << "Please input " << size0 << " integers:" << endl;
	while (i < size0)
		cin >> arr[i++];
	ORDER_TYPE result = order(arr, size0);
	switch (result) {
	case ORDER_TYPE::EQUAL:
		cout << " 相等";
		break;
	case ORDER_TYPE::ASC:
		cout << " 升序";
		break;
	case ORDER_TYPE::DES:
		cout << " 降序";
		break;
	case ORDER_TYPE::UNORDER:
		cout << " 无序";
		break;
	}
	return 0;
}
ORDER_TYPE order(int arr[], int size) 
{
	if (size <= 1) return ORDER_TYPE::EQUAL;

	bool isAscending = true;
	bool isDescending = true;

	for (int i = 0; i < size - 1; i++) {
		if (arr[i] < arr[i + 1]) {
			isDescending = false;
		}
		if (arr[i] > arr[i + 1]) {
			isAscending = false;
		}
	}
	if (isAscending && isDescending) 
		return ORDER_TYPE::EQUAL;    
	else if (isAscending) 
		return ORDER_TYPE::ASC;     
	else if (isDescending) 
		return ORDER_TYPE::DES;      
	else 
		return ORDER_TYPE::UNORDER;  
}
//问题总结：
//1.全局变量不要用到一半又用常数代替
//2.数组越界
//3.函数有返回值但未使用，混淆了返回值为void的函数中内部有cout的情况
//4.enum class 不能直接用cout 输出
//5.case后面要加break
//6.原来的order函数不能对无序做出正确判断，新的方法由deepseek给出
//如果函数直接返回字符串，好像更简单