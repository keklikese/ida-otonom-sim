#include "BoatController.hpp"
#include <spdlog/spdlog.h>
#include <spdlog/sinks/basic_file_sink.h>
#include <spdlog/sinks/stdout_color_sinks.h>
#include <nlohmann/json.hpp>
#include <fstream>
#include <thread>
#include <chrono>

int main() {
    // 1. Config dosyasını oku (Sıfır sabit sayı)
    std::ifstream configFile("config/settings.json");
    if (!configFile.is_open()) {
        spdlog::error("config/settings.json bulunamadi!");
        return 1;
    }
    nlohmann::json config;
    configFile >> config;

    // 2. Loglama sistemini kur (Hem terminale hem logs/ klasörüne yazar)
    std::string logPath = config["log_file_path"];
    auto consoleSink = std::make_shared<spdlog::sinks::stdout_color_sink_mt>();
    auto fileSink = std::make_shared<spdlog::sinks::basic_file_sink_mt>(logPath, true);
    auto logger = std::make_shared<spdlog::logger>("ida_logger", spdlog::sinks_init_list{consoleSink, fileSink});
    spdlog::set_default_logger(logger);
    spdlog::flush_on(spdlog::level::info);

    std::string boatName = config["boat_name"];
    spdlog::info("=== {} Otonom Sistem Baslatiliyor ===", boatName);

    // 3. Smart Pointers ile nesneleri oluştur (new / delete yok)
    auto lidar = std::make_shared<LidarSensor>(
        config["initial_obstacle_distance_m"],
        config["distance_step_m"],
        config["initial_obstacle_distance_m"]
    );
    auto controller = std::make_unique<BoatController>(lidar, config);

    // 4. Çok iş parçacıklı (Multithreaded) yapıyı başlat
    std::thread sensorThread(&BoatController::sensorLoop, controller.get());
    std::thread controlThread(&BoatController::controlLoop, controller.get());

    // Simülasyon süresi kadar çalıştır
    int steps = config["simulation_steps"];
    int interval = config["control_interval_ms"];
    std::this_thread::sleep_for(std::chrono::milliseconds(steps * interval));

    // Sistemi güvenli kapat
    controller->stop();
    sensorThread.join();
    controlThread.join();

    spdlog::info("=== {} Simülasyonu Tamamlandi ===", boatName);
    return 0;
}
