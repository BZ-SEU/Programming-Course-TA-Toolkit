#include <iostream>
using namespace std;
enum class ORDER_TYPE { ASC, DESC, UNORDERED, EQUAL };

ORDER_TYPE order(int arr[], int size) {
    bool isAsc = true;    
    bool isDesc = true;   
    bool isEqual = true;  


    for (int i = 0; i < size - 1; i++) {
        if (arr[i] != arr[i + 1]) {
            isEqual = false; 
        }
        if (arr[i] > arr[i + 1]) {
            isAsc = false;   
        }
        if (arr[i] < arr[i + 1]) {
            isDesc = false;  
        }
    }

    // 根据标记返回对应枚举值
    if (isEqual) {
        return ORDER_TYPE::EQUAL;
    }
    else if (isAsc) {
        return ORDER_TYPE::ASC;
    }
    else if (isDesc) {
        return ORDER_TYPE::DESC;
    }
    else {
        return ORDER_TYPE::UNORDERED;
    }
}

int main() {
    const int size = 5;
    int arr[size];
    cout << "请输入5个整数：";
    for (int i = 0; i < size; i++) {
        cin >> arr[i];
    }
    ORDER_TYPE result = order(arr, size);
    cout << "数据序列：";
    for (int i = 0; i < size; i++) {
        cout << arr[i] << " ";
    }
    cout << "：";
    switch (result) {
    case ORDER_TYPE::ASC:
        cout << "升序" << endl;
        break;
    case ORDER_TYPE::DESC:
        cout << "降序" << endl;
        break;
    case ORDER_TYPE::EQUAL:
        cout << "相等" << endl;
        break;
    case ORDER_TYPE::UNORDERED:
        cout << "无序" << endl;
        break;
    }

    return 0;
}