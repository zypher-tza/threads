#include<iostream>
#include<thread>
#include<vector>
#include<mutex>
#include<condition_variable>

class CountingSemaphore{

	std::mutex mtx;
	std::condition_variable cv;
	int count;
	public:
		CountingSemaphore(int c) : count(c){}
		void acquire(){
			std::unique_lock<std::mutex> lock(mtx);
			cv.wait(lock,[&]{return count > 0; });
			--count;
		}
		void release(){
			std::unique_lock<std::mutex> lock(mtx);
			++count;
			cv.notify_one();
		}
};
CountingSemaphore sem(3);
void worker(int id){
	sem.acquire();
	std::cout<<"Worker " << id << " is running." << std::endl;
	std::this_thread::sleep_for(std::chrono::seconds(2));
	sem.release();
}
int main(){
	std::vector<std::thread> threads;
	for(int i = 0; i < 10; i++) threads.emplace_back(worker,i);
	for(auto& t : threads) t.join();

	return 0;
}
