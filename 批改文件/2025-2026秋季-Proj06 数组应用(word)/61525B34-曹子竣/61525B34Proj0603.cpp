//后期PS：我写的好tm痛苦啊啊啊啊啊啊啊啊啊啊啊啊啊啊啊啊啊啊啊啊
#include<iostream>
#include<cstdlib>
#include<ctime>
#include<cmath>
using namespace std;
//随机数误差
double rhd(double a, double b) {
	return a + rand() * 1.0 / RAND_MAX * (b - a);
}
//生成信号序列公式：s(n)=sin(n/50)+0.1*rand
double s(int n) {
	return sin(n / 50.0) + 0.1 * rhd(-1, 1);
}
//注意到那个均值在滤波里用得上，先写均值函数
//求平均数
// arr是数组，len是长度
//返回值是平均数
double Mean(double arr[], int len) {
	double sum = 0;
	for (int i = 0; i < len; i++) {
		sum += arr[i];
	}
	return sum / len;
}
//信号生成和滤波
// 把信号序列滤波处理
// arr1是信号序列，arr2是滤波后的序列
//得到滤波后的序列
void CreateData(double arr1[], double arr2[]){
		for (int i = 0; i < 5; i++) {
			arr1[i] = s(0);
		}
		arr2[0] = Mean(arr1, 5);
		for (int n = 1; n < 100; n++) {
			arr1[n + 4] = s(n);
			arr2[n] = Mean(&arr1[n], 5);//咋还非得加个&，我真没招了
		}
	}
//方差和标准差
// arr3是数组，len是长度
//返回值是方差和标准差
double Variance(double arr3[], int len) {
	double sum = 0;
	for(int i = 0; i < len; i++) {
		sum += (arr3[i] - Mean(arr3, len)) * (arr3[i] - Mean(arr3, len));
	}
	return sum /( len-1);
}
double StdDeviation(double arr4[], int len) {
	return sqrt(Variance(arr4, len));
}
int main() {
	cout << "我要毁灭世界！！！！！！！！" << endl;
	cout << "接招吧！半径二十米的动感滤波！！！"<<endl;
	srand((unsigned int)time(0));
	double arr1[104], arr2[100];
	CreateData(arr1, arr2);
	for (int i = 0; i < 100; i++) {
		cout << arr2[i] << endl;
	}
	cout << "请输入起始点和长度" << endl;
	int start, length;
	cin >>start, length;
	cout << "均值为：" << Mean(&arr2[start], length) << endl;
	cout << "方差为：" << Variance(&arr2[start], length) << endl;
	cout << "标准差为：" << StdDeviation(&arr2[start], length) << endl;
	cout << "我是贝利亚！！！！！" << endl;
	cout << "世界将会在我的脚下颤抖！！！！！！！！" << endl;
	cout << "桀桀桀桀桀桀桀桀桀桀桀桀桀桀" << endl;

}