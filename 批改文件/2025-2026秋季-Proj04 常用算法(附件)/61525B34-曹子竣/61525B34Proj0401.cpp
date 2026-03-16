#include <iostream>
#include <fstream>
#include <cmath>
using namespace std;

int main() {
    ofstream ofs("res.txt");
    int c = 0;

    cout << "1000内可逆素数:" << endl;
    ofs << "1000内可逆素数：" << endl;//文件的输出就相当于是用ofs替换cout

    for (int i = 2; i < 1000; i++) {    //？ 可除去2以外的偶数
        // 算反序数f
        int f = 0, t = i;
        while (t > 0) { f = f * 10 + t % 10; t /= 10; }//相当于是把数字依次倒着取

        // 判i是素数
        int k = 1;
        for (int n = 2; n <= sqrt(i); n++) {    //？ sqrt(i)计算可在循环前，只做一次
            if (i % n == 0) { k = 0; break; }
        }

        // 判f是素数
        int m = 1;
        for (int n = 2; n <= sqrt(f); n++) {
            if (f % n == 0) { m = 0; break; }
        }

        // 必须i和f都≥2且是素数
        if (k==1 && m==1) {
            c++;
            cout << i << "(" << f << ")" << endl;
            ofs << i << "(" << f << ")" << endl;
        }
    }

    cout << "个数：" << c;
    ofs << "个数：" << c;
    ofs.close();//这个别忘了哦
    return 0;
}