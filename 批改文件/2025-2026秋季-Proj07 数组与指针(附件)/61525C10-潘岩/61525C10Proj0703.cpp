// 志愿者选拔

#include<iostream>
#include<fstream>
#include<iomanip>
using namespace std;
// 选手信息struct定义
struct person {
	int no;         // 报名号
	int score;      // 笔试成绩
	//重载运算符演示
	//bool operator<(const person& n) const {
	//	if (score != n.score) return score > n.score; // 第一关键字降序
	//	else return no > n.no; // 第二关键字降序
	//}
};
void myswap(person* parr, int a, int b)
{
	int no_temp, score_temp;		//! 可“整体赋值，交换”：person temp=arr[a]; arr[a] = arr[b]; arr[b]=temp;
	no_temp = parr[a].no;
	score_temp = parr[a].score;
	parr[a].no = parr[b].no;
	parr[a].score = parr[b].score;
	parr[b].no = no_temp;
	parr[b].score = score_temp;
}
int part(person* parr, int left, int right) //拆分，保证左边都小于pivid而右边都大于pivid
{
	int i = left, j = right;
	person pivid;
	pivid.score = parr[left].score;
	pivid.no = parr[left].no;
	while (i < j)
	{
		while (i < j && (parr[j].score < pivid.score || (parr[j].score == pivid.score && parr[j].no < pivid.no))) j--; //此处很麻烦，可以重载运算符
		if (i < j) myswap(parr, i++, j);
		while (i < j && (parr[i].score > pivid.score || (parr[i].score == pivid.score && parr[i].no > pivid.no))) i++;
		if (i < j) myswap(parr, i, j--);
	}
	return i;
}
void quicksort(person* parr, int left, int right) //降序排序
{
	int mid;
	if (left < right) 
	{
		mid = part(parr, left, right);
		quicksort(parr, left, mid - 1);
		quicksort(parr, mid + 1, right);
	}
}

/**
* @brief        输出一组选手信息
* @param parr   选手信息数组首地址
* @param len    待输出信息个数
*/
void print(person* parr, int len)
{
	// Your Code
	for (int i = 0; i < len; i++)
	{
		cout << parr[i].no << " " << parr[i].score << endl;
	}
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
int scoreline(person* parr, int n, int m, int& interviewnum)
{
	// Your Code
	quicksort(parr, 0, n - 1);
	int num = int(m * 1.0 * 1.5);
	int score = parr[num - 1].score;
	interviewnum = num;
	int i = num;
	while (parr[i].score == score) {  //确定人数
		i++;
		interviewnum++;
	}
	return score;
}



int main()
{
	// 读文件，创建动态数组存储报名者信息
	int n, m;
	ifstream ifile;
	ifile.open("volunteer3.in");
	ifile >> n >> m;
	if (!ifile) {
		cout << "File reading error!";
		return 1;
	}
	//cin >> n >> m;
	person* parr = new person[n];
	for (int i = 0; i < n; i++)
	{
		ifile >> parr[i].no >> parr[i].score;
		//cin >> parr[i].no >> parr[i].score;
	}
	// 输出所有报名选手原始信息数据
	cout << "Applicants：" << endl;
	print(parr, n);

	cout << "-------------------------------------------------" << endl;
	// 确定面试分数线、人数、面试人员名单
	int num = 0;
	int ans = scoreline(parr, n, m, num);
	cout << ans << " " << num << endl;
	for (int i = 0; i < num; i++)			//？ 可直接调用print函数
	{
		cout << parr[i].no << "  " << parr[i].score << endl;
	}
	// 其它所需代码
	delete[] parr;
	ifile.close();
	return 0;
}