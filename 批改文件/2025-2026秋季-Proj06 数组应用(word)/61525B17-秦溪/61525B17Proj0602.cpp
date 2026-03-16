#include <stdio.h>
#include <string.h>

// 拆分正整数，统计各数字出现次数
void split(int num, int freq[]) {
    // 初始化频次数组为0
    memset(freq, 0, sizeof(int) * 10);
    int digit;
    while (num > 0) {
        digit = num % 10; // 取当前最后一位数字
        freq[digit]++;    // 对应数字频次加1
        num = num / 10;   // 去掉最后一位数字
    }
}

// 生成无重复数字的最大数
int generateMaxNum(int freq[]) {
    int maxNum = 0;
    /*
    组合生成最大无重复数字的设计思路：
    1. 从9到0逆序遍历数字（优先使用大数字，保证结果最大）；
    2. 若该数字频次大于0，说明数字存在，将其加入结果；
    3. 每加入一个数字后，将对应频次置0（避免重复使用）；
    4. 通过数位运算（maxNum = maxNum * 10 + digit）拼接数字，形成最终最大数。
    */
    for (int i = 9; i >= 0; i--) {
        if (freq[i] > 0) {
            maxNum = maxNum * 10 + i;
            freq[i] = 0; // 标记为已使用，防止重复
        }
    }
    return maxNum;
}

int main() {
    int num;
    int freq[10];
    // 循环获取输入，直到输入正整数
    while (1) {
        printf("请输入一个大于0的整数，位数不限：\n");
        if (scanf("%d", &num) != 1 || num <= 0) {
            // 清除输入缓冲区的错误字符
            while (getchar() != '\n');
            printf("请输入正数，而非0或负数：\n");
        }
        else {
            break; // 输入正确，退出循环
        }
    }

    // 拆分数字并统计频次
    split(num, freq);

    // 输出频次统计结果
    printf("频度统计结果：\n");
    for (int i = 0; i < 10; i++) {
        if (freq[i] > 0) {
            printf("%d: %d\n", i, freq[i]);
        }
    }

    // 生成并输出最大无重复数字
    int maxNum = generateMaxNum(freq);
    printf("组合后的最大数为：%d\n", maxNum);

    return 0;
}
