#include<iostream>
#include<thread>
#include<chrono>

void funcOne(char a){
	for(int i = 0; i < 200; i++){
		std::cout<<a;
		std::this_thread::sleep_for(std::chrono::milliseconds(100));
	}	
}
void funcTwo(){
	for(int i = 0; i < 200; i++){
		std::cout<<"B";
		std::this_thread::sleep_for(std::chrono::milliseconds(100));
	}
}
int main(){
	std::thread threadOne(funcOne, 'H');
	std::thread threadTwo(funcTwo);
	std::cout<<'\n';
	std::cout<<"Thread One ID : " << threadOne.get_id()<<std::endl;

	threadOne.join();
	threadTwo.join();
	
//	std::cout<<"Thread One ID : " << threadOne.get_id()<<std::endl;
//	std::cout<<"Thread Two ID : " << threadTwo.get_id()<<std::endl;
	std::cout<<"\n";
	std::cout<<__cplusplus<<std::endl;

	return 0;
}
