#include<iostream>
#include<thread>
#include<mutex>

std::recursive_mutex rec_mutex;
int buffer = 0;

void recursion(char c, int loopFor){
	if(loopFor < 0 ) 
		return;
	rec_mutex.lock();
	std::cout<< c << " " << buffer++ << std::endl;
	recursion(c, --loopFor);
	rec_mutex.unlock();
	std::cout<<"unlocked by thread " << c << std::endl;
}
int main(void){
	std::thread t1(recursion, '1', 10);
	std::thread t2(recursion, '2', 10);
	t1.join();
	t2.join();

	return 0;
}
