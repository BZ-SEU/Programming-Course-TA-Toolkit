#include<iostream>
#include<vector>

using namespace std;

void F(const vector<int>& numbs) {
	int min1 = 0;
	int min2 = 0;
	if (numbs.size() == 1) {
		cout << "The smallest number is" << numbs[0] << endl;
	}
	else if (numbs.size() == 0) {
		return;
	}
	else {
		for (int num : numbs) {
			if (num < min1) {
				min2 = min1;
				min1 = num;
			}
			else if (num<min2 && num>min1) {
				min2 = num;
			}
		}
		cout << "The smallest number is " << min1 << endl;
		cout << "The second smallest number is " << min2 << endl;
	}
	
}
int main() {
	vector<int>nums;
	int num;
	int count = 0;
	
	while (true) {
		cout << "Enter an integer <= 0,use 1 to stop:" ;
		cin >> num;
		
		
		if (num == 1) {
			break;
		}
		else if (num <= 0) {
			nums.push_back(num);
			count++;
		}
		
		
	}
	if (count == 0) {
		cout << "No non-positive numbers were entered" << endl;
	}
	else {
		cout << "" << count << " non-positive numbers were entered." << endl;
	}
    F( nums);
	
	
	

}