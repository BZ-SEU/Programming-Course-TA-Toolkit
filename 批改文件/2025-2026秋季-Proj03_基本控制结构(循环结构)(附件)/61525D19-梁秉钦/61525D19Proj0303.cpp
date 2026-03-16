#include <iostream>
#include <climits>
using namespace std;

int main() {
    int n;
    int arr[1000];      
    int count = 0;

    while (true) {
        cout << "enter an integer <=0, use 1 to stop: ";
        cin >> n;
        if (n == 1) {
            break;
        }
        if (n <= 0) {
            arr[count] = n;
            count++;
        }
    }

    if (count >= 2) {
        int smallest = arr[0];
        int sec_smallest = INT_MAX; // 初始化为最大值

        // 先找到最小值
        for (int i = 1; i < count; i++) {
            if (arr[i] < smallest) {
                smallest = arr[i];
            }
        }

        // 再找第二小的数（比最小值大，但比其他数小）
        for (int i = 0; i < count; i++) {
            if (arr[i] > smallest && arr[i] < sec_smallest) {
                sec_smallest = arr[i];
            }
        }

        // 检查是否找到了第二小的数
        if (sec_smallest != smallest) {         //？ 所有有效数相等呢？
            cout << count << " non-positive numbers were entered" << endl;
            cout << "The smallest number is: " << smallest << endl;
            cout << "The second smallest number is: " << sec_smallest << endl;
        }
        else {
            cout << count << " non-positive numbers were entered" << endl;
            cout << "The smallest number is: " << smallest << endl;
     
        }
    }
    else if (count == 1) {
        cout << count << " non-positive number was entered" << endl;
        cout << "The smallest number is: " << arr[0] << endl;
        cout << "Only one number entered, no second smallest." << endl;
    }
    else {
        cout << "No non-positive numbers were entered";
    }

    return 0;
}