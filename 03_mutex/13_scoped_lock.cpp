#include<iostream>
#include<thread>
#include<mutex>
#include<vector>
#include<chrono>

std::mutex mtx1;
std::mutex mtx2;

int resource1 = 0;
int resource2 = 0;

void updateResources(int threadID){
	for(int i = 0; i < 5; i++){
		std::scoped_lock lock(mtx1,mtx2);
		++resource1;
		++resource2;
		std::cout<<"Thread " << threadID << " updated resources to : "
			<<"resource 1 = " << resource1
			<<", resource 2 = " << resource2<<std::endl;
	}
	std::this_thread::sleep_for(std::chrono::milliseconds(100));
}
int main(){
	std::vector<std::thread> threads;

	for(int i = 0; i < 3 ; i++)
		threads.emplace_back(updateResources, i);
	for(auto& t : threads)
		t.join();
	std::cout<<"Final Resource Values : "
		<<"resources 1 = " << resource1
		<<", resources 2 = " << resource2 << std::endl;
	
	return 0;
}
