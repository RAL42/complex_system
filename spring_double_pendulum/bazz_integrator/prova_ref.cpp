#include <iostream>

void incr(int a){
    ++a;
}

int main(){
    int a = 2;
    incr(a);
    return a;
}