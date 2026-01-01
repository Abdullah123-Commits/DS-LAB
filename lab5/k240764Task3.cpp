#include<iostream>
using namespace std;

void fun(int arr[], int size){
	float temp = arr[size-1];
	if(size == 0){
		return;
	}
	cout<<temp<<" ";
	fun(arr,size-1);
}

int main(){
	int array[5]={1,2,3,4,5};
	
	fun(array,5);
    return 0;	
}

