#include<iostream>
using namespace std;
// 0 1 1 2 3 5 8.....

 int fib(int num){
 	if(num == 1){
 		return 0;
	 }
	 if(num == 2){
	 	return 1;
	 }
	 else{
	 	return fib(num-1)+fib(num-2);
	 }
 }
int main(){
	cout<<fib(4);
}
