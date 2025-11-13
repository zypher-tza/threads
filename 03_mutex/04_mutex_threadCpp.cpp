#include<iostream>
#include<thread>
#include<mutex>

std::mutex mtx;

int myAccount = 0;

void addMoney(){
	mtx.lock();

	for(int i = 0; i < 100000; i++) ++myAccount;
	mtx.unlock();
}
int main(){
	std::thread t1(addMoney);
	std::thread t2(addMoney);

	t1.join();
	t2.join();

	std::cout<<myAccount<<std::endl;
	return 0;
}
