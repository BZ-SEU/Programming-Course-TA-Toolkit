#include <iostream>
using namespace std;

/*
	@brief 将卷积后的新特征存储在动态数组中，并将该数组首地址作为函数的返回值

	@param fs	原始特征信号在内存空间中存放的首地址
	@param flt	卷积核存放的首地址
	@param fm_w	原始特征信号长度
	@param fm_f 卷积核长度
	@param fm_s 卷积步长
	
	@return double * 卷积后的新特征数组的首地址
*/
double* conv(double *fs, double *flt, int fm_w, int fm_f, int fm_s);

/*
	@brief 对 double 数组进行制表输出，一行 10 个

	@param arr	需输出的数组
	@param len	数组长度
*/
void print(double* arr, int len);

int main()
{
	// 主函数第一部分：测试卷积函数的正常功能 
	cout << "---------------------------------主函数功能1：卷积函数测试---------------------------------" << endl;
	// 定义卷积核、原始特征信号长度，原始特征信号
	double filter[] = { -2.5, 0, 1, 1.5 };
	int filter_len = sizeof(filter) / sizeof(double);
	const int w = 20;

	double* featuresig = new double[w];

	for (int i = 0; i < w; i++) featuresig[i] = rand() % 20 + 1;

	// 输出卷积核
	cout << "卷积核:" << endl;
	print(filter, filter_len);
	
	// 输出特征信号
	cout << "特征信号" << endl;
	print(featuresig, w);

	// 计算卷积后的数组
	int step = (w - filter_len) / 2 + 1;
	double* res = conv(featuresig, filter, w, filter_len, 2);

	// 输出卷积后的特征值
	cout << "卷积后的特征值" << endl;
	print(res, step);

	delete[] featuresig;
	delete[] res;

	//--------------------------------------------------------------------------------------------------------
	// 主函数第二部分：信号分析案例
	cout << "\n\n\n---------------------------------主函数功能2：信号分析案例---------------------------------" << endl;
	double signal[] = { 1,1,12,14,12,10,6,20,7,5,3,2,1,1,10,14,13,12,12,12,9,7,17,1,1,1,0 };
	int signal_len = sizeof(signal) / sizeof(double);

	// 特征信号输出
	cout << "特征信号：" << endl;
	print(signal, signal_len);

	// 1. 判断上升信号
	double rise[] = {-1, 0, 1};
	int rise_len = sizeof(rise) / sizeof(double);
	
	int rise_step = signal_len - rise_len + 1;
	double* rise_flt = conv(signal, rise, signal_len, rise_len, 1);

	int is_rise = 12;

	for (int i = 0; i < rise_step; i++)
		if (rise_flt[i] > is_rise)
			cout << "在 " << i << " 位置，检测到 [上升] 信号" << endl;
	

	// 2. 判断毛刺信号
	double spike[] = {-1, 1, -1};
	int spike_len = sizeof(spike) / sizeof(double);

	int spike_step = signal_len - spike_len + 1;
	double* spike_flt = conv(signal, spike, signal_len, spike_len, 1);

	int is_spike = 0;
	
	for (int i = 0; i < spike_step; i++)
		if (spike_flt[i] > is_spike)
			cout << "在 " << i << " 位置，检测到 [尖刺] 信号" << endl;


	delete[] rise_flt;
	delete[] spike_flt;

	return 0;
}

double* conv(double* fs, double* flt, int fm_w, int fm_f, int fm_s)
{
	int step = (fm_w - fm_f) / fm_s + 1;
	if (step <= 0) return nullptr;

	double* res = new double[step];
	for (int i = 0; i < step; i++) res[i] = 0;
	
	int start = 0;
	for (int index = 0; index < step; index++, start += fm_s)
		for (int j = 0; j < fm_f; j++) 
			res[index] += fs[start + j] * flt[j];

	return res;
}

void print(double* arr, int len)
{
	for (int i = 0; i < len; i++)
	{
		cout << arr[i] << '\t';
		if ((i + 1) % 10 == 0) cout << endl;
	}
	cout << endl;
}