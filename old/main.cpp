#include<iostream>
#include<stdlib.h>
#include<stdio.h>

using namespace std;

template<class T>

class MyClass{
    private:
        T a;
    public:
        MyClass(T x);
        T getA();
        void setA(T x);
        void printA();

};

int main(){

    MyClass<double> obj(10.2);
    cout<< obj.getA() << endl; // Output: 10
    obj.setA(20.3);
    cout<< obj.getA() << endl; // Output: 20
    
    return 0;
}

template<class T>
MyClass<T>::MyClass(T x) : a(x) {
    cout << "Constructor called with value: " << x << endl;
}

template<class T>
T MyClass<T>::getA() {
    return a;
}

template<class T>
void MyClass<T>::setA(T x) {
    a = x;
}

template<class T>
void MyClass<T>::printA() {
    cout << "Value of a: " << a << endl;
}