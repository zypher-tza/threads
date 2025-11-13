#include<iostream>
#include<future>
#include<thread>
#include<deque>
#include<chrono>
#include<functional>
#include<condition_variable>

using namespace std;

int factorial(int N){
	int res = 1;
	for(int i = N; i > 1; i--)
		res *= i;
	cout<<"Result =====>> " << res << endl;
	return res;
}
deque<packaged_task<int()> > taskQ;
mutex mu;
condition_variable cv;

void threadOne(){
	packaged_task<int()> t;
	{
		unique_lock<mutex> locker(mu);
		cv.wait(locker, [](){return !taskQ.empty();});
		t=move(taskQ.front());
		taskQ.pop_front();
	}
	t();
}
int main(){
	thread t1(threadOne);
	packaged_task<int()> t(bind(factorial, 4));
	future<int> fu = t.get_future();
	{
		lock_guard<mutex> locker(mu);
		taskQ.push_back(move(t));
	}
	cv.notify_one();
	cout<<fu.get();

	t1.join();
	return 0;
}
