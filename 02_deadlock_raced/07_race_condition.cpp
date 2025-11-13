#include<iostream>
#include<thread>
#include<chrono>

int shareVariable = 0;
void increment(){
	for(int i = 0; i < 100000; i++){
		int currentValue = shareVariable;
		std::this_thread::sleep_for(std::chrono::microseconds(1));
		shareVariable = currentValue + 1;
	}
}

int main(){
	
	std::thread t1(increment);
	std::thread t2(increment);

	t1.join();
	t2.join();

	std::cout<<"Expected Value : 200000" << std::endl;
	std::cout<<"Real Value : " << shareVariable<< std::endl;

	return 0;
}
