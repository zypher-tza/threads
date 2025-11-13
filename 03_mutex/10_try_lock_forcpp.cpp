#include<iostream>
#include<thread>
#include<mutex>
#include<chrono>

std::timed_mutex mtx;

void attemptLockWithRelativeTime(int id){
	auto timeoutTime = std::chrono::steady_clock::now() + std::chrono::seconds(2);

	if(mtx.try_lock_until(timeoutTime)){
		std::cout<< "Thread " << id << " acquired the lock." << std::endl;
		std::this_thread::sleep_for(std::chrono::seconds(2));
		mtx.unlock();
	}else
		std::cout<< "Thread " << id << " could not aquire the lock" << std::endl;
}
int main(){
	std::thread t1(attemptLockWithRelativeTime, 1);
	std::thread t2(attemptLockWithRelativeTime, 2);

	t1.join();
	t2.join();

	return 0;
}
