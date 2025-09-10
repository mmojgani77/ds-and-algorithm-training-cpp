#include<iostream>
#include<stdlib.h>
#include<stdio.h>

using namespace std;

struct Array
{
    int A[10];
    int size;
    int length;
};

void Display(struct Array *arr) {
    for (int i = 0; i < arr->length; i++) {
        cout << arr->A[i] << " ";
    }
    cout << endl;
}

void Append(struct Array *arr, int item){
    if (arr->length >= arr->size)
        return;

    arr->A[arr->length] = item;
    arr->length++;
}

void Insert(struct Array *arr, int index, int item){
    if(index < 0 || index > arr->length)
        return;

    int *array = arr->A;
    for (int i = arr->length; i > index; i--)
        array[i] = array[i-1];
    array[index] = item;
    arr->length++;
}

void Delete(struct Array *arr, int index){
    if(index < 0 || index >= arr->length)
        return;
    
    for (int i = index; i < arr->length - 1; i++){
        arr->A[i] = arr->A[i+1];
    }

    arr->length--;
}

int LinearSearch(struct Array *arr, int item){
    for (int i = 0; i < arr->length; i++)
        if (arr->A[i] == item)
            return i;
    return -1;
}

int main(){

    Array arr = {{1000, 2000,3000,4000,5000}, 10, 5};

    Display(&arr);

    Append(&arr, 999);

    Display(&arr);

    Insert(&arr,6, 888);

    Display(&arr);

    Delete(&arr,7);

    Display(&arr);

    cout << endl << LinearSearch(&arr, 3000) <<endl;

    int* a = new int[20];

    return 0;
}