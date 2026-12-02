#include "BoatController.hpp"
#include <spdlog/spdlog.h>
#include <thread>
#include <chrono>

BoatController::BoatController(std::shared_ptr<Sensor> sensorPtr, const nlohmann::json& cfg)
    : lidar(std::move(sensorPtr)),
      strategy(std::make_unique<CruiseStrategy>()),
      sharedObstacleDistance(cfg["initial_obstacle_distance_m"]),
      isRunning(true),
      config(cfg) {}

void BoatController::sensorLoop() {
    int interval = config["sensor_interval_ms"];
    while (isRunning) {
        double dist = lidar->readData();
        {
            // Mutex kilidi: ortak değişkene yazarken veri çakışmasını önler
            std::lock_guard<std::mutex> lock(dataMutex);
            sharedObstacleDistance = dist;
        }
        spdlog::info("[{}] Okunan mesafe: {:.1f} m", lidar->getName(), dist);
        std::this_thread::sleep_for(std::chrono::milliseconds(interval));
    }
}

void BoatController::controlLoop() {
    int interval = config["control_interval_ms"];
    double criticalDist = config["critical_obstacle_distance_m"];
    double cruiseSpeed = config["cruise_speed_knots"];
    double avoidSpeed = config["avoidance_speed_knots"];

    while (isRunning) {
        double currentDist = 0.0;
        {
            // Mutex kilidi: ortak değişkenden güvenli okuma
            std::lock_guard<std::mutex> lock(dataMutex);
            currentDist = sharedObstacleDistance;
        }

        // Duruma göre dinamik strateji değişimi (Strategy Pattern)
        double activeSpeed = cruiseSpeed;
        if (currentDist <= criticalDist) {
            strategy = std::make_unique<ObstacleAvoidanceStrategy>();
            activeSpeed = avoidSpeed;
            spdlog::warn("[KARAR - {}] {}", strategy->getModeName(), strategy->execute(currentDist, activeSpeed));
        } else {
            strategy = std::make_unique<CruiseStrategy>();
            activeSpeed = cruiseSpeed;
            spdlog::info("[KARAR - {}] {}", strategy->getModeName(), strategy->execute(currentDist, activeSpeed));
        }

        std::this_thread::sleep_for(std::chrono::milliseconds(interval));
    }
}

void BoatController::stop() {
    isRunning = false;
}
