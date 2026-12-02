#include "NavigationStrategy.hpp"
#include <sstream>
#include <iomanip>

std::string CruiseStrategy::execute(double distance, double targetSpeed) const {
    std::ostringstream oss;
    oss << std::fixed << std::setprecision(1)
        << "Rota temiz (Engel: " << distance << "m). Hiz: " << targetSpeed << " knot ile seyir suruyor.";
    return oss.str();
}

std::string CruiseStrategy::getModeName() const {
    return "OTONOM_SEYIR";
}

std::string ObstacleAvoidanceStrategy::execute(double distance, double targetSpeed) const {
    std::ostringstream oss;
    oss << std::fixed << std::setprecision(1)
        << "KRITIK ENGEL (" << distance << "m)! Sancaga manevra yapiliyor. Hiz: " << targetSpeed << " knot.";
    return oss.str();
}

std::string ObstacleAvoidanceStrategy::getModeName() const {
    return "ENGELDEN_KACINMA";
}
