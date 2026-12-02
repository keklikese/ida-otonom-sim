#pragma once
#include <string>

// Design Pattern: Strategy Pattern (Sürüş modları arayüzü)
class NavigationStrategy {
public:
    virtual ~NavigationStrategy() = default;
    virtual std::string execute(double distance, double targetSpeed) const = 0;
    virtual std::string getModeName() const = 0;
};

class CruiseStrategy : public NavigationStrategy {
public:
    std::string execute(double distance, double targetSpeed) const override;
    std::string getModeName() const override;
};

class ObstacleAvoidanceStrategy : public NavigationStrategy {
public:
    std::string execute(double distance, double targetSpeed) const override;
    std::string getModeName() const override;
};
