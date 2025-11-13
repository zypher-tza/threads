#include<iostream>
#include<thread>

void funcOne(){
	std::cout<<"Function One " << std::endl;
}
int main(){
	
	std::thread t(funcOne);
	t.detach();
	std::cout<<"Back to Main Threads" << std::endl;

	return 0;
}
