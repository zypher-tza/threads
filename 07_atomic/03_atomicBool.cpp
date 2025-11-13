#include<iostream>
#include<atomic>
#include<thread>

std::atomic<bool> ready(false);
void waitForReady(){
	while(!ready.load(std::memory_order_acquire))
		std::this_thread::yield();
	std::cout<< "Ready Flag is Set. Processing........." << std::endl;
}
void setReady(){
	std::this_thread::sleep_for(std::chrono::seconds(3));
	ready.store(true, std::memory_order_release);
}
int main(){
	std::thread t1(waitForReady);
	std::thread t2(setReady);

	t1.join();
	t2.join();

	return 0;
}
