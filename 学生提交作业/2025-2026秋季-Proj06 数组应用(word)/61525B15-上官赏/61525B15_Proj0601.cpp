//判断有序性
#include <iostream>

enum ORDERTYPE
{
	UNORDER,//无序 0
	ASC,	//升序 1
	DES,	//降序 2
	EQUAL	//相等 3
};

ORDERTYPE check_order(int arr[], size_t size);

void arr_output(int arr[], size_t size);

int main() 
{
	//判断数量设置为const,更改仍可运行
	const size_t size = 5;
	int num[size];
	//输入
	//这里可以防止输入过少,过多直接忽略
	std::cout << "请输入" << size << "个数字: " << std::endl;
	for (int i = 0; i <= size - 1; i++) {
		std::cin >> num[i];
	}
	std::cout << std::endl;//清空缓存区
	ORDERTYPE res = check_order(num, size);
	switch (res) {
	case ASC: arr_output(num, size);
		std::cout << '\t' << ": " << "升序" << std::endl; break;
	case DES: arr_output(num, size);
		std::cout << '\t' << ": " << "降序" << std::endl; break;
	case UNORDER: arr_output(num, size);
		std::cout << '\t' << ": " << "无序" << std::endl; break;
	case EQUAL: arr_output(num, size);
		std::cout << '\t' << ": " << "相等" << std::endl; break;
	}
	return 0;
}

ORDERTYPE check_order(int arr[], size_t size)
{
	//实现顺序确认
	bool is_asc = true, is_dec = true, is_eql = true;
	//我就是不想走寻常路挨个查
	for (int i = 0; i <= size - 2; i++) {
		//升序
		if (arr[i] < arr[i + 1]) {
			is_dec = false;
		}
		//降序
		if (arr[i] > arr[i + 1]) {
			is_asc = false;
		}
		//相等
		if (arr[i] != arr[i + 1]) {
			is_eql = false;
		}
	}
	int type = 1 * is_asc + 2 * is_dec + 3 * is_eql;//是哪个就取哪个值(false=0,true=1),都不是就取0(单纯不想写if)
	if (is_dec && is_asc && is_eql) type = 3;//补丁:如果输入全相等,会出现三个都是true
	return ORDERTYPE(type);
}

void arr_output(int arr[], size_t size)
{
	for (int i = 0; i <= size - 1; i++) {
		std::cout << arr[i] << "  ";
	}
}
