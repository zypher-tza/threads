#include<iostream>
#include<thread>
#include<mutex>
#include<utility>

std::mutex resourceOne;
std::mutex resourceTwo;

void threadFuncOne(){
//	std::lock(resourceOne, resourceTwo);
	std::lock_guard<std::mutex> lock1(resourceOne);
//	std::lock_guard<std::mutex> lock1(resourceOne, std::adopt_lock);
	std::this_thread::sleep_for(std::chrono::milliseconds(100));
//	std::lock_guard<std::mutex> lock2(resourceTwo, std::adopt_lock);
	std::lock_guard<std::mutex> lock2(resourceTwo);
	std::cout<<"Thread 1 has both mutexes" << std::endl;
}
void threadFuncTwo(){
//	std::lock(resourceOne, resourceTwo);
	std::lock_guard<std::mutex> lock1(resourceOne);
//	std::lock_guard<std::mutex> lock2(resourceTwo, std::adopt_lock);
	std::this_thread::sleep_for(std::chrono::milliseconds(100));
//	std::lock_guard<std::mutex> lock1(resourceOne, std::adopt_lock);
	std::lock_guard<std::mutex> lock2(resourceTwo);
	std::cout<<"Thread 2 has both mutexes"<< std::endl;
}
int main(){
	
	std::thread t1(threadFuncOne);
	std::thread t2(threadFuncTwo);

	t1.join();
	t2.join();

	return 0;
}
