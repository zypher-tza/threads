#include<iostream>
#include<thread>
#include<numeric>
#include<functional>
#include<future>

int add(int x, int y){
	std::this_thread::sleep_for(std::chrono::microseconds(100));
	std::cout<<"Add Function runs in : " << std::this_thread::get_id() << std::endl;
	return x+y;
}
void taskThread(){
	std::packaged_task<int(int,int)> taskOne(add);
	std::future<int>futureOne = taskOne.get_future();

	std::thread threadOne(std::move(taskOne),5,6);
	threadOne.detach();
	std::cout<<"Task Thread - " << futureOne.get() << std::endl;
}
void taskNormal(){
	std::packaged_task<int(int,int)> taskOne(add);
	std::future futureOne = taskOne.get_future();
	taskOne(7,8);
	std::cout<<"Task Normal - " << futureOne.get() << std::endl;
}
int main(){
	taskThread();
	taskNormal();
	std::cout<<"Main Thread ID: \t =====>> " << std::this_thread::get_id()<<std::endl;

	return 0;
}
