#include<iostream>
using namespace std;
void Ctrllamp(int k, int arr[],int n);
int main()
{
	int n = 0, k = 0;
	cout << "请输入灯的总数n与参加游戏的人的总数k：";
	cin >> n >> k;
	if(n<=0||k<=0)
	{
		cout << "输入错误" << endl;
	}
	else
	{
		int* arr = new int[n]();
		for (int i = 0;i < n;i++)
			arr[i] = 1;
		Ctrllamp(k, arr, n);
		for(int i=0;i<n;i++)
		{
			if (arr[i] == 1)
				cout << (i + 1);
		}
		delete[]arr;
		return 0;
	}
}
void Ctrllamp(int k, int arr[],int n)
{
	for(int i=1;i<=k;i++)
	{
		for(int j=0;j<n;j++)
		{
			if ((j+1) % i == 0)
				arr[j] *= (-1);
		}
	}
}
