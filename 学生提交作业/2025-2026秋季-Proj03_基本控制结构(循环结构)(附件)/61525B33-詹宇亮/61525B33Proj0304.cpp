//#include <iostream>
//#include <iomanip>
//using namespace std;
//
//// 分数结构体
//struct Fraction {
//    long long num;   // 分子
//    long long den;   // 分母
//};
//
//// 计算最大公约数（欧几里得算法）
//long long gcd(long long a, long long b) {
//    while (b != 0) {
//        long long temp = b;
//        b = a % b;
//        a = temp;
//    }
//    return a;
//}
//
//// 分数加法：f1 + f2，结果约分为最简分数
//Fraction addFraction(Fraction f1, Fraction f2) {
//    Fraction res;
//    // 通分：分子 = f1.num*f2.den + f2.num*f1.den；分母 = f1.den*f2.den
//    res.num = f1.num * f2.den + f2.num * f1.den;
//    res.den = f1.den * f2.den;
//    // 约分
//    long long g = gcd(abs(res.num), res.den);
//    res.num /= g;
//    res.den /= g;
//    return res;
//}
//
//int main() {
//    const int MAX_TERMS = 18;  // 计算前18项
//    Fraction terms[MAX_TERMS]; // 存储每一项的分数
//    Fraction sum = { 0, 1 };     // 总和初始化为0/1
//
//    // 生成第1项
//    terms[0].num = 2;
//    terms[0].den = 1;
//    sum = addFraction(sum, terms[0]);
//
//    // 生成第2~18项，并累加
//    for (int i = 1; i < MAX_TERMS; ++i) {
//        terms[i].num = terms[i - 1].num + terms[i - 1].den;
//        terms[i].den = terms[i - 1].num;
//        sum = addFraction(sum, terms[i]);
//    }
//
//    // 按每行2个输出前18项的和（最简分数）
//    for (int i = 0; i < MAX_TERMS; ++i) {
//        cout << terms[i].num << "/" << terms[i].den;
//        if ((i + 1) % 2 == 0) { // 每2个换一行
//            cout << endl;
//        }
//        else {
//            cout << setw(15); // 控制列宽，保证对齐
//        }
//    }
//
//    return 0;
//}