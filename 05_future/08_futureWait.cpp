#include<iostream>
#include<chrono>
#include<future>
#include<thread>

int fib(int n){
	if(n<3) return 1;
	else return fib(n-1) + fib(n-2);
}
int main(){
	std::future<int> f1 = std::async(std::launch::async, [](){return fib(40);});
	std::future<int> f2 = std::async(std::launch::async, [](){return fib(43);});

	std::cout<<"Waiting...." <<std::flush;
	const auto start = std::chrono::system_clock::now();

	const auto diff = std::chrono::system_clock::now() - start;
	std::cout<<std::chrono::duration<double>(diff).count() << " seconds."<<std::endl;

	std::cout<<"F1 >> " << f1.get() << std::endl;
	std::cout<<"F2 >> " << f2.get() << std::endl;

	return 0;
}
