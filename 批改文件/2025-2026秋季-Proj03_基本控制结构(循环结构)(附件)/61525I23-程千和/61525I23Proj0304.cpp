//
//有AI成分!
//

#include <iostream>
using namespace std;

#include <string>
#include <vector>
#include <algorithm>
#include <stdexcept>



class BigInteger {
	
private:
    std::vector<int> digits;  // 存储各位数字，digits[0]是最低位
    bool negative;           // 符号标志

    // 去除前导零
    void removeLeadingZeros() {
        while (digits.size() > 1 && digits.back() == 0) {
            digits.pop_back();
        }
        if (digits.size() == 1 && digits[0] == 0) {
            negative = false;
        }
    }

    // 比较绝对值大小
    int compareAbsolute(const BigInteger& other) const {
        if (digits.size() != other.digits.size()) {
            return digits.size() > other.digits.size() ? 1 : -1;
        }
        for (int i = digits.size() - 1; i >= 0; --i) {
            if (digits[i] != other.digits[i]) {
                return digits[i] > other.digits[i] ? 1 : -1;
            }
        }
        return 0;
    }

    // 加法运算（假设两个数都是非负）
    BigInteger addAbsolute(const BigInteger& other) const {
        BigInteger result;
        result.digits.clear();

        int carry = 0;
        int maxSize = std::max(digits.size(), other.digits.size());

        for (int i = 0; i < maxSize || carry; ++i) {
            int sum = carry;
            if (i < digits.size()) sum += digits[i];
            if (i < other.digits.size()) sum += other.digits[i];

            result.digits.push_back(sum % 10);
            carry = sum / 10;
        }

        return result;
    }

    // 减法运算（假设this >= other，且都是非负）
    BigInteger subtractAbsolute(const BigInteger& other) const {
        BigInteger result;
        result.digits.clear();

        int borrow = 0;
        for (int i = 0; i < digits.size(); ++i) {
            int diff = digits[i] - borrow;
            if (i < other.digits.size()) {
                diff -= other.digits[i];
            }

            if (diff < 0) {
                diff += 10;
                borrow = 1;
            }
            else {
                borrow = 0;
            }

            result.digits.push_back(diff);
        }

        result.removeLeadingZeros();
        return result;
    }

    bool isEven() const {
        return digits[0] % 2 == 0;
    }

    // 除以2（用于优化GCD计算）
    BigInteger divideByTwo() const {
        BigInteger result;
        result.digits.clear();
        result.negative = negative;

        int carry = 0;
        for (int i = digits.size() - 1; i >= 0; --i) {
            int current = digits[i] + carry * 10;
            result.digits.push_back(current / 2);
            carry = current % 2;
        }

        std::reverse(result.digits.begin(), result.digits.end());
        result.removeLeadingZeros();
        return result;
    }

public:
    // 构造函数
    BigInteger() : digits(1, 0), negative(false) {}

    BigInteger(const std::string& str) {
        if (str.empty()) {
            digits.push_back(0);
            negative = false;
            return;
        }

        int start = 0;
        if (str[0] == '-') {
            negative = true;
            start = 1;
        }
        else if (str[0] == '+') {
            negative = false;
            start = 1;
        }
        else {
            negative = false;
        }

        // 从字符串末尾开始解析，这样digits[0]就是最低位
        for (int i = str.length() - 1; i >= start; --i) {
            if (str[i] < '0' || str[i] > '9') {
                throw std::invalid_argument("Invalid character in number string");
            }
            digits.push_back(str[i] - '0');
        }

        removeLeadingZeros();
    }

    BigInteger(long long num) {
        if (num < 0) {
            negative = true;
            num = -num;
        }
        else {
            negative = false;
        }

        if (num == 0) {
            digits.push_back(0);
        }
        else {
            while (num > 0) {
                digits.push_back(num % 10);
                num /= 10;
            }
        }
    }

    // 拷贝构造函数
    BigInteger(const BigInteger& other)
        : digits(other.digits), negative(other.negative) {
    }

    // 赋值运算符
    BigInteger& operator=(const BigInteger& other) {
        if (this != &other) {
            digits = other.digits;
            negative = other.negative;
        }
        return *this;
    }

    // 算术运算符重载
    BigInteger operator+(const BigInteger& other) const {
        if (negative == other.negative) {
            // 同号相加
            BigInteger result = addAbsolute(other);
            result.negative = negative;
            return result;
        }
        else {
            // 异号相减
            int cmp = compareAbsolute(other);
            if (cmp == 0) {
                return BigInteger(0);
            }
            else if (cmp > 0) {
                BigInteger result = subtractAbsolute(other);
                result.negative = negative;
                return result;
            }
            else {
                BigInteger result = other.subtractAbsolute(*this);
                result.negative = other.negative;
                return result;
            }
        }
    }

    BigInteger operator-(const BigInteger& other) const {
        if (negative != other.negative) {
            // 异号相加
            BigInteger result = addAbsolute(other);
            result.negative = negative;
            return result;
        }
        else {
            // 同号相减
            int cmp = compareAbsolute(other);
            if (cmp == 0) {
                return BigInteger(0);
            }
            else if (cmp > 0) {
                BigInteger result = subtractAbsolute(other);
                result.negative = negative;
                return result;
            }
            else {
                BigInteger result = other.subtractAbsolute(*this);
                result.negative = !negative;
                return result;
            }
        }
    }

    BigInteger operator*(const BigInteger& other) const {
        BigInteger result;
        result.digits.resize(digits.size() + other.digits.size(), 0);

        for (int i = 0; i < digits.size(); ++i) {
            int carry = 0;
            for (int j = 0; j < other.digits.size() || carry; ++j) {
                long long product = result.digits[i + j] +
                    digits[i] * (j < other.digits.size() ? other.digits[j] : 0) +
                    carry;
                result.digits[i + j] = product % 10;
                carry = product / 10;
            }
        }

        result.negative = (negative != other.negative);
        result.removeLeadingZeros();
        return result;
    }

    // 比较运算符重载
    bool operator==(const BigInteger& other) const {
        return negative == other.negative && digits == other.digits;
    }

    bool operator!=(const BigInteger& other) const {
        return !(*this == other);
    }

    bool operator<(const BigInteger& other) const {
        if (negative != other.negative) {
            return negative;
        }

        if (negative) {
            return compareAbsolute(other) > 0;
        }
        else {
            return compareAbsolute(other) < 0;
        }
    }

    bool operator>(const BigInteger& other) const {
        return other < *this;
    }

    bool operator<=(const BigInteger& other) const {
        return !(other < *this);
    }

    bool operator>=(const BigInteger& other) const {
        return !(*this < other);
    }

    // 输出运算符重载
    friend std::ostream& operator<<(std::ostream& os, const BigInteger& num) {
        if (num.negative && !(num.digits.size() == 1 && num.digits[0] == 0)) {
            os << '-';
        }

        for (int i = num.digits.size() - 1; i >= 0; --i) {
            os << num.digits[i];
        }

        return os;
    }

    // 输入运算符重载
    friend std::istream& operator>>(std::istream& is, BigInteger& num) {
        std::string str;
        is >> str;
        num = BigInteger(str);
        return is;
    }

    // 获取字符串表示
    std::string toString() const {
        std::string str;
        if (negative && !(digits.size() == 1 && digits[0] == 0)) {
            str += '-';
        }

        for (int i = digits.size() - 1; i >= 0; --i) {
            str += char(digits[i] + '0');
        }

        return str;
    }

    // 检查是否为零
    bool isZero() const {
        return digits.size() == 1 && digits[0] == 0;
    }
    static BigInteger gcd(BigInteger a, BigInteger b) {
        // 处理零的情况
        if (a.isZero()) return b.abs();
        if (b.isZero()) return a.abs();

        // 确保都是正数
        a = a.abs();
        b = b.abs();

        int shift = 0;

        // 当a和b都是偶数时
        while (a.isEven() && b.isEven()) {
            a = a.divideByTwo();
            b = b.divideByTwo();
            shift++;
        }

        while (!a.isZero()) {
            // 当a是偶数时
            while (a.isEven()) {
                a = a.divideByTwo();
            }

            // 当b是偶数时
            while (b.isEven()) {
                b = b.divideByTwo();
            }

            // 现在a和b都是奇数，比较大小
            if (a >= b) {
                a = a - b;
            }
            else {
                b = b - a;
            }
        }

        // 恢复2的幂次
        for (int i = 0; i < shift; ++i) {
            b = b * BigInteger(2);
        }

        return b;
    }

    // 取绝对值
    BigInteger abs() const {
        BigInteger result = *this;
        result.negative = false;
        return result;
    }

    // 判断是否能整除
    bool isDivisibleBy(const BigInteger& other) const {
        if (other.isZero()) {
            return false; // 除零错误
        }

        BigInteger temp = *this;
        BigInteger divisor = other.abs();

        // 简单判断：如果被除数小于除数且不为零，则不能整除
        if (temp.abs() < divisor && !temp.isZero()) {
            return false;
        }

        // 使用减法模拟除法
        while (temp >= divisor) {
            temp = temp - divisor;
        }

        return temp.isZero();
    }

    // 约分两个数（修改原数）
    static void reduceFraction(BigInteger& a, BigInteger& b) {
        if (a.isZero() && b.isZero()) {
            return; // 0/0 无意义
        }

        if (b.isZero()) {
            return; // 分母为零，无法约分
        }

        // 保存原始符号
        bool a_negative = a.negative;
        bool b_negative = b.negative;

        // 计算最大公约数
        BigInteger commonDivisor = gcd(a.abs(), b.abs());

        if (commonDivisor > BigInteger(1)) {
            // 约分（这里使用除法，需要先实现除法运算）
            a = divide(a, commonDivisor);
            b = divide(b, commonDivisor);
        }

        // 恢复符号（确保分母为正）
        a.negative = a_negative;
        b.negative = b_negative;

        if (b.negative) {
            a.negative = !a.negative;
            b.negative = false;
        }
    }

    // 除法运算（需要先实现）
    static BigInteger divide(const BigInteger& a, const BigInteger& b) {
        if (b.isZero()) {
            throw std::invalid_argument("Division by zero");
        }

        BigInteger result;
        BigInteger current;
        result.digits.clear();

        BigInteger absA = a.abs();
        BigInteger absB = b.abs();

        // 从最高位开始
        for (int i = absA.digits.size() - 1; i >= 0; --i) {
            current.digits.insert(current.digits.begin(), absA.digits[i]);
            current.removeLeadingZeros();

            int quotientDigit = 0;
            while (current >= absB) {
                current = current - absB;
                quotientDigit++;
            }

            result.digits.insert(result.digits.begin(), quotientDigit);
        }

        result.removeLeadingZeros();
        result.negative = (a.negative != b.negative);

        return result;
    }

    // 取模运算
    static BigInteger mod(const BigInteger& a, const BigInteger& b) {
        if (b.isZero()) {
            throw std::invalid_argument("Modulo by zero");
        }

        BigInteger absA = a.abs();
        BigInteger absB = b.abs();

        while (absA >= absB) {
            absA = absA - absB;
        }

        absA.negative = a.negative;
        return absA;
    }
};
void reduceFraction(BigInteger& numerator, BigInteger& denominator) {
    BigInteger::reduceFraction(numerator, denominator);
}

BigInteger gcd(const BigInteger& a, const BigInteger& b) {
    return BigInteger::gcd(a, b);
}

int main() {
    BigInteger sum, GCDsum, SumNumerator, SumDemominitor, numerator, demominitor, temporary, GCDnum;
	sum = 0, GCDsum = 1, SumNumerator = 2, SumDemominitor = 1, numerator = 2, demominitor = 1, temporary = 0, GCDnum = 1;
	for (int row = 0; row < 9; row++) {
		for (int cloumn = 0; cloumn < 2; cloumn++) {
			cout << SumNumerator << "/" << SumDemominitor << "\t";
			temporary = numerator;
			numerator = numerator+ demominitor;
			demominitor = temporary;
            reduceFraction(numerator, demominitor);
			SumNumerator = SumNumerator * demominitor + SumDemominitor * numerator;
			SumDemominitor = SumDemominitor * demominitor;
            reduceFraction(SumNumerator, SumDemominitor);
		}
		cout << endl;
	}
}