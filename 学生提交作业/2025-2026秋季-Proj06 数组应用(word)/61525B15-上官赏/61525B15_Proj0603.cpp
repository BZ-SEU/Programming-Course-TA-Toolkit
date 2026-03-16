//扣-1生成SOS信号序列
#include <cmath>
#include <iostream>
#include <iomanip>

inline double rnd(double a, double b);

double Mean(double X[], size_t n);

double Variance(double X[], size_t N);

double StdDeviation(double X[], size_t n);

inline double SummonSignal(size_t n);

void CreateData(double Signal[],size_t max);

int main() {
	const size_t N = 100;
	double Signal[N];//生成的信号
	CreateData(Signal,N);//生成信号
	
	std::cout << "信号为: " << std::endl;
	for (int i = 0; i < N; i++) {//输出信号
		std::cout << std::left << std::setw(15) << Signal[i];
		if (!((i + 1) % 5) && i != 0) {//输出5个换一行
			std::cout << std::endl;
		}
	}
	std::cout << "方差为: " << std::endl;
	std::cout << Variance(Signal, N) << std::endl;
	std::cout << "标准差为: " << std::endl;
	std::cout << StdDeviation(Signal, N) << std::endl;
	return 0;
}

//这就是cpp的函数说明格式啊
/**
* @brief			在给定的项数内给一个数组填充生成的信号
* @param signal[]	信号将填入的数组
* @param max		生成项数	
**/
void CreateData(double Signal[],size_t max) {
	srand((unsigned int)time(nullptr));//随机化生成器,使得每次输出不同
	size_t n = 0;//s(n)里的n
	double unfilteredSignal[5];//未过滤的信号
	//产生100个过滤的信号序列(下标0~99)
	for (int i = 0; i < max; i++)
	{
		if(n==0){//n==0时生成5个数据
			for (int j = 0; j <= 4; j++) {
				unfilteredSignal[j] = SummonSignal(n);
			}
			Signal[i] = Mean(unfilteredSignal,4);
			continue;
		}
		//n>0
		//模仿插入排序,将新生成的移至开头,末尾丢掉
		for (int k = 4; k > 0; k--)
		{//数列每一项后移一位
			unfilteredSignal[k] = unfilteredSignal[k - 1];
		}
		unfilteredSignal[0] = SummonSignal(n);
		Signal[i] = Mean(unfilteredSignal, 4);
	}
}

/**
* @brief	采用rand函数，产生[a, b]间的随机实数
* @param a	随机数区间下限
* @param b	随机数区间上限
* @return	生成的随机数
**/
inline double rnd(double a, double b)
{
	//原理: a + (0~1随机实数)*(b-a)		(b>a)
	return a + rand() * 1.0 / RAND_MAX * (b - a);
}

/**
* @brief	 对X[]数组的前n+1项求均值(下标0~n)
* @param X	 输入的求和数组
* @param n	 求和下标(不是项数)
* @return	 均值
**/
double Mean(double X[], size_t n)
{
	double sigma = 0;
	for (int i = 0; i <= n; i++)
	{
		//求和
		sigma += X[i];
	}
	//均值
	return sigma / n;
}

/**
* @brief	 对X[]数组的前n项求方差(下标0~n-1)
* @param X	 输入的求和数组
* @param n	 求和项数
* @return	 均值
**/
double Variance(double X[], size_t N)
{
	double sigma = 0;
	double x_bar = Mean(X, N - 1);//这是平均值
	for (int i = 0; i < N; i++) {
		double temp = X[i] - x_bar;
		temp *= temp;
		sigma += temp;
	}
	return sigma / (N-1);
}


/**
* @brief	 对X[]数组的前n项求标准差(下标0~n-1)
* @param X	 输入的求和数组
* @param n	 求和项数
* @return	 均值
**/
double StdDeviation(double X[], size_t n)
{
	return sqrt(Variance(X,n));
}

/**
* @brief	 根据S(n)生成信号序列
* @param n	 n的取值
* @return	 生成数
**/
inline double SummonSignal(size_t n)
{
	return sin(n / 50.0) + 0.1 * rnd(-1, 1);
}
