#pragma once
#include "IConsoleView.h"

namespace view {

class ConsoleView : public IConsoleView {
public:
    void showMainMenu() override;
    void showSampleMenu() override;
    void showSampleEditMenu(const Sample& current) override;
    void showOrderMenu() override;
    void showStatusMenu() override;

    int         getMenuChoice() override;
    std::string getStringInput(const std::string& prompt) override;
    int         getIntInput(const std::string& prompt) override;
    double      getDoubleInput(const std::string& prompt) override;

    void showSamples(const std::vector<Sample>& samples) override;
    void showSample(const Sample& sample) override;
    void showOrders(const std::vector<Order>& orders) override;
    void showOrder(const Order& order) override;
    void showMessage(const std::string& msg) override;

private:
    static void printBorder(char c = '=');
};

} // namespace view
