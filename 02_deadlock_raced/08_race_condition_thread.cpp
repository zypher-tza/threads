#include<iostream>
#include<thread>
#include<mutex>
#include<chrono>

int sharedVariable = 0;
std::mutex mtx;

void increment(){
	for(int i = 0; i < 100000; i++){
		mtx.lock();
		int currentValue = sharedVariable;
		sharedVariable = currentValue + 1;
		mtx.unlock();
	}
}
int main(){
	
	std::thread t1(increment);
	std::thread t2(increment);

	t1.join();
	t2.join();

	std::cout<<"Expected Value : 200000" << std::endl;
	std::cout<<"Actual Value : " << sharedVariable << std::endl;

	return 0;
}
