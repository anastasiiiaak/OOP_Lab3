//
//  main.cpp
//  OOP3
//
//  Created by Анастасия Калегина on 14.12.2026.
#include <iostream>
#include <string>
#include <vector>
#include "OrderMediator.h"
#include "ShopFacade.h"
#include "CommandParserChain.h"

void executeLine(CommandHandler& chain, ShopFacade& facade, const std::string& line) {
    std::cout << "\n> " << line << std::endl;
    try {
        auto cmd = chain.handle(line);
        if (cmd) {
            std::string result = cmd->execute(facade);
            std::cout << "[OK] " << result << std::endl;
        }
    } catch (const std::exception& e) {
        std::cout << "[ОШИБКА] " << e.what() << std::endl;
    }
}

void runAcceptanceScenarios() {
    std::cout << "   АВТОМАТИЧЕСКАЯ ПРОВЕРКА ПРИЁМОЧНЫХ СЦЕНАРИЕВ ИНТЕГРАЦИИ (ЛР №3)  \n";

    OrderMediator mediator(50, 20);
    ShopFacade facade(mediator);
    auto chain = buildDefaultCommandChain();

    std::cout << "\n--- СЦЕНАРИЙ 1: Настройки, фабрики, склад, итератор, глубокая копия и перенос ---\n";
    executeLine(*chain, facade, "show settings");
    executeLine(*chain, facade, "add product smartphone 500.00 3 0.2"); // ID 1
    executeLine(*chain, facade, "add product milk 1.50 10 1.0");       // ID 2
    executeLine(*chain, facade, "add product jacket 120.00 2 0.8");    // ID 3

    Warehouse copyWh = mediator.getMainWarehouse();
    copyWh.findById(1)->changeQuantity(-1);
    std::cout << "[ПРОВЕРКА КОПИИ СКЛАДА ЛР1] Оригинал ID 1: "
              << mediator.getMainWarehouse().findById(1)->getQuantity().getValue()
              << " шт., Копия ID 1: " << copyWh.findById(1)->getQuantity().getValue() << " шт.\n";

    executeLine(*chain, facade, "transfer product 3 main backup");
    executeLine(*chain, facade, "show products");

    std::cout << "\n--- СЦЕНАРИЙ 2: Резервирование, конкурентный заказ и фиксация цены после оплаты ---\n";
    executeLine(*chain, facade, "create order \"Иван\" 1:2 courier discount10 cashback5");
    executeLine(*chain, facade, "create order \"Мария\" 1:2 pickup");
    executeLine(*chain, facade, "show products");

    executeLine(*chain, facade, "confirm payment 1");
    executeLine(*chain, facade, "set price 1 999.00");
    executeLine(*chain, facade, "show orders");

    std::cout << "\n--- СЦЕНАРИЙ 3: Повторная оплата, отправка, подтверждение доставки и отмена ---\n";
    executeLine(*chain, facade, "confirm payment 1");
    executeLine(*chain, facade, "ship order 1");
    executeLine(*chain, facade, "confirm delivery 1");

    executeLine(*chain, facade, "create order \"Ольга\" 2:4 pickup");
    executeLine(*chain, facade, "confirm payment 2");
    executeLine(*chain, facade, "show statistics");
    executeLine(*chain, facade, "cancel order 2");
    executeLine(*chain, facade, "cancel order 2");
    executeLine(*chain, facade, "show products");
    executeLine(*chain, facade, "show statistics");

    std::cout << "\n--- СЦЕНАРИЙ 4: Проверка DeliveryProxy (недоступная доставка и актуальный кеш) ---\n";
    executeLine(*chain, facade, "add product laptop 800.00 5 15.0"); // ID 4
    // Попытка создать заказ с Почтой (лимит 10 кг) для товара 15 кг -> сразу понятный отказ без резерва
    executeLine(*chain, facade, "create order \"Петр\" 4:1 post");

    // Создаём заказ #3 с курьером (лимит 20 кг), оплачиваем, затем служба доставки становится недоступной перед отправкой
    executeLine(*chain, facade, "create order \"Петр\" 4:1 courier");
    executeLine(*chain, facade, "confirm payment 3");
    if (Order* ord3 = mediator.getOrderManager().findById(3)) {
        if (auto* proxyPtr = dynamic_cast<DeliveryProxy*>(ord3->getDeliveryMutable())) {
            proxyPtr->setForceUnavailable(true);
        }
    }
    // Отправка отклоняется, статус остаётся PAID, резерв не теряется
    executeLine(*chain, facade, "ship order 3");
    executeLine(*chain, facade, "show orders");

    DeliveryProxy proxy(std::make_unique<CourierDelivery>());
    Order testOrder(99, "ТестКеша");
    testOrder.addItem(2, std::make_unique<Milk>(150, 1, 1.0), 1);
    proxy.getCost(testOrder);
    proxy.getCost(testOrder);
    testOrder.addItem(2, std::make_unique<Milk>(150, 1, 1.0), 2);
    proxy.getCost(testOrder);
    std::cout << "[ПРОВЕРКА DELIVERY PROXY ЛР2] Попаданий в кеш: " << proxy.getCacheHits() << " (ожидалось 1)\n";

    std::cout << "\n--- СЦЕНАРИЙ 5:  защита от некорректного ввода ---\n";
    executeLine(*chain, facade, "create order \"Анна\" 2:2,1:5 courier");
    executeLine(*chain, facade, "remove product 4");
    executeLine(*chain, facade, "fly to moon");
    executeLine(*chain, facade, "add product smartphone -500 2 0.2");
    executeLine(*chain, facade, "confirm payment 999");

    std::cout << "   АВТОМАТИЧЕСКИЕ СЦЕНАРИИ ЗАВЕРШЕНЫ. ВВЕДИТЕ КОМАНДУ ИЛИ 'help'    \n";
}

int main() {
    setlocale(LC_ALL, "Russian");

    runAcceptanceScenarios();

    OrderMediator interactiveMediator(50, 20);
    ShopFacade interactiveFacade(interactiveMediator);
    auto chain = buildDefaultCommandChain();

    std::string input;
    while (true) {
        std::cout << "\nshop> ";
        if (!std::getline(std::cin, input)) break;
        if (input == "exit" || input == "quit") {
            std::cout << "Выход из программы.\n";
            break;
        }
        if (input.empty()) continue;

        try {
            auto cmd = chain->handle(input);
            if (cmd) {
                std::cout << cmd->execute(interactiveFacade) << std::endl;
            }
        } catch (const std::exception& e) {
            std::cout << "[ОШИБКА] " << e.what() << std::endl;
        }
    }

    return 0;
}
