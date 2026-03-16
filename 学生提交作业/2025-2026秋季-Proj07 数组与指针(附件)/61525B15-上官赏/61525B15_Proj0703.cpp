// 志愿者选拔

#include <iostream>
#include <fstream>


// 选手信息struct定义
struct person {
	int no;         // 报名号
	int score;      // 笔试成绩
};


/**
* @brief        输出一组选手信息
* @param parr   选手信息数组首地址
* @param len    待输出信息个数
*/
void print(person *parr, int len)
{
	// Your Code

	for (int i = 0; i < len; i++) {
		std::cout << parr[i].no << "\t" << parr[i].score << std::endl;
	}

}

/**
* @brief        对parr数组的成绩进行降序排序
* @param parr   选手信息数组首地址
* @param n		排序的选手数量
*/
void mySortFunc(person*& parr, int n) {
	//这里按老师要求,使用不同的排序算法
	//欸！我有个主意--不如给选择排序和插入排序来个超级拼接
	for (int i = 0; i < n; i++) {
		for (int j = 0; j < n; j++) {
			if (parr[i].score > parr[j].score) {//这里把大于号改成小于号就是升序
				//下面做的就是一个swap(parr[i],parr[j])
				person temp = parr[j];
				parr[j] = parr[i];
				parr[i] = temp;
			}
		}
	}
	//实际上就是从第二次循环开始,每次循环把sorted外的大数插进sorted里面,然后剩下的sorted整体右移一格(第一次循环是选择排序)
	//我知道效率不高(但是好玩
}


/**
* @brief        确定面试分数线、面试人数及面试任意面单
* @param parr   报名选手信息动态数组首地址
* @param n      报名选手总数
* @param m      计划录取志愿者人数
* @param interviewnum   面试人数
* @return       分数线，
                parr数组前interviewnum个i元素为参加面试人员信息，且按面试成绩降序排列
*/
int sorceline(person *parr, int n, int m, int& interviewnum)
{
	// Your Code
	int rank = static_cast<int>(m * 1.5);//这是确定面试分数线的选手排名
	//如果排序好了,就不要再重新排一遍(防止打乱原本的顺序
	bool is_sorted = true;
	for (int i = 1; i < n; i++) {
		if (parr[i].score > parr[i-1].score) {
			is_sorted = false;
			break;
		}
	}
	if (!is_sorted) {
		mySortFunc(parr, n);//对数组进行排序
	}
	//下面进行判断
	if (rank >= n) {//录取数量大于选手数量时
		interviewnum = n;
		return parr[n - 1].score;
	}
	int determin_score = parr[rank - 1].score;//这是确定面试分数线的选手分数
	//特殊情况:同分
	for (int i = rank; i < n; i++) {//用循环判断后面有多少名同分的选手
		if (parr[i].score == determin_score) {
			rank++;//排名+1
		}
	}
	interviewnum = rank;//前rank个元素都满足面试条件
	return determin_score;//返回分数线
}

// 根据你的设计，可增加自定义函数
// Your Code



int main()
{
	// 读文件，创建动态数组存储报名者信息
	std::fstream input;
	input.open("volunteer.in");
	if (!input.is_open()) {
		std::cout << "文件打开失败!";
		return 1;
	}
	int n, m;//n是选手数量,m是录取人数
	input >> n >> m;
	//动态数组
	person* parr = nullptr;
	parr = new person[n];
	if (!parr) {//异常处理
		std::cout << "内存申请异常!";
		exit(1);
	}
	for (int i = 0; i < n; i++) {
		int k, s;
		input >> k >> s;
		parr[i].no = k;
		parr[i].score = s;
	}

	// 输出所有报名选手原始信息数据
	std::cout << "Applicants: " << std::endl;
	print(parr, n);

	// 确定面试分数线、人数、面试人员名单
	int interview_num = 0;//面试人员下标
	int score = sorceline(parr, n, m, interview_num);//分数线

	//输出面试信息
	std::cout << "--------------------------" << std::endl;
	std::cout << score << '\t' << interview_num << std::endl;
	print(parr, interview_num);
	// 其它所需代码

	delete[] parr;
	input.close();
	return 0;
}
/*我是如何确定最后进入面试的选手的？
* 先看看原输入的数组是否有序，无序就排序；（防止打乱原本的报名顺序）
* 我是通过计算m*1.5,如果它>n,那么就全录取；否则就存储计算的名次为rank，查看其对应的成员分数score
* 再用循环,一个个向后看，如果后面很多人都为score，那么rank就不断++
* 直到最后一个人或者碰上一个分数更低的，这时候循环中断,将rank存入interviewnum
* 然后返回score
* 之后用主函数调用即可
*/