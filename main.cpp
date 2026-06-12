#include <windows.h>
#include <memory>
#ifdef _DEBUG
#include <gtest/gtest.h>
#endif
#include "model/Sample.h"
#include "model/Order.h"
#include "repository/JsonRepository.h"
#include "view/ConsoleView.h"
#include "controller/AppController.h"

static const std::string SAMPLES_FILE = "data/samples.json";
static const std::string ORDERS_FILE  = "data/orders.json";

int main(int argc, char* argv[]) {
    SetConsoleOutputCP(CP_UTF8);
    SetConsoleCP(CP_UTF8);

#ifdef _DEBUG
    std::cout << "\n";
    ::testing::InitGoogleTest(&argc, argv);
    return RUN_ALL_TESTS();
#else
    auto sampleRepo = std::make_shared<JsonRepository<Sample>>(SAMPLES_FILE);
    auto orderRepo = std::make_shared<JsonRepository<Order>>(ORDERS_FILE);
    auto view = std::make_shared<view::ConsoleView>();

    controller::AppController app(sampleRepo, orderRepo, view);
    app.run();
    return 0;
#endif
}
