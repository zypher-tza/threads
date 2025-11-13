#include<iostream>
#include<thread>
#include<mutex>
#include<shared_mutex>
#include<condition_variable>
#include<vector>

std::shared_mutex smtx;
std::condition_variable_any cv;
bool ready = false;

void readerThread(int threadID){
	std::shared_lock<std::shared_mutex> lock(smtx);
	cv.wait(lock, []{ return ready; });
	std::cout<<"Reader Thread ==>>" << threadID << std::endl; 
}
void writerThread(int threadID){
	std::unique_lock<std::shared_mutex> lock(smtx);
	ready = true;
	cv.notify_all();
	std::cout<<"Writer Thread ===>>" << threadID << std::endl;
}

int main(){
	
	const int numReader = 5;
	std::vector<std::thread> threads;
	for(int i = 0; i < numReader; i++)
		threads.emplace_back(readerThread,i);
	std::thread writer(writerThread, 100);

	for(auto& t : threads)
		t.join();
	writer.join();
	std::cout<<"Finished!" << std::endl;

	return 0;
}
