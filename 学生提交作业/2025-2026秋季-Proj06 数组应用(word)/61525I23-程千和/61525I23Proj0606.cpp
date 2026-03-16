#include <iostream>
#include <fstream>
#include <cmath>
using namespace std;
typedef struct {
	int x;
	int y;
	int z;
	int Path[100];
	int NextHole[100];
}HoleData_t;
HoleData_t HoleCase[100];
void GoToNexthole(int CurrentHoleId,const int* LastPath,bool& IsEscaped_,const int& h,const int &r) {
	//if jerry can escape from this hole
	if (HoleCase[CurrentHoleId].z >= h - r) {
		IsEscaped_ = 1;
		//out put path. It's important so i don't want to delet it.
		/*
		cout << "escape path:";
		for (int i = 0; LastPath[i] != -2; i++) {
			cout << "\t" << LastPath[i];
		}
		cout << "\t" << CurrentHoleId;
		*/
		
	}
	//update current path
	int CurrentPath[100];
	for (int i=0; i < 100; i++) {
		CurrentPath[i] = LastPath[i];
	}
	for (int i = 0;; i++) {
		if (CurrentPath[i] == -2) {
			CurrentPath[i]= CurrentHoleId;
			break;
		}
	}
	//go to next hole
	for (int i=0; HoleCase[CurrentHoleId].NextHole[i] != -2; i++) {
		if (HoleCase[HoleCase[CurrentHoleId].NextHole[i]].Path[0] == -2) {
			for (int j=0; j < 100; j++) {
				HoleCase[HoleCase[CurrentHoleId].NextHole[i]].Path[j] = CurrentPath[j];
			}
			GoToNexthole(HoleCase[CurrentHoleId].NextHole[i], CurrentPath, IsEscaped_,h,r);
		}
	}
}
int main() {
	ifstream Jerry;
	Jerry.open("Jerry.in");
	if (Jerry.is_open()!=1) {
		cout << "Failed to open file.";
		return 1;
	}
	int T;
	Jerry >> T;
	int n, h, r;
	int x, y, z;
	bool IsEscaped;
	uint64_t result;
	
	for (int t = 0; t < T; t++) {//t is the serial number of scenes 
		Jerry >> n >> h >> r;
		IsEscaped = 0;
		//initialize hole
		for (int HoleId = 0; HoleId < n; HoleId++) {
			Jerry >> x >> y >> z;
			HoleCase[HoleId].x = x;
			HoleCase[HoleId].y = y;
			HoleCase[HoleId].z = z;
			for (int i = 0; i < 100; i++) {
				HoleCase[HoleId].Path[i] = -2;
				HoleCase[HoleId].NextHole[i] = -2;
			}
			//judge connected hole
			for (int i = 0; i < HoleId; i++) {
				if (((HoleCase[i].x - HoleCase[HoleId].x) * (HoleCase[i].x - HoleCase[HoleId].x) + (HoleCase[i].y - HoleCase[HoleId].y) * (HoleCase[i].y - HoleCase[HoleId].y) + (HoleCase[i].z - HoleCase[HoleId].z) * (HoleCase[i].z - HoleCase[HoleId].z)) <= 4*r * r) {
					for (int j = 0;; j++) {
						if (HoleCase[i].NextHole[j] == -2) {
							HoleCase[i].NextHole[j] = HoleId;
							break;
						}
					}
					for (int j = 0;; j++) {
						if (HoleCase[HoleId].NextHole[j] == -2) {
							HoleCase[HoleId].NextHole[j] = i;
							break;
						}
					}
				}
			}
		}
		for (int HoleId = 0; HoleId < n; HoleId++) {
			if (IsEscaped)break;
			//start hole
			if (HoleCase[HoleId].z <= r) {
				int CurrentPath[100];
				
				for (int i=0; i < 100; i++) {
					CurrentPath[i] = -2;
				}
				GoToNexthole(HoleId, CurrentPath, IsEscaped, h, r);
			
				
			}
		}
		if (IsEscaped) {
			cout << "Yes\n";
			
		}
		else {
			cout << "No\n";
		}
	}
}