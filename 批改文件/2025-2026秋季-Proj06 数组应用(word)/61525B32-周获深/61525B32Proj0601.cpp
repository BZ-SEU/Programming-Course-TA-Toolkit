#include <iostream>
#include <vector>


enum class ORDER_TYPE { ASC, DESC, UNORDERED, EQUAL };


ORDER_TYPE order(int arr[], int size) {
    if (size <= 1) return ORDER_TYPE::EQUAL; 
    bool isAsc = true;
    bool isDesc = true;

    for (int i = 0; i < size - 1; ++i) {
        if (arr[i] > arr[i + 1]) {
            isAsc = false; 
        }
        if (arr[i] < arr[i + 1]) {
            isDesc = false; 
        }
    }

    if (isAsc && isDesc) return ORDER_TYPE::EQUAL; 
    if (isAsc) return ORDER_TYPE::ASC;
    if (isDesc) return ORDER_TYPE::DESC;
    return ORDER_TYPE::UNORDERED;
}

int main() {
    const int SIZE = 5;
    int arr[SIZE];

    // 输入5个整数 [cite: 13]
    std::cout << "请输入5个整数: ";
    for (int i = 0; i < SIZE; ++i) {
        std::cin >> arr[i];
    }

    ORDER_TYPE result = order(arr, SIZE);

    std::cout << "数据序列:";
    switch (result) {
        case ORDER_TYPE::ASC: std::cout << "升序"; break;
        case ORDER_TYPE::DESC: std::cout << "降序"; break;
        case ORDER_TYPE::UNORDERED: std::cout << "无序"; break;
        case ORDER_TYPE::EQUAL: std::cout << "相等"; break;
    }
    std::cout << std::endl;

    return 0;
}