#pragma once
#include <string>
#include <vector>
#include "../model/Sample.h"
#include "../model/Order.h"

namespace view {

class IConsoleView {
public:
    virtual ~IConsoleView() = default;

    virtual void showMainMenu() = 0;
    virtual void showSampleMenu() = 0;
    virtual void showSampleEditMenu(const Sample& current) = 0;
    virtual void showOrderMenu() = 0;
    virtual void showStatusMenu() = 0;

    virtual int         getMenuChoice() = 0;
    virtual std::string getStringInput(const std::string& prompt) = 0;
    virtual int         getIntInput(const std::string& prompt) = 0;
    virtual double      getDoubleInput(const std::string& prompt) = 0;

    virtual void showSamples(const std::vector<Sample>& samples) = 0;
    virtual void showSample(const Sample& sample) = 0;
    virtual void showOrders(const std::vector<Order>& orders) = 0;
    virtual void showOrder(const Order& order) = 0;
    virtual void showMessage(const std::string& msg) = 0;
};

} // namespace view
