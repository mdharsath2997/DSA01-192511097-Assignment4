#include <iostream>
#include <memory>
#include <string>
#include <vector>

class Vehicle {
protected:
    std::string registration;
    double dailyRate;
    bool rented = false;
public:
    Vehicle(std::string r, double rate) : registration(std::move(r)), dailyRate(rate) {}
    virtual ~Vehicle() = default;
    virtual double charge(int days) const = 0;
    virtual void list() const = 0;
    void rent() { if (!rented) rented = true; }
    void giveBack() { if (rented) rented = false; }
    bool isRented() const { return rented; }
};

class Bicycle : public Vehicle {
public:
    using Vehicle::Vehicle;
    double charge(int days) const override { return dailyRate * days; }
    void list() const override { std::cout << "Bicycle " << registration << " rate " << dailyRate << '\n'; }
};

class MotorVehicle : public Vehicle {
protected:
    double fuelOrCharge;
    std::string serviceDue;
public:
    MotorVehicle(std::string r, double rate, double level, std::string due)
        : Vehicle(std::move(r), rate), fuelOrCharge(level), serviceDue(std::move(due)) {}
};

class TwoWheeler : public MotorVehicle {
public:
    using MotorVehicle::MotorVehicle;
    double charge(int days) const override { return dailyRate * days; }
    void list() const override {
        std::cout << "TwoWheeler " << registration << " level " << fuelOrCharge
                  << " service " << serviceDue << '\n';
    }
};

class Car : public MotorVehicle {
protected:
    int seats;
public:
    Car(std::string r, double rate, double level, std::string due, int s)
        : MotorVehicle(std::move(r), rate, level, std::move(due)), seats(s) {}
    double charge(int days) const override { return dailyRate * days; }
    void list() const override {
        std::cout << "Car " << registration << " seats " << seats
                  << " level " << fuelOrCharge << " service " << serviceDue << '\n';
    }
};

class ElectricCar : public Car {
    double batteryKWh;
public:
    ElectricCar(std::string r, double ratePerKWh, double level, std::string due,
                int s, double battery)
        : Car(std::move(r), ratePerKWh, level, std::move(due), s), batteryKWh(battery) {}
    double charge(int days) const override {
        return dailyRate * days + batteryKWh * 0.5;
    }
    void list() const override {
        std::cout << "ElectricCar " << registration << " seats " << seats
                  << " battery " << batteryKWh << " kWh\n";
    }
};

class ElectricBus : public Vehicle {
    int seats;
    double batteryKWh;
public:
    ElectricBus(std::string r, double rate, int s, double battery)
        : Vehicle(std::move(r), rate), seats(s), batteryKWh(battery) {}
    double charge(int days) const override { return dailyRate * days + batteryKWh * 0.25; }
    void list() const override {
        std::cout << "ElectricBus " << registration << " seats " << seats
                  << " battery " << batteryKWh << " kWh\n";
    }
};

class Fleet {
    std::vector<std::unique_ptr<Vehicle>> vehicles;
public:
    void add(std::unique_ptr<Vehicle> v) { vehicles.push_back(std::move(v)); }
    void list() const { for (const auto& v : vehicles) v->list(); }
    void demonstrateRentAndReturn() {
        for (const auto& v : vehicles) {
            v->rent();
            std::cout << "Rent " << v->charge(2) << '\n';
            v->giveBack();
            std::cout << "Returned; late fee " << (v->isRented() ? 500 : 0) << '\n';
        }
    }
};

int main() {
    Fleet fleet;
    fleet.add(std::make_unique<Bicycle>("CYC101", 100));
    fleet.add(std::make_unique<TwoWheeler>("BIK202", 250, 80, "2027-02-01"));
    fleet.add(std::make_unique<Car>("CAR303", 1200, 60, "2027-03-01", 5));
    fleet.add(std::make_unique<ElectricCar>("EV404", 1500, 90, "2027-04-01", 5, 60));
    fleet.add(std::make_unique<ElectricBus>("BUS505", 3000, 30, 250));
    fleet.list();
    fleet.demonstrateRentAndReturn();
}
