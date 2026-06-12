#include "ConsoleView.h"
#include <iostream>
#include <iomanip>
#include <limits>
#include <string>

namespace view {

static constexpr int BORDER_WIDTH = 29;

void ConsoleView::printBorder(char c) {
    std::cout << std::string(BORDER_WIDTH, c) << '\n';
}

// ── 메뉴 출력 ────────────────────────────────────────────────────────────────

void ConsoleView::showMainMenu() {
    std::cout << '\n';
    printBorder('=');
    std::cout << "     DataPersistence PoC\n";
    printBorder('=');
    std::cout << "  [1] 시료 관리\n";
    std::cout << "  [2] 주문 관리\n";
    std::cout << "  [0] 종료\n";
    printBorder('-');
    std::cout << "선택: ";
}

void ConsoleView::showSampleMenu() {
    std::cout << '\n';
    printBorder('=');
    std::cout << "        시료 관리\n";
    printBorder('=');
    std::cout << "  [1] 시료 등록\n";
    std::cout << "  [2] 시료 목록 조회\n";
    std::cout << "  [3] ID로 시료 검색\n";
    std::cout << "  [4] 시료 수정\n";
    std::cout << "  [5] 시료 삭제\n";
    std::cout << "  [0] 돌아가기\n";
    printBorder('-');
    std::cout << "선택: ";
}

void ConsoleView::showSampleEditMenu(const Sample& s) {
    std::cout << '\n';
    printBorder('=');
    std::cout << "  시료 수정 - " << s.id << '\n';
    printBorder('=');
    std::cout << "  현재값:\n";
    std::cout << "    이름     : " << s.name << '\n';
    std::cout << "    생산시간 : " << s.avgProductionTime << " min/ea\n";
    std::cout << "    수율     : " << s.yield << '\n';
    std::cout << "    재고     : " << s.stock << '\n';
    printBorder('-');
    std::cout << "  [1] 이름 수정\n";
    std::cout << "  [2] 생산시간 수정\n";
    std::cout << "  [3] 수율 수정\n";
    std::cout << "  [4] 재고 수정\n";
    std::cout << "  [0] 저장 완료\n";
    printBorder('-');
    std::cout << "선택: ";
}

void ConsoleView::showOrderMenu() {
    std::cout << '\n';
    printBorder('=');
    std::cout << "        주문 관리\n";
    printBorder('=');
    std::cout << "  [1] 주문 등록\n";
    std::cout << "  [2] 주문 목록 조회\n";
    std::cout << "  [3] ID로 주문 검색\n";
    std::cout << "  [4] 주문 상태 변경\n";
    std::cout << "  [5] 주문 삭제\n";
    std::cout << "  [0] 돌아가기\n";
    printBorder('-');
    std::cout << "선택: ";
}

void ConsoleView::showStatusMenu() {
    std::cout << '\n';
    printBorder('=');
    std::cout << "      주문 상태 변경\n";
    printBorder('=');
    std::cout << "  [1] RESERVED\n";
    std::cout << "  [2] PRODUCING\n";
    std::cout << "  [3] CONFIRMED\n";
    std::cout << "  [4] RELEASE\n";
    std::cout << "  [5] REJECTED\n";
    std::cout << "  [0] 취소\n";
    printBorder('-');
    std::cout << "선택: ";
}

// ── 입력 처리 ────────────────────────────────────────────────────────────────

int ConsoleView::getMenuChoice() {
    int choice = -1;
    std::cin >> choice;
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
    return choice;
}

std::string ConsoleView::getStringInput(const std::string& prompt) {
    std::cout << prompt;
    std::string value;
    std::getline(std::cin, value);
    return value;
}

int ConsoleView::getIntInput(const std::string& prompt) {
    while (true) {
        std::cout << prompt;
        int value;
        if (std::cin >> value) {
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            return value;
        }
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        showMessage("숫자를 입력하세요.");
    }
}

double ConsoleView::getDoubleInput(const std::string& prompt) {
    while (true) {
        std::cout << prompt;
        double value;
        if (std::cin >> value) {
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            return value;
        }
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        showMessage("숫자를 입력하세요.");
    }
}

// ── 데이터 출력 ──────────────────────────────────────────────────────────────

void ConsoleView::showSamples(const std::vector<Sample>& samples) {
    if (samples.empty()) {
        showMessage("(등록된 시료 없음)");
        return;
    }
    std::cout << '\n';
    std::cout << "  ID       이름                 생산시간  수율   재고\n";
    std::cout << "  -------- -------------------- -------- ------ ------\n";
    for (const auto& s : samples) {
        std::cout << "  "
                  << std::left  << std::setw(8)  << s.id
                  << "  "
                  << std::left  << std::setw(20) << s.name
                  << std::right << std::setw(6)  << s.avgProductionTime
                  << "  "
                  << std::setw(6) << s.yield
                  << "  "
                  << std::setw(6) << s.stock
                  << '\n';
    }
}

void ConsoleView::showSample(const Sample& s) {
    std::cout << '\n';
    std::cout << "  ID       : " << s.id << '\n';
    std::cout << "  이름     : " << s.name << '\n';
    std::cout << "  생산시간 : " << s.avgProductionTime << " min/ea\n";
    std::cout << "  수율     : " << s.yield << '\n';
    std::cout << "  재고     : " << s.stock << '\n';
}

void ConsoleView::showOrders(const std::vector<Order>& orders) {
    if (orders.empty()) {
        showMessage("(등록된 주문 없음)");
        return;
    }
    std::cout << '\n';
    std::cout << "  주문번호               시료ID    고객명       수량   상태\n";
    std::cout << "  ---------------------- -------- ------------ ------ ----------\n";
    for (const auto& o : orders) {
        std::cout << "  "
                  << std::left  << std::setw(22) << o.id
                  << "  "
                  << std::setw(8)  << o.sampleId
                  << "  "
                  << std::setw(12) << o.customerName
                  << "  "
                  << std::right << std::setw(6) << o.quantity
                  << "  "
                  << orderStatusToString(o.status)
                  << '\n';
    }
}

void ConsoleView::showOrder(const Order& o) {
    std::cout << '\n';
    std::cout << "  주문번호 : " << o.id << '\n';
    std::cout << "  시료 ID  : " << o.sampleId << '\n';
    std::cout << "  고객명   : " << o.customerName << '\n';
    std::cout << "  수량     : " << o.quantity << '\n';
    std::cout << "  상태     : " << orderStatusToString(o.status) << '\n';
}

void ConsoleView::showMessage(const std::string& msg) {
    std::cout << "  >> " << msg << '\n';
}

} // namespace view
