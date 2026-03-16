#include<iostream>
using namespace std;
int main() {
    char ch;
    cout << "请输入一个字母：";
    cin >> ch;
    if (ch >= 'a' && ch <= 'z') {
        ch = ch - 32;
    }//ASCII码将 小写字母-32得到大写字母

    //打印上半部分
    int n = ch - 'A' + 1;
    for (int i = 0; i < n; i++) {      //i表示行数
        for (int k = 0; k < n - i - 1; k++) {   //k表示第一个字母前需要的空格数
            cout << " ";
        }
        char currentchar = 'A' + i;   //第i行要打印的字母
        for (int j = 0; j <= i; j++) {  //打印的个数
            cout << currentchar << " ";
        }
        cout << endl;
    }

    //打印下半部分
    for (int i = n - 2; i >= 0; i--) {  
        for (int k = 0; k < n - i - 1; k++) {
            cout << " ";
        }
        char currentchar = 'A' + i;
        for (int j = 0; j <= i; j++) {
            cout << currentchar << " ";
        }
        cout << endl;

    }
    return 0;

}
//(1)用ASCII码 将小写字母-32转换为大写字母
//(2)利用“距离”，第一行打印A，第二行打印B，将输入的字母减去'A'再加1得到第i行答应的字母，再让i自增，同理打印下半部分i自减就行