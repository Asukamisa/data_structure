#include <iostream>

using namespace std;

int main(){
    void swap(int &a , int &b);
    int a , b;
    cin >> a >> b;
    cout << "a = " << a << " , " << "b = " << b << endl;
    swap(a , b);
    cout << "a = " << a << " , " << "b = " << b << endl;
    return 0;
}

void swap(int &a , int &b){
    int c = a;
    a = b;
    b = c;
    return;
}