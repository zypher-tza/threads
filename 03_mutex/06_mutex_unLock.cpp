#include<iostream>
#include<chrono>
#include<thread>
#include<mutex>

std::chrono::milliseconds interval(100);
std::mutex mutex;

int job_shared = 0;
int job_exclusive = 0;

void job_1(){
	std::this_thread::sleep_for(interval);
	while(true){
		if(mutex.try_lock()){
			std::cout<<"Job Shared (" << job_shared << ")"<<std::endl;
			mutex.unlock();
			return;
		}else{
			++job_exclusive;
			std::cout<<"Job Exclusibe (" << job_exclusive << ")"<<std::endl;
			std::this_thread::sleep_for(interval);
		}
	}
}
void job_2(){
	mutex.lock();
	std::this_thread::sleep_for(5 * interval);
	++job_shared;
	mutex.unlock();
}
int main(){
	std::thread threadOne(job_1);
	std::thread threadTwo(job_2);

	threadOne.join();
	threadTwo.join();

	return 0;
}
