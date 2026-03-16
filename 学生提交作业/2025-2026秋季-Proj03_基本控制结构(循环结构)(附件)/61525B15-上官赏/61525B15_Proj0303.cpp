//输入非正整数数据进行比较
//话说用vector我可以用<algorithm>里的std::min_elment直接找到最小值吧
#include <iostream>
#include <vector>//vector容器
#include <limits>

using namespace std;

int main() {
	vector<int> Num;		//数组初始化
	//下面是输入环节
	while (true) {
		cout << "请输入一个非正整数，使用1来停止输入(除一外非正数会自动忽略!): ";
		int temp{ 0 };
		if (cin >> temp) {//这里是输入正确状态
			if (temp > 0)
			{
				if (temp == 1) break;//输入大于零且为1时 跳出输入循环
				else
				{
					continue;//否则重来
				}
			}
			else {//输入小于等于0时,将temp输入进数组
				Num.push_back(temp);
				cout << "你输入了: " << temp << endl;
			}
		}
		else {//这里是输入非法数据时
			cin.clear();
			// 明确指定模板参数
			cin.ignore(numeric_limits<streamsize>::max(), '\n');
			cout << "输入错误！请重新输入整数。" << endl;
		}
	}
	//下面是初级判断环节(输入数<=2)
	if (Num.size() <= 2)
	{
		if (Num.size() == 1)//输入1个时
		{
			cout << "输入非正数个数为: 1" << endl;
			cout << "最小值为: " << Num[0] << endl;
		}
		else//输入两个或0个时
		{
			if (Num.size() == 0) cout << "输入非正数个数为: 0" << endl;//输入0个
			else {//输入2个
				cout << "输入非正数个数为: 2" << endl;
				if (Num[0] == Num[1])	cout << "最小值为: " << Num[0];//相等时
				else//不等时比较再输出
				{
					if (Num[0] < Num[1])	cout << "最小值为: " << Num[0] << endl << "第二小为: " << Num[1] << endl;
					else					cout << "最小值为: " << Num[1] << endl << "第二小为: " << Num[0] << endl;
				}
			}
		}
	}
	//下面开始正式判断(输入数>=3)
	else
	{
		int min1{ 0 }, min2{ 0 }, num, size;
		//循环准备
		size = Num.size() - 1;//这里的size是Num内最大索引值(i max)，不是Num元素量
		min1 = Num[0];
		min2 = Num[1];
		//开始循环比较
		for (int i = 0; i <= size; i++) {//开始检查
			num = Num[i];//取下一个数num
			if (num < min1) {//如果num比最小值小,将其赋给最小值,同时min1原本值赋给第二小
				min2 = min1;
				min1 = num;
			}
			else {//如果num大于最小值
				if (num <= min2) {//num比第二小小或等,把num赋给第二小
					min2 = num;
				}
			}
		}
		cout << "输入非正数个数为: " << size + 1 << endl;//输出结果,size+1变为元素量
		cout << "最小值为: " << min1 << endl << "第二小为: " << min2 << endl;
	}//end if
	return 0;
}