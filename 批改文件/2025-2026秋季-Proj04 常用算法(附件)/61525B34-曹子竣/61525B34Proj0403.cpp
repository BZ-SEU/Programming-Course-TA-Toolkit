#include<iostream>
using namespace std;

int main() {
	int p, q, r, s;
	int count = 0;
	for (p = 2; p<5; p++) {
		for (q=p; q<100; q++) {//？上界有问题，计算可得
			for (r = q;r<100; r++) {//？上界有问题，计算可得
				for (s = r; s<100; s++) {
					if (p * q - p <= 3 * p) {
						if (r * p * q - r * p - r * q <= 2 * p * q) {
							if (q * r * s + p * r * s + p * q * s + p * q * r == p * q * r * s) {
								cout << "solution:(" << p << "," << q << "," << r << "," << s << ")" << endl;
								count++;
							}
						}
					}
								
							}
						}						
					}
				}
	cout << count << "  integer solutions";
}
//一开始我尝试过把if里面那几坨塞到for循环的条件里，但是会发生q=2的情况，然后就爆炸了，也没搞懂怎么修， //？ 对“除零”做处理
//所以还是写到if里吧，for循环的判断“<100”是我试出来的，这样效率应该还算高（相对于<1000什么的，虽然这不是很严谨，但起码不会炸