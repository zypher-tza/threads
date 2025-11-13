#include<iostream>
#include<thread>
#include<future>

class Vehicle{

	public:
		Vehicle(): _id(0){
			std::cout<<"Vehicle #"<< _id << " Default Constructor called." << std::endl;
		}
		Vehicle(int id) : _id(id){
			std::cout<<"Vehicle #"<< _id << " Initializing constructor called." << std::endl;
		}
		void setID(int id) { _id = id; }
		int getID(){return _id;}
	private:
		int _id;
};
int main(){
	
	Vehicle v1;
	Vehicle v2(1);

	std::future<void> ftr = std::async([] (Vehicle v){
			std::this_thread::sleep_for(std::chrono::milliseconds(500));
			v.setID(2);
			},v1);
	v1.setID(3);

	ftr.wait();
	std::cout<<"Vehicle # " << v1.getID() << std::endl;
	std::cout<<"Vehicle # " << v2.getID() << std::endl;
	
	return 0;
}
