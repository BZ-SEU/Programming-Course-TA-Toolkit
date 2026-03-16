#include<iostream>
using namespace std;
enum class ORDER_TYPE { ASC, DESC, UNORDERED, EQUAL };
ORDER_TYPE order(int arr[], int size) {
	bool isEqual = true;
	//≈–∂œœ‡µ»
	for (int i = 1; i < size; i++)
	{
		if (arr[i] != arr[0]) {
			isEqual = false;
			break;
		}
	}
	if (isEqual) return ORDER_TYPE::EQUAL;

	bool isASC = true; //…˝–Ú
	for (int i = 1; i < size; i++)
	{
		if (arr[i] < arr[i - 1]) {
			isASC = false;
			break;
		}
	}
	if (isASC) return ORDER_TYPE::ASC;

	bool isDESC = true; //Ωµ–Ú
	for (int i = 1; i < size; i++)
	{
		if (arr[i] > arr[i - 1]) {
			isDESC = false;
			break;
		}
	}
	if (isDESC) return ORDER_TYPE::DESC;

	return ORDER_TYPE::UNORDERED;
}

int main()
{
	int arr[5];
	for (int i = 0; i < 5; i++)
	{
		cin >> arr[i];
	}
	for (int i = 0; i < 5; i++)
	{
		cout << arr[i] << " ";
	}
	cout << ":" << " ";
	ORDER_TYPE ans = order(arr, 5);
	switch (ans)
	{
		case ORDER_TYPE::EQUAL:
			cout << "œ‡µ»" << endl;
			break;
		case ORDER_TYPE::ASC:
			cout << "…˝–Ú" << endl;
			break;
		case ORDER_TYPE::DESC:
			cout << "Ωµ–Ú" << endl;
			break;
		case ORDER_TYPE::UNORDERED:
			cout << "Œﬁ–Ú" << endl;
			break;
	}
	return 0;
}