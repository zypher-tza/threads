#include<iostream>
#include<thread>

using namespace std;
void threadFunc(){
	std::cout<<"Heavy Rock" << std::endl;
	for(int i = 0; i < 1000000; i++){
		std::cout<< i << std::endl;
	}
}
int main(){
	std::thread threadOne(threadFunc);
	//threadOne.join();
	//threadOne.detach();
	if(threadOne.joinable())
		threadOne.join();
	return 0;
}
