#include<iostream>
#include<thread>
#include<future>

class Vehicle{
	public:
		Vehicle(): _id(0), _name(new std::string("Zypher")){
			std::cout<<"Vehicle #" << _id << " Default Constructor Called" <<std::endl;
		}
		Vehicle(int id, std::string name) : _id(id), _name(new std::string(name)){
			std::cout<<"Vehicle #" << _id << " Initializing Constructor Called" << std::endl;
		}
		void setID(int id){_id = id;}
		int getID(){return _id;}
		void setName(std::string name){*_name = name;}
		std::string getName(){return *_name;}
	private:
		int _id;
		std::string *_name;
};

int main(){
	
	Vehicle v0;
	Vehicle v1(1, "BMW");

	std::future<void> ftr = std::async([](Vehicle v){
			std::this_thread::sleep_for(std::chrono::milliseconds(500));
			v.setName("Marcity");
			},v0);
	v0.setName("LandCruser");
	ftr.wait();
	std::cout<<v0.getName()<<std::endl;

	return 0;
}
