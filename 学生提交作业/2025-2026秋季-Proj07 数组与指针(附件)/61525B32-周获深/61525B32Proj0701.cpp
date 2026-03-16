#include<iostream>
using namespace std;
void Ctrllamp(int *arr, int size, int step) {
    for(int i = 0; i < size; i++) {
        arr[i] = 0; 
    }
    for(int person =2; person <= step; person++){
        for(int lamp = person; lamp < size; lamp+=person) {
                arr[lamp] = !arr[lamp]; 
                //cout << "Person " << person << " toggled lamp " << lamp << " to " << arr[lamp] << endl;
            }
        }
    for(int i = 1; i < size; i++) {
        if(arr[i]) cout << i << "  ";
    }
}
int main() {
    int n,k;
    cin>>n>>k;
    int *ptr = new int[n+1];
    Ctrllamp(ptr,n+1,k);
    delete[] ptr;
    return 0;
}