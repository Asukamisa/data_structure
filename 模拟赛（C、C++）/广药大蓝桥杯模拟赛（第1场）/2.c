#include<stdio.h>

int main(){
    char ch;
    while((ch = getchar()) != EOF){
        if(ch >= 'a' && ch <= 'z'){
            putchar('L');
        }else if(ch >= '0' && ch <= '9'){
            putchar('Q');
        } 
    }  
    return 0;
}