#include<iostream>
#include<future>
#include<chrono>
#include<thread>
using namespace std::chrono_literals;

int main(){
	std::future<int> future = std::async(std::launch::async, [](){
		std::this_thread::sleep_for(3s);
	return 8;		
	});
	std::cout<<"Waiting.....\n";
	std::future_status status;

	do{
		switch(status = future.wait_for(1s); status){
			case std::future_status::deferred:
				std::cout<<"Deffered\n";
				break;
			case std::future_status::timeout:
				std::cout<<"Timeout\n";
				break;
			case std::future_status::ready:
				std::cout<<"Ready\n";
				break;
		}
	}while(status != std::future_status::ready);

	std::cout<<"Result is ==>> " << future.get() << std::endl;
	return 0;
}
