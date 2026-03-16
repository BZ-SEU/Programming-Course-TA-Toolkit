#include <iostream>
#include <vector>
using namespace std;
// 定义枚举类表示数据顺序类型
enum class ORDER_TYPE { ASC, DESC, UNORDERED, EQUAL };
// 判断数组有序性的函数
ORDER_TYPE order(int arr[], int size) {
    // 先判断是否所有元素相等
    bool isEqual = true;
    for (int i = 1; i < size; ++i) {
        if (arr[i] != arr[0]) {
            isEqual = false;
            break;
        }
    }
    if (isEqual) {
        return ORDER_TYPE::EQUAL;
    }

    // 判断是否升序
    bool isAsc = true;
    for (int i = 1; i < size; ++i) {
        if (arr[i] < arr[i - 1]) {
            isAsc = false;
            break;
        }
    }
    if (isAsc) {
        return ORDER_TYPE::ASC;
    }

    // 判断是否降序
    bool isDesc = true;
    for (int i = 1; i < size; ++i) {
        if (arr[i] > arr[i - 1]) {
            isDesc = false;
            break;
        }
    }
    if (isDesc) {
        return ORDER_TYPE::DESC;
    }

    // 以上都不满足则是无序
    return ORDER_TYPE::UNORDERED;
}

int main() {
    int arr[5];
    cout << "请输入5个整数：" << endl;
    for (int i = 0; i < 5; ++i) {
        std::cin >> arr[i];
    }

    // 调用order函数获取结果
    ORDER_TYPE result = order(arr, 5);

    // 输出结果
   cout << "数据：";
    for (int i = 0; i < 5; ++i) {
         cout<< arr[i] << " ";
    }
    cout << "：";

    switch (result) {
    case ORDER_TYPE::ASC:
     cout << "升序" <<endl;
        break;
    case ORDER_TYPE::DESC:
       cout << "降序" << endl;
        break;
    case ORDER_TYPE::UNORDERED:
        cout << "无序" <<endl;
        break;
    case ORDER_TYPE::EQUAL:
        cout << "相等" << endl;
        break;
    }

    return 0;
}