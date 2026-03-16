//对一个输入的正整数，统计拆分后各数字的出现频度，重新拼接为没有重复数字的最大数
#include<iostream>
//自定义函数 split：从低到高拆分正整数 num，统计各数字频数存储在数组 freq 中
//自定义函数 maxnum：组合生成没有重复数字的最大数
void split(int num, int freq[]);
void maxnum(int num, int freq[]);
using namespace std;
int main() {
	int num, freq[10] = { 0 };
	
	//输入检查，要求为正整数
	cout << "请输入一个大于0的正整数，位数不限：" << endl;
	cin >> num;
	if (num <= 0) {
		cout << "请输入正数，而非0或负数：" << endl;
		cin >> num;
	}
	
	split(num, freq);

	cout << "频度统计结果：" << endl;
	cout << "数字" << '\t' << "频数" << endl;
	for (int i = 0; i < 10; i++)
		if (freq[i] != 0)
			cout << i << '\t' << freq[i] << endl;

	maxnum(num, freq);
	return 0;
}

void split(int num, int freq[])
{
	while (num > 0) {
		int digit = num % 10;
		freq[digit]++;
		num /= 10;
	}
}
void maxnum(int num, int freq[])
{
	cout << "组合后的最大数为： ";
	for (int i = 9; i >= 0; i--) {
		if (freq[i] != 0)
			cout << i;
	}
}
//问题总结:
//sizeof(num)的错误使用：sizeof(num) 返回的是int类型占用的字节数，不是数字的位数
//函数调用语法错误：调用函数时直接传递数组名，不需要加[]
//统计逻辑复杂且有误：原代码使用了两层循环，但可以直接统计每个数字的出现次数
//设计思路：
//1.split函数：从低位到高位拆分正整数，同时将各个数字的频数存储在数组freq中
//2.maxnum函数：从大到小输出原正整数中频数不为0的数，根据freq数组不需要排序
//3.在主函数中完善输入提示与输出说明