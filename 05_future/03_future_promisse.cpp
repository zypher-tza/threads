#include<iostream>
#include<future>
#include<chrono>
#include<thread>
#include<numeric>
#include<vector>

void accumulate(std::vector<int>::iterator first,
		std::vector<int>::iterator last,
		std::promise<int> accumulate_promise){
	int sum = std::accumulate(first, last , 0);
	accumulate_promise.set_value(sum);
}
void do_work(std::promise<void> barrier){
	std::this_thread::sleep_for(std::chrono::seconds(1));
	barrier.set_value();
}
int main(){
	std::vector<int> numbers = {1,2,3,4,5,6};
	std::promise<int> accumulate_promise;
	std::future<int> accumulate_future = accumulate_promise.get_future();
	std::thread work_thread(accumulate, numbers.begin(), numbers.end(),std::move(accumulate_promise));

	std::cout<<"result ====>> " << accumulate_future.get() << std::endl;
	work_thread.join();
	
	std::promise<void> barrier;
	std::future<void> barrier_future = barrier.get_future();
	std::thread newThread(do_work, std::move(barrier));
	barrier_future.wait();
	newThread.join();

	return 0;
}
