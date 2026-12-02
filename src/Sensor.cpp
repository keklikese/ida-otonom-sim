
#include "Sensor.hpp"

LidarSensor::LidarSensor(double initialDist, double step, double resetDist)
    : currentDistance(initialDist), stepDecrement(step), resetDistance(resetDist) {}

double LidarSensor::readData() {
    double measured = currentDistance;
    currentDistance -= stepDecrement;
    if (currentDistance < 1.0) {
        currentDistance = resetDistance;
    }
    return measured;
}

std::string LidarSensor::getName() const {
    return "Lidar_On_Sensor";
}
