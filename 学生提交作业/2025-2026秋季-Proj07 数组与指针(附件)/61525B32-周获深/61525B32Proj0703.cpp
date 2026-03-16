// 志愿者选拔

#include <iostream>

// 选手信息struct定义
struct person
{
    int no;    // 报名号
    int score; // 笔试成绩
};
/**
 * @brief        输出一组选手信息
 * @param parr   选手信息数组首地址
 * @param len    待输出信息个数
 */
void print(person *parr, int len)
{
    // Your Code
    for (int i = 0; i < len; ++i)
    {
        std::cout << parr[i].no << " " << parr[i].score << std::endl;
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
int sorceline(person *parr, int n, int m, int &interviewnum);

// 根据你的设计，可增加自定义函数
// Your Code
#include <fstream>
using namespace std;
void dcal(person *parr, int l, int r);
int main()
{
    // 读文件，创建动态数组存储报名者信息
    ifstream infile("volunteer5.in");
    if (!infile)
    {
        cerr << "无法打开文件!" << endl;
        return 1;
    }
    int n, m;
    infile >> n >> m;
    m=m*1.5;
    person *parr = new person[(int)1.5*n];
    if (!parr)
    {
        cerr << "内存不够!" << endl;
        return 1;
    }
    for (int i = 0; i < n; i++)
    {
        infile >> parr[i].no >> parr[i].score;
    }
    infile.close();
    // 输出所有报名选手原始信息数据
    cout << "Applicants:\n";
    print(parr, n);

    // 确定面试分数线、人数、面试人员名单
    int interviewnum = 0;
    sorceline(parr, n, m, interviewnum);
    // 其它所需代码
    cout << "------------------------------------\n";
    cout << parr[interviewnum - 1].score << "   " << interviewnum << endl;
    print(parr, interviewnum);
    delete[] parr;
    return 0;
}
int sorceline(person *parr, int n, int m, int &interviewnum)
{
    // Your Code
    // cout << "666";
    dcal(parr, 0, n - 1);
    while (interviewnum < n && parr[interviewnum].score >= parr[m-1].score)
    {
        //cout<<parr[interviewnum].score<<" "<<parr[m-1].score<<endl;
        interviewnum++;
    }
    return 1;
}
void dcal(person *parr, int l, int r)
{
    if (l >= r)
        return;
    if (l + 1 == r)
    {
        if (parr[l].score < parr[r].score)
        {
            person temp = parr[l];
            parr[l] = parr[r];
            parr[r] = temp;
        }
        else if (parr[l].score == parr[r].score)
        {
            if (parr[l].no > parr[r].no)
            {
                person temp = parr[l];
                parr[l] = parr[r];
                parr[r] = temp;
            }
        }
        // cout << "666";
        return;
    }
    int i = l, j = r, mid = (l + r) / 2;
    dcal(parr, l, mid);
    dcal(parr, mid + 1, r);
    person *temp = new person[r - l + 1];
    int idx = 0, p1 = l, p2 = mid + 1;
    while (p1 <= mid && p2 <= r)
    {
        if (parr[p1].score > parr[p2].score)
        {
            temp[idx++] = parr[p1++];
        }
        else if (parr[p1].score == parr[p2].score)
        {
            if (parr[p1].no < parr[p2].no)
            {
                temp[idx++] = parr[p1++];
            }
            else
            {
                temp[idx++] = parr[p2++];
            }
        }
        else
        {
            temp[idx++] = parr[p2++];
        }
    }
    while (p1 <= mid)
    {
        temp[idx++] = parr[p1++];
    }
    while (p2 <= r)
    {
        temp[idx++] = parr[p2++];
    }
    for (int i = 0; i < r - l + 1; ++i)
    {
        parr[l + i] = temp[i];
    }
    delete[] temp;
    return;
}
// 我了个双关键字排序呀