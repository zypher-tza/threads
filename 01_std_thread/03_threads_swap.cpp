#include<iostream>
#include<chrono>
#include<thread>

void foo(){
	std::this_thread::sleep_for(std::chrono::seconds(1));
}
void bar(){
	std::this_thread::sleep_for(std::chrono::seconds(1));
}

int main(){
	
	std::thread threadOne(foo);
	std::thread threadTwo(bar);

	std::cout<<"Thread One ID : " << threadOne.get_id()<<'\n'
		<<"Thread Two ID : " << threadTwo.get_id()<<std::endl;
	
	std::swap(threadOne,threadTwo);
	
	std::cout<<"After std::swap(t1,t2) : " << '\n'
		<<"Thread One ID : " << threadOne.get_id()<<'\n'
		<<"Thread Two ID : " << threadTwo.get_id()<<std::endl;
		
	threadOne.swap(threadTwo);

	std::cout<<"After threadOne.swap(threadTwo):"<<std::endl;
	std::cout<<"Thread One ID : " << threadOne.get_id()<<'\n'
		<<"Thread Two ID : " << threadTwo.get_id()<<std::endl;
	
	threadOne.join();
	threadTwo.join();
	return 0;
}
