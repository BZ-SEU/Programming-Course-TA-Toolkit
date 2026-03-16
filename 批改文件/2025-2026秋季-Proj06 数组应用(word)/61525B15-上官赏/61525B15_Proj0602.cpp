//超级拼接!
#include <iostream>
#include <string>

void split(int num, int freq[]);

int main() {
	int freq[10] = {};//初始化int数组(全为0),由于0~9总共10位,故设置10个空间
	//输入部分
	int num;
	while (true) {
		long long temp;//用longlong承受更大数量级
		std::cout << "请输入一个正整数,位数不限: ";
		std::cin >> temp;
		//输入检查
		if (temp <= 0)  std::cout << "请输入正数,而非0或负数: " << std::endl;
		else if (temp > INT_MAX) std::cout << "过大的正数!不支持!" << std::endl;
		else
		{
			num = static_cast<int>(temp);
			break;
		}
	}
	//转到函数处理
	split(num, freq);

	//输出
	std::cout << "频度统计结果: " << std::endl;
	//输出freq
	for (int i = 0; i <= 9; i++) {
		if (freq[i] == 0) continue;//出现次数为0项不输出
		std::cout << i << '\t' << freq[i] << std::endl;//输出
	}
	//输出最大数
	std::string max_num;
	for (int j = 9; j >= 0; j--) {
		if (freq[j] == 0) continue;//出现次数为0项不参与统计
		//思路:从大到小将索引不为零项依次输出即可
		max_num.append(std::to_string(j));
	}
	std::cout << "组合后的最大数为: " << max_num << std::endl;
	return 0;
}

//拆分并统计次数,储存在freq中
void split(int num, int freq[])
{
	//拆分
	//这里的思路:freq已经被初始置0,那么每一位索引代表其数字,数组元素代表出现次数
	int num_t = num;//对num_t进行操作
	for (int digit = 1; digit <= 10; digit++)//digit：数位,int_max的数位是10,故设计成10
	{
		if (num_t < 10) //小于10,直接在其索引上频次加一
		{
			freq[num_t] += 1;
			break;
		}
		int temp = num_t % 10;//获取最低位数字
		freq[temp] += 1;//索引+=1
		num_t /= 10;
	}
}
/*设计思路:

嘿嘿！今天我感觉灵感真多！
压根不要组合，也不用考虑什么重复不重复，最大不最大
主打的就是一个不走寻常路
我对于freq[]的设计就是初始全部置0,然后每一位索引对应0~9各位数字,出现就该位元素+1
所以在找出最大值方面我只要对 元素非0的索引进行处理,而索引天然有序
至于生成最大值?直接上空字符串啊！甚至不要考虑到底有几位，有几个数字出现过!
(也许可以考虑将字符串也转换成char数组,但是用std::string多方便啊)
*/
