#include <iostream>

//对灯进行控制
void Ctrllamp(bool*& lamp, int lampnum, int people);

int main() {
	int people = 0, lampNum = 0;
	//输入检查
	while (true) {
		std::cout << "请输入灯数和人数: ";
		std::cin >> lampNum >> people;
		if (lampNum >= 1 && people >= 1) {
			break;
		}
		else {
			std::cout << "异常输入!";
		}
	}
	//调用ctrllamp
	bool* lamp = nullptr;
	Ctrllamp(lamp, lampNum, people);
	//输出
	for (int i = 0; i < lampNum; i++) {
		if (lamp[i]) {//如果开着
			std::cout << i + 1 << '\t';
		}
	}

	delete[] lamp;//收回空间
	return 0;
}

void Ctrllamp(bool*& lamp, int lampnum, int people)
{
	lamp = new bool[lampnum] {false};//申请大小为lampnum的bool数组,第一个人全关了(这里不用std::fill,因为0不就是false嘛)
	if (!lamp) {//异常处理
		std::cout << "内存申请异常!";
		exit(1);
	}
	//正式处理
	for (int i = 2; i <= people; i++) {//从第二个人开始对灯进行处理
		for (int k = 1; i * k - 1 < lampnum; k++) {//这里用循环,对k*i项进行处理
			if (!lamp[k * i - 1]) {//如果是关着的
				lamp[k * i - 1] = true;//打开
			}
			else {//如果是开着的
				lamp[k * i - 1] = false;//关掉
			}
		}
	}
}
