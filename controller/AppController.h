#pragma once
#include <memory>
#include "../repository/IRepository.h"
#include "../model/Sample.h"
#include "../model/Order.h"
#include "../view/IConsoleView.h"

namespace controller {

class AppController {
public:
    AppController(
        std::shared_ptr<IRepository<Sample>>   sampleRepo,
        std::shared_ptr<IRepository<Order>>    orderRepo,
        std::shared_ptr<view::IConsoleView>    view);

    void run();
    void handleSampleMenu();
    void handleOrderMenu();

private:
    void handleSampleCreate();
    void handleSampleList();
    void handleSampleFind();
    void handleSampleUpdate();
    void handleSampleDelete();

    void handleOrderCreate();
    void handleOrderList();
    void handleOrderFind();
    void handleOrderStatusUpdate();
    void handleOrderDelete();

    std::shared_ptr<IRepository<Sample>>  sampleRepo_;
    std::shared_ptr<IRepository<Order>>   orderRepo_;
    std::shared_ptr<view::IConsoleView>   view_;
};

} // namespace controller
