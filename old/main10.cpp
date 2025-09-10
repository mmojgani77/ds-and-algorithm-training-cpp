#include<iostream>
#include<stdio.h>
#include<stdlib.h>

using namespace std;

struct Element
{
    int i;
    int j;
    int value;
};

int main(){

    struct Element p;
    p.i = 1;
    p.j = 2;
    p.value = 3;
    struct Element p2 = p;
    printf("p1 %d %d %d\n", p.i, p.j, p.value);
    printf("p2 %d %d %d\n", p2.i, p2.j, p2.value);
    p2.j = 4;
    printf("p1 %d %d %d\n", p.i, p.j, p.value);
    printf("p2 %d %d %d\n", p2.i, p2.j, p2.value);
    return 0;
}