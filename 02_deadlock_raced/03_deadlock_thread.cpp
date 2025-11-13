#include<iostream>
#include<thread>
#include<mutex>
#include<vector>

std::mutex resource1;
std::mutex resource2;
std::mutex resource3;

void OneFunc(){
	std::lock_guard<std::mutex> lock1(resource1);
	std::this_thread::sleep_for(std::chrono::milliseconds(100));
	std::lock_guard<std::mutex> lock2(resource2);
	
	std::cout<<"Thread 1 has locked resource One and resource two"<< std::endl;
}
void TwoFunc(){
	std::lock_guard<std::mutex> lock1(resource2);
	std::this_thread::sleep_for(std::chrono::milliseconds(100));
	std::lock_guard<std::mutex> lock2(resource3);

	std::cout<<"Thread 2 has locked resource two and resource three" << std::endl;
}
void ThreeFunc(){
	std::lock_guard<std::mutex> lock1(resource1);
	std::this_thread::sleep_for(std::chrono::milliseconds(100));
	std::lock_guard<std::mutex> lock2(resource3);

	std::cout<<"Thread 3 has locked resource one and resource three" << std::endl;
}


int main(){
	std::thread t1(OneFunc);
	std::thread t2(TwoFunc);
	std::thread t3(ThreeFunc);

	t1.join();
	t2.join();
	t3.join();

	return 0;
}

