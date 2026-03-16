//卷积？！我？！(指着自己)
//#define SIG_ANALASIS
//如果要进行信号分析就去除上面的注释

#include <iostream>
#include <ctime>



/**
*@brief 将卷积后的新特征存储在动态数组中，并将该数组的首地址作为函数的返回值
*
* @param fs 原始特征信号再内存空间中存放的首地址
* @param fit 卷积核存放的首地址
* @param fm_w 原始特征信号长度
* @param fm_f 卷积核长度
* @param fm_s 卷积步长
* @return double* 卷积后的新特征数组首地址
*/
double* conv(double* fs, double* fit, int fm_w, int fm_f, int fm_s);

/*
* @brief 用rand函数生成原始特征featuresig数据,取值范围[1,20]
*
* @param featuresig 储存数据的数组
* @param w			生成数据数量
*/
void gengerate_sig(double* featuresig, int w);

/*
* @brief 打印输出卷积核，特征信号，卷积后的特征值
*
* @param filter			卷积核
* @param featuresig		特征信号
* @param newFeatureSig	卷积后的特征值
* @param w				生成数据数量
* @param filter_w		卷积核长度
*/
void print(double* filter, double* featuresig, double* newFeatureSig, int w, int filter_w);

int main() {
	//信号分析模式
#ifdef SIG_ANALASIS
	//设计？！(写炸了,凑了我整整1个多小时啊)
	const int step = 2;//步长为1
	const int step2 = 1;
	const int ANAw = 27;
	const int ANAfilter_w = 3;
	//下面是信号和滤波
	double ANAfeaturesig[ANAw] = { 1,1,12,14,12,10,6,20,7,5,3,2,1,1,10,14,13,12,12,12,9,7,17,1,1,1,0 };
	double ANAfilter_rise[ANAfilter_w] = { -1,0,1 };//rise管上升
	double ANAfilter_spike[ANAfilter_w] = { 1,-1,1 };//spike管毛刺
	double* ANANewFeatureSig_rise = nullptr;//都初始化为空
	double* ANANewFeatureSig_spike = nullptr;
	//进行两次卷积
	ANANewFeatureSig_rise = conv(ANAfeaturesig, ANAfilter_rise, ANAw, ANAfilter_w, step);
	ANANewFeatureSig_spike = conv(ANAfeaturesig, ANAfilter_spike, ANAw, ANAfilter_w, step2);

	const double UP = 9;
	const double SPIKE = 19;
	//检测上升
	for (int i = 0; ANANewFeatureSig_rise[i] != INT_MAX; i++) {
		if (ANANewFeatureSig_rise[i] >= UP) {
			std::cout << "在 " << i * step + 1 << " 位置,检测到[上升]信号" << std::endl;
		}
	}
	//检测毛刺
	for (int i = 0; ANANewFeatureSig_spike[i] != INT_MAX; i++) {
		if (ANANewFeatureSig_spike[i] >= SPIKE) {
			std::cout << "在 " << i * step2 + 1 << " 位置,检测到[毛刺]信号" << std::endl;
		}
	}

	//清理内存
	delete[] ANANewFeatureSig_rise;
	delete[] ANANewFeatureSig_spike;
	return 0;//默认认为检测信号就不运行测试功能了
#endif
	//正常模式(测试例)
	const int w = 20;//原始特征信号长度
	const int filter_w = 4;//卷积核长度
	double filter[filter_w] = { -2.5,0,1,1.5 };//卷积核
	double featuresig[w]; //= { 2,8,15,1,10,5,19,19,3,5,6,6,2,8,2,12,16,3,8,17 };//原始特征信号
	//生成特征信号(如果不是信号分析模式
	//可选(srand随机化
	srand(static_cast<unsigned int>(time(nullptr)));
	gengerate_sig(featuresig, w);
	//卷积操作:
	double* newFeatureSig = nullptr;
	newFeatureSig = conv(featuresig, filter, w, filter_w, 2);
	//输出
	print(filter, featuresig, newFeatureSig, w, filter_w);

	delete[] newFeatureSig;//这里注意不能重复清理,会出现悬浮指针
	return 0;
}


double* conv(double* fs, double* fit, int fm_w, int fm_f, int fm_s)
{
	//先创建存放结果的动态数组
	double* resultSig = nullptr;
	int w1 = (fm_w - fm_f) / fm_s + 1;//这是新特征的长度
	resultSig = new double[w1 + 1];//额外加一个元素,后面赋值成INT_MAX,作为结束标志(方便输出),就像char的'\0'

	if (!resultSig) {//异常处理
		std::cout << "内存申请异常!";
		exit(1);
	}
	resultSig[w1] = INT_MAX;

	//进行卷积
	for (int left = 0, sigCount = 0; sigCount < w1; left += fm_s, sigCount++) {//卷积核最左端从0开始
		double res = 0;
		for (int i = 0; i < fm_f; i++) {//卷积计算
			res += fs[left + i] * fit[i];
		}
		resultSig[sigCount] = res;
	}
	return resultSig;
}

void gengerate_sig(double* featuresig, int w)
{
	for (int i = 0; i < w; i++) {
		featuresig[i] = rand() % 20 + 1;
	}
}

void print(double* filter, double* featuresig, double* newFeatureSig, int w, int filter_w)
{
	using std::cout;
	using std::endl;
	cout << "卷积核: " << endl;
	for (int i = 0; i < filter_w; i++) {
		cout << filter[i] << "\t";
	}
	cout << endl;
	cout << "特征信号: " << endl;
	for (int j = 0; j < w; j++) {
		cout << featuresig[j] << "\t";
		if (j != 0 && !((j + 1) % 10)) {//输出满10换行
			cout << endl;
		}
	}
	cout << "卷积后的特征值: " << endl;
	for (int k = 0; k < w; k++) {
		//由于懒得找newFeatureSig数组多大,直接上这个判断,到了头直接break
		if (newFeatureSig[k] == INT_MAX) {
			break;
		}
		//正常输出
		cout << newFeatureSig[k] << "\t";
		if (k != 0 && !((k + 1) % 10)) {//输出满10换行
			cout << endl;
		}
	}
}
