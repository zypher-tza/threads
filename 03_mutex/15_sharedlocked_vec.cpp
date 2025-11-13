#include<iostream>
#include<thread>
#include<shared_mutex>
#include<mutex>
#include<vector>
#include<chrono>

std::shared_mutex sharedMtx;
int sharedResource = 0;

void reader(int threadID){
	for(int i = 0; i < 5; i++){
		std::shared_lock<std::shared_mutex> lock(sharedMtx);
		std::cout<<"Reader " << threadID << " reades Shared Resource -> " << sharedResource << std::endl;
		std::this_thread::sleep_for(std::chrono::milliseconds(100));

	}
}
void writer(int threadID){
	for(int i = 0; i < 5; i++){
		std::unique_lock<std::shared_mutex> lock(sharedMtx);
		++sharedResource;
		std::cout<<"Writer " << threadID << " increments Shared Resource -> " <<sharedResource
			<<std::endl;
	}
}
int main(){
	
	std::vector<std::thread> threads;
	for(int i = 0; i < 3; i++)
		threads.emplace_back(reader,i);

	for(int i = 0; i < 2; i++)
		threads.emplace_back(writer,i);
	for(auto& t : threads)
		t.join();
	return 0;
}
