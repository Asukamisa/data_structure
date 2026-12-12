/*
蓝桥杯 2022 省赛 B 组 C 题。
题目描述
小明决定从下周一开始努力刷题准备蓝桥杯竞赛。他计划周一至周五每天做 a 道题目，周六和周日每天做 b 道题目。请你帮小明计算，按照计划他将在第几天实现做题数大于等于 n 题?

输入格式
输入一行包含三个整数 a,b 和 n.

输出格式
输出一个整数代表天数。
*/
#include <iostream>

using namespace std;

int main(){
    long long a , b , n;
    cin >> a >> b >> n;
    long long s = 0 , i = 0;
    while(s < n){
        if(i%7 <= 4)
            s += a;
        else 
            s += b;
        i++;
    }
    cout << i;
    return 0;
}
