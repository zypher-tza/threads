#include<iostream>
#include<thread>
#include<mutex>
#include<condition_variable>
#include<vector>
#include<chrono>

std::mutex mtx;
std::condition_variable cv;
bool ready = false;

void workerThread(int threadID){
	std::unique_lock<std::mutex> lock(mtx);
	cv.wait(lock, []{return ready;});
	std::this_thread::sleep_for(std::chrono::milliseconds(100));
	std::cout<<"Worker Thread " << threadID << " is processing Data." << std::endl;
}

int main(){
	const int numThreads = 5;
	std::vector<std::thread> threads;

	for(int i = 0; i < numThreads; i++)
		threads.emplace_back(workerThread, i);
	{
		std::lock_guard<std::mutex> lock(mtx);
		ready = true;
	}
	cv.notify_all();
	for(auto& t : threads)
		t.join();
	std::cout<< "All Worker threads finished processing. Back in Main Thread." << std::endl;
	return 0;
}
