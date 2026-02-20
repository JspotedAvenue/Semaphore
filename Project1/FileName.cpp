#include <iostream>
#include <thread>
#include <chrono>
#include <vector>
#include <semaphore>
#include<windows.h>
#include <string>
using namespace std;

counting_semaphore<3> parking(3);

class Car
{
    string model;
    string number;
    string color;
public:
    Car(string m, string n, string c)
    {
        model = m;
        number = n;
        color = c;
    }

    void drive()
    {
        cout << number << model << " ïîäúåçæàåò ê ïàðêîâêå..." << endl;
    }

    void wait()
    {
        cout << number << model << " æä¸ò ñâîáîäíîãî ìåñòà..." << endl;
    }

    void park()
    {
        drive();
        wait();
        parking.acquire();
        cout << number << model << color << " ïðèïàðêîâàëàñü." << endl;
        Sleep(1000);
        leave();
    }

    void leave()
    {
        cout << number << model << " óåçæàåò, îñâîáîæäàåò ìåñòî." << endl;
        parking.release();
    }
};

void parkCar(Car car)
{
    car.park();
}

int main()
{
    setlocale(LC_ALL, "Ru");
    vector<Car> cars = {
        Car("Toyota", "AA1111AA", "ñèíÿÿ"),
        Car("Honda",  "BB2222BB", "æ¸ëòàÿ"),
        Car("BMW",    "CC3333CC", "êðàñíàÿ"),
        Car("Audi",   "DD4444DD", "áåëàÿ"),
        Car("Lada",   "EE5555EE", "÷¸ðíàÿ"),
        Car("Ford",   "FF6666FF", "ñåðàÿ"),
    };

    vector<thread> threads;

    for (auto& car : cars)
        threads.emplace_back(parkCar, car);

    for (auto& t : threads)
        t.join();

    cout << "Âñå ìàøèíû ïðèïàðêîâàëèñü è óåõàëè." << endl;
}