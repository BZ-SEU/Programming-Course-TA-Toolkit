#include <iostream>
using namespace std;

// 使用enum class定义枚举类型
enum class ORDER_TYPE { ASC, DESC, UNORDERED, EQUAL };

// 判断有序性的函数
ORDER_TYPE order(int arr[], int size) {
    // 1. 判断是否所有元素相等
    bool isEqual = true;
    for (int i = 1; i < size; ++i) {
        if (arr[i] != arr[0]) {
            isEqual = false;
            break;
        }
    }
    if (isEqual) return ORDER_TYPE::EQUAL;

    // 2. 判断升序
    bool isAsc = true;
    for (int i = 0; i < size - 1; ++i) {
        if (arr[i] > arr[i + 1]) {
            isAsc = false;
            break;
        }
    }
    if (isAsc) return ORDER_TYPE::ASC;

    // 3. 判断降序
    bool isDesc = true;
    for (int i = 0; i < size - 1; ++i) {
        if (arr[i] < arr[i + 1]) {
            isDesc = false;
            break;
        }
    }
    if (isDesc) return ORDER_TYPE::DESC;

    // 4. 既非升序/降序/相等，则为无序
    return ORDER_TYPE::UNORDERED;
}

int main() {
    const int SIZE = 5;
    int arr[SIZE];

    // 输入5个整数
    cout << "请输入5个整数：";
    for (int i = 0; i < SIZE; ++i) {
        cin >> arr[i];
    }

    // 调用order函数判断有序性
    ORDER_TYPE result = order(arr, SIZE);

    // 按格式输出结果
    for (int num : arr) {
        cout << num << " ";
    }
    cout << " : ";

    switch (result) {
    case ORDER_TYPE::ASC: cout << "升序"; break;
    case ORDER_TYPE::DESC: cout << "降序"; break;
    case ORDER_TYPE::UNORDERED: cout << "无序"; break;
    case ORDER_TYPE::EQUAL: cout << "相等"; break;
    }
    cout << endl;

    return 0;
}