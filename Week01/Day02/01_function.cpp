#include <iostream>

using namespace std;

int main(){
    int getMax(int a , int b);
    int a , b;
    cin >> a >> b;
    cout << getMax(a,b) << endl;
    return 0;
}

int getMax(int a , int b){
    return a > b ? a : b;
}