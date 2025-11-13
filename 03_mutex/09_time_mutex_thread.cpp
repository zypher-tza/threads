#include<iostream>
#include<thread>
#include<mutex>
#include<chrono>

int myAccount = 0;
std::timed_mutex mtx;
void increment(int i){
	if(mtx.try_lock_for(std::chrono::seconds(2))){
		++myAccount;
		std::this_thread::sleep_for(std::chrono::seconds(3));
		std::cout<<"Thread " << i << " Entered"<<std::endl;
		mtx.unlock();
	}else
		std::cout<<"Thread " << i << " Couldn't Entered!" << std::endl;
}
int main(){
	std::thread t1(increment, 1);
	std::thread t2(increment, 2);

	t1.join();
	t2.join();

	return 0;
}
