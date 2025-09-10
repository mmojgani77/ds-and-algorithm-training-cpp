#include<iostream>
#include<stdio.h>
#include<stdlib.h>
#include<algorithm>

using namespace std;

int getLength(char *str){
    int i;
    for(i = 0; str[i] != 0; i++);
    return i;
}

void reverse(char *str){
    int length = getLength(str);

    if (length <= 1) return;

    int i = length - 1;

    for (int j = 0; j < i; j++)
    {
        swap(str[i], str[j]);
        i--;
    }
}

char* reverseNew(char *str){

    if(!str) return nullptr;

    int length = getLength(str);

    char* newStr = (char *) malloc((length + 1) * sizeof(char));

    for (int i = 0; i < length; i++)
    {
        newStr[i] = str[length - 1 - i];
    }

    newStr[length] = '\0';

    return newStr;
}

bool isEqual(const char *s1, const char *s2){
    int i;
    for(i=0; s1[i]!='\0' && s2[i]!= '\0';i++)
        if(s1[i] != s2[i]) return false;
    
    return s1[i] == s2[i];
}

int main()
{
    char str[] = "HelloMe j";
    char *nstr = reverseNew(str);
    printf("%s\n", str);
    printf("%s\n", nstr);
    delete nstr;
    cout<<endl<<"----------------"<<endl;
    printf("%s\n", str);
    reverse(str);
    printf("%s\n", str);

    cout<< endl << isEqual("Hello", "Hello World") << endl;
    cout<< endl << isEqual("Hello World", "Hello") << endl;
    cout<< endl << isEqual("Hello", "Yello") << endl;
    cout<< endl << isEqual("Hello", "Hel") << endl;
    cout<< endl << isEqual("Hello", "Hello") << endl;

    int h[10] ={0};
    cout << h[2] << endl;


    return 0;
}