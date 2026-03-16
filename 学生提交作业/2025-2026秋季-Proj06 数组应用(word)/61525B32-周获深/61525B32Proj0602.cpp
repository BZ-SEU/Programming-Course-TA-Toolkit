#include <iostream>

void split(int num, int freq[]) {
    for (int i = 0; i < 10; ++i) freq[i] = 0;
    while (num > 0) {
        int digit = num % 10;
        freq[digit]++;
        num /= 10;
    }
}

int main() {
    int num;
    int freq[10];
    while (true) {
        std::cout << "请输入一个大于0的整数，位数不限: ";
        std::cin >> num;
        if (num > 0) break;
        std::cout << "请输入正数，而非0或负数。" << std::endl;
    }

    split(num, freq);
    std::cout << "频度统计结果:" << std::endl;
    for (int i = 0; i < 10; ++i) {
        std::cout << "数字 " << i << ": " << freq[i] << std::endl;
    }

   // long long maxNum = 0; 
    std::cout << "组合后的最大数为: ";

    for (int i = 9; i >= 0; --i) {
        if (freq[i] > 0) {
            std::cout << i; 
        }
    }
    std::cout << std::endl;

    return 0;
}