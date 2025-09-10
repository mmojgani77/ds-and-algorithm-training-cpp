#include<iostream>
#include<stdio.h>
#include<stdlib.h>
#include<algorithm>

using namespace std;

void permutation(char s[], int k){
    static int A[10] = {0};
    static char Result[10];

    if(s[k] == '\0')
    {
        Result[k] = '\0';
        cout << Result << endl;
        return;
    }

    for(int i = 0; s[i] != '\0'; i++)
    {
        if(A[i] == 0)
        {
            Result[k] = s[i];
            A[i] = 1;
            permutation(s, k + 1);
            A[i] = 0;
        }
    }
}

void perm2(char s[], int l, int h)
{
    if(l == h)
    {
        cout << s << endl;
        return;
    }

    for(int i=l; i < h; i++)
    {
        swap(s[i], s[l]);
        perm2(s, l+1, h);
        swap(s[i], s[l]);
    }
}

int main(){
    char s[] = "ABC";
    // permutation(s, 0);
    perm2(s, 0, 3);
    return 0;
}