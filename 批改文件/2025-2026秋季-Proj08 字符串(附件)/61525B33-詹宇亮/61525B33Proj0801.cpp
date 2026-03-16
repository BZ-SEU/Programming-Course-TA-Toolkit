#include <iostream>
#include <fstream>
#include <cstring>

// 比较函数：先比较长度，再比较字典序
int compare(const char* s1, const char* s2) {
    int len1 = strlen(s1);
    int len2 = strlen(s2);
    if (len1 != len2) {
        return (len1 < len2) ? -1 : 1;
    }
    return strcmp(s1, s2);
}

// 交换函数：必须传指针的引用（或指针的指针）才能修改外部指针
void swapstring(char*& a, char*& b) { // 注意：char*& 表示引用
    char* temp = a;
    a = b;
    b = temp;
}

void sortstring(char*& a, char*& b, char*& c) {
    if (compare(a, b) > 0) swapstring(a, b);
    if (compare(a, c) > 0) swapstring(a, c);
    if (compare(b, c) > 0) swapstring(b, c);
}

int main() {
    std::ifstream fin("strdata.in");
    std::ofstream fout("StrSortRes_cstrout");

    if (!fin.is_open() || !fout.is_open()) {
    //if (!fin || !fout) {
        std::cerr << "文件打开失败" << std::endl;
        return 1;
    }

    int T;
    fin >> T;

    // 定义字符串缓冲区
    const int MAX_LEN = 100;
    char buffer1[MAX_LEN], buffer2[MAX_LEN], buffer3[MAX_LEN];

    // 定义指针
    char* str1 = buffer1, * str2 = buffer2, * str3 = buffer3;

    while (T--) {
        // 读取字符串到缓冲区
        fin >> buffer1 >> buffer2 >> buffer3;
        
        std::cout << "Original: " << str1 << " " << str2 << " " << str3 << std::endl;
        fout << "Original: " << str1 << " " << str2 << " " << str3 << std::endl;

        sortstring(str1, str2, str3);

        std::cout << "Sorted: " << str1 << " " << str2 << " " << str3 << std::endl;
        fout << "Sorted: " << str1 << " " << str2 << " " << str3 << std::endl;
    }

    fin.close();
    fout.close();

    return 0;
}