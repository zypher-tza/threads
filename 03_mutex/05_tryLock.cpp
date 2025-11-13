#include<iostream>
#include<thread>
#include<mutex>

std::mutex m;

int myAccount = 0;

void add100000(){
	if( m.try_lock() ){
		for(int i = 0; i < 100000; i++)
			++myAccount;
		m.unlock();
	}

}
int main(){
	std::thread t1(add100000);
	std::thread t2(add100000);

	t1.join();
	t2.join();

	std::cout<<myAccount<<std::endl;

	return 0;
}
