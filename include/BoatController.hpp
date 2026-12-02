#pragma once
#include "Sensor.hpp"
#include "NavigationStrategy.hpp"
#include <memory>
#include <mutex>
#include <atomic>
#include <nlohmann/json.hpp>

class BoatController {
private:
    std::shared_ptr<Sensor> lidar;                 // Smart Pointer (Composition)
    std::unique_ptr<NavigationStrategy> strategy;  // Smart Pointer (Strategy)
    
    double sharedObstacleDistance;
    std::mutex dataMutex;                          // Race condition önleyici kilit
    std::atomic<bool> isRunning;
    nlohmann::json config;

public:
    BoatController(std::shared_ptr<Sensor> sensorPtr, const nlohmann::json& cfg);
    void sensorLoop();   // Thread 1 fonksiyonu
    void controlLoop();  // Thread 2 fonksiyonu
    void stop();
};
