#define _CRT_SECURE_NO_WARNINGS
#include <cstdio>
#include <cstring>

// 字符串最大长度（题目要求不超过20）
const int MAX_STR_LEN = 20;
// 每组排序的字符串数量
const int STR_GROUP = 3;

// 交换两个C风格字符串
void swapStr(char* a, char* b) {
    char temp[MAX_STR_LEN + 1];
    strcpy(temp, a);
    strcpy(a, b);
    strcpy(b, temp);
}

// 自定义排序函数：先按长度升序，长度相同按字典序升序
void sort(char strs[STR_GROUP][MAX_STR_LEN + 1]) {
    for (int i = 0; i < STR_GROUP - 1; i++) {
        for (int j = 0; j < STR_GROUP - 1 - i; j++) {
            int len1 = strlen(strs[j]);
            int len2 = strlen(strs[j + 1]);
            // 长度更长的字符串往后放
            if (len1 > len2) {
                swapStr(strs[j], strs[j + 1]);
            }
            // 长度相同，字典序大的往后放
            else if (len1 == len2 && strcmp(strs[j], strs[j + 1]) > 0) {
                swapStr(strs[j], strs[j + 1]);
            }
        }
    }
}

int main() {
    // 打开输入文件strdata.in
    FILE* inFile = fopen("strdata.in", "r");
    // 打开输出文件StrSortRes_cstr.out
    FILE* outFile = fopen("StrSortRes_cstr.out", "w");

    if (!inFile || !outFile) {
        printf("文件打开失败！\n");
        return 1;
    }

    char strs[STR_GROUP][MAX_STR_LEN + 1];
    int groupNum = 0;
    // 循环读取每组3个字符串，直到文件结束
    while (fscanf(inFile, "%s %s %s", strs[0], strs[1], strs[2]) == 3) {
        groupNum++;
        // 保存原始字符串（避免排序后覆盖）
        char origin[STR_GROUP][MAX_STR_LEN + 1];
        for (int i = 0; i < STR_GROUP; i++) {
            strcpy(origin[i], strs[i]);
        }

        // 调用排序函数
        sort(strs);

        // 输出到屏幕
        printf("第%d组原始字符串：%s %s %s\n", groupNum, origin[0], origin[1], origin[2]);
        printf("第%d组排序结果：%s %s %s\n\n", groupNum, strs[0], strs[1], strs[2]);

        // 写入到输出文件
        fprintf(outFile, "第%d组原始字符串：%s %s %s\n", groupNum, origin[0], origin[1], origin[2]);
        fprintf(outFile, "第%d组排序结果：%s %s %s\n\n", groupNum, strs[0], strs[1], strs[2]);
    }

    // 关闭文件
    fclose(inFile);
    fclose(outFile);
    printf("排序完成，结果已保存至StrSortRes_cstr.out\n");

    return 0;
}