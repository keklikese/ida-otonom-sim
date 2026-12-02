#pragma once
#include <string>

// Base Class (Kalıtım için ana sensör sınıfı)
class Sensor {
public:
    virtual ~Sensor() = default;
    virtual double readData() = 0;
    virtual std::string getName() const = 0;
};

// Derived Class (Lidar sensörü - engeli simüle eder)
class LidarSensor : public Sensor {
private:
    double currentDistance;
    double stepDecrement;
    double resetDistance;

public:
    LidarSensor(double initialDist, double step, double resetDist);
    double readData() override;
    std::string getName() const override;
};
