#include<iostream>
using namespace std;

int  fun(int val){
	int count = 0;
	if(val == 0){
		
	return count;	
	}
	val/=10;
	return 1 + fun(val);
	
}
int main(){
	int value = 123;
	cout<<fun(value);
    return 0;
}

