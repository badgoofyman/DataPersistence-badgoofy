#include "AppController.h"
#include <stdexcept>

namespace controller {

AppController::AppController(
    std::shared_ptr<IRepository<Sample>>  sampleRepo,
    std::shared_ptr<IRepository<Order>>   orderRepo,
    std::shared_ptr<view::IConsoleView>   view)
    : sampleRepo_(std::move(sampleRepo))
    , orderRepo_(std::move(orderRepo))
    , view_(std::move(view))
{}

// ── 메인 루프 ────────────────────────────────────────────────────────────────

void AppController::run() {
    int choice = -1;
    while (choice != 0) {
        view_->showMainMenu();
        choice = view_->getMenuChoice();
        switch (choice) {
        case 1: handleSampleMenu(); break;
        case 2: handleOrderMenu();  break;
        case 0: view_->showMessage("시스템을 종료합니다."); break;
        default: view_->showMessage("잘못된 입력입니다. 다시 선택하세요."); break;
        }
    }
}

void AppController::handleSampleMenu() {
    int choice = -1;
    while (choice != 0) {
        view_->showSampleMenu();
        choice = view_->getMenuChoice();
        switch (choice) {
        case 1: handleSampleCreate(); break;
        case 2: handleSampleList();   break;
        case 3: handleSampleFind();   break;
        case 4: handleSampleUpdate(); break;
        case 5: handleSampleDelete(); break;
        case 0: break;
        default: view_->showMessage("잘못된 입력입니다. 다시 선택하세요."); break;
        }
    }
}

void AppController::handleOrderMenu() {
    int choice = -1;
    while (choice != 0) {
        view_->showOrderMenu();
        choice = view_->getMenuChoice();
        switch (choice) {
        case 1: handleOrderCreate();       break;
        case 2: handleOrderList();         break;
        case 3: handleOrderFind();         break;
        case 4: handleOrderStatusUpdate(); break;
        case 5: handleOrderDelete();       break;
        case 0: break;
        default: view_->showMessage("잘못된 입력입니다. 다시 선택하세요."); break;
        }
    }
}

// ── 시료 CRUD ────────────────────────────────────────────────────────────────

void AppController::handleSampleCreate() {
    std::string id   = view_->getStringInput("  시료 ID (예: S-001): ");
    if (id.empty()) { view_->showMessage("ID를 입력해야 합니다."); return; }

    std::string name = view_->getStringInput("  이름: ");
    if (name.empty()) { view_->showMessage("이름을 입력해야 합니다."); return; }

    double apt   = view_->getDoubleInput("  평균 생산시간 (min/ea): ");
    double yield = view_->getDoubleInput("  수율 (0.0~1.0): ");
    int    stock = view_->getIntInput("  재고: ");

    try {
        sampleRepo_->save({id, name, apt, yield, stock});
        view_->showMessage("등록 완료: [" + id + "] " + name);
    } catch (const std::runtime_error& e) {
        view_->showMessage(std::string("오류: ") + e.what());
    }
}

void AppController::handleSampleList() {
    view_->showSamples(sampleRepo_->findAll());
}

void AppController::handleSampleFind() {
    std::string id = view_->getStringInput("  시료 ID: ");
    auto result = sampleRepo_->findById(id);
    if (!result.has_value()) {
        view_->showMessage("해당 ID의 시료를 찾을 수 없습니다: " + id);
        return;
    }
    view_->showSample(*result);
}

void AppController::handleSampleUpdate() {
    std::string id = view_->getStringInput("  수정할 시료 ID: ");
    auto result = sampleRepo_->findById(id);
    if (!result.has_value()) {
        view_->showMessage("해당 ID의 시료를 찾을 수 없습니다: " + id);
        return;
    }

    Sample updated = *result;
    int choice = -1;
    while (choice != 0) {
        view_->showSampleEditMenu(updated);
        choice = view_->getMenuChoice();
        switch (choice) {
        case 1: {
            std::string name = view_->getStringInput("  새 이름: ");
            if (!name.empty()) updated.name = name;
            break;
        }
        case 2:
            updated.avgProductionTime = view_->getDoubleInput("  새 생산시간 (min/ea): ");
            break;
        case 3:
            updated.yield = view_->getDoubleInput("  새 수율 (0.0~1.0): ");
            break;
        case 4:
            updated.stock = view_->getIntInput("  새 재고: ");
            break;
        case 0: break;
        default: view_->showMessage("잘못된 입력입니다."); break;
        }
    }

    try {
        sampleRepo_->update(updated);
        view_->showMessage("수정 완료: [" + id + "]");
    } catch (const std::runtime_error& e) {
        view_->showMessage(std::string("오류: ") + e.what());
    }
}

void AppController::handleSampleDelete() {
    std::string id = view_->getStringInput("  삭제할 시료 ID: ");
    try {
        sampleRepo_->remove(id);
        view_->showMessage("삭제 완료: " + id);
    } catch (const std::runtime_error& e) {
        view_->showMessage(std::string("오류: ") + e.what());
    }
}

// ── 주문 CRUD ────────────────────────────────────────────────────────────────

void AppController::handleOrderCreate() {
    std::string id = view_->getStringInput("  주문번호 (예: ORD-20260612-0001): ");
    if (id.empty()) { view_->showMessage("주문번호를 입력해야 합니다."); return; }

    std::string sampleId = view_->getStringInput("  시료 ID: ");
    if (sampleId.empty()) { view_->showMessage("시료 ID를 입력해야 합니다."); return; }

    std::string customer = view_->getStringInput("  고객명: ");
    if (customer.empty()) { view_->showMessage("고객명을 입력해야 합니다."); return; }

    int qty = view_->getIntInput("  주문 수량: ");

    try {
        orderRepo_->save({id, sampleId, customer, qty, OrderStatus::RESERVED});
        view_->showMessage("등록 완료: [" + id + "] 상태: RESERVED");
    } catch (const std::runtime_error& e) {
        view_->showMessage(std::string("오류: ") + e.what());
    }
}

void AppController::handleOrderList() {
    view_->showOrders(orderRepo_->findAll());
}

void AppController::handleOrderFind() {
    std::string id = view_->getStringInput("  주문번호: ");
    auto result = orderRepo_->findById(id);
    if (!result.has_value()) {
        view_->showMessage("해당 주문을 찾을 수 없습니다: " + id);
        return;
    }
    view_->showOrder(*result);
}

void AppController::handleOrderStatusUpdate() {
    std::string id = view_->getStringInput("  주문번호: ");
    auto result = orderRepo_->findById(id);
    if (!result.has_value()) {
        view_->showMessage("해당 주문을 찾을 수 없습니다: " + id);
        return;
    }

    view_->showOrder(*result);
    view_->showStatusMenu();
    int choice = view_->getMenuChoice();

    static const OrderStatus statusMap[] = {
        OrderStatus::RESERVED, OrderStatus::PRODUCING,
        OrderStatus::CONFIRMED, OrderStatus::RELEASE, OrderStatus::REJECTED
    };

    if (choice < 1 || choice > 5) {
        view_->showMessage("취소되었습니다.");
        return;
    }

    Order updated = *result;
    updated.status = statusMap[choice - 1];

    try {
        orderRepo_->update(updated);
        view_->showMessage("상태 변경 완료: " + id + " → " + orderStatusToString(updated.status));
    } catch (const std::runtime_error& e) {
        view_->showMessage(std::string("오류: ") + e.what());
    }
}

void AppController::handleOrderDelete() {
    std::string id = view_->getStringInput("  삭제할 주문번호: ");
    try {
        orderRepo_->remove(id);
        view_->showMessage("삭제 완료: " + id);
    } catch (const std::runtime_error& e) {
        view_->showMessage(std::string("오류: ") + e.what());
    }
}

} // namespace controller
