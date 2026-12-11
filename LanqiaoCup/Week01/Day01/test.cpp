#include <iostream>

using namespace std;

void test(int n){
    if(n < 10){
        cout << n << endl;
        return;
    }
    test(n/10);
    cout << n%10 << endl;
}

int main(){ 
    int n;
    cin >> n;
    test(n);
    return 0;
}