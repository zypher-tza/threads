#include<iostream>
#include<thread>
#include<chrono>
#include<mutex>
#include<atomic>

int sharedVariable_race_01 = 0;

void increment_race_01(){
	for(int i =0; i < 100000; i++){
		std::this_thread::sleep_for(std::chrono::microseconds(1));
		sharedVariable_race_01++;
	}
}

int sharedVariable_race_02 = 0;

void increment_race_02(){
	for(int i = 0; i < 100000; i++){
		std::this_thread::sleep_for(std::chrono::microseconds(1));
		sharedVariable_race_02++;
	}
}
int sharedVariable_mutex = 0;
std::mutex mtx;

void increment_mutex(){
	for(int i = 0; i < 100000; i++){
		std::lock_guard<std::mutex> lock(mtx);
		sharedVariable_mutex++;
	}
}
std::atomic<int> sharedVariable_atomic(0);
void increment_atomic(){
	for(int i = 0; i < 100000; i++){
		sharedVariable_atomic++;
	}
}

int main(){
	
	std::thread thread1(increment_race_01);
	std::thread thread2(increment_race_01);
	std::thread thread3(increment_race_02);
	std::thread thread4(increment_race_02);
	std::thread thread9(increment_race_02);
	

	std::thread thread5(increment_mutex);
	std::thread thread6(increment_mutex);
	std::thread thread7(increment_atomic);
	std::thread thread8(increment_atomic);

	thread1.join();
	thread2.join();
	thread3.join();
	thread4.join();
	thread5.join();
	thread6.join();
	thread7.join();
	thread8.join();

	std::cout<<"Expected value : 200000" <<std::endl;

	std::cout<<"Actual Value of Race Condition : 01 " << sharedVariable_race_01 << std::endl;
	std::cout<<"Actual Value of Race Condition : 02 " << sharedVariable_race_02 << std::endl;

	std::cout<<"Actual Value of Mutex : "<< sharedVariable_mutex << std::endl;
	std::cout<<"Actual Value of Atomic : " << sharedVariable_atomic.load() << std::endl;

	return 0;
}
