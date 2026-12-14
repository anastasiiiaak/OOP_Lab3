//
//  CommandParserChain.cpp
//  OOP3
//
//  Created by Анастасия Калегина on 14.12.2026.
#include "CommandParserChain.h"
#include <sstream>
#include <stdexcept>
#include <cmath>
#include <cctype>

std::vector<std::string> CommandHandler::tokenize(const std::string& input) {
    std::vector<std::string> tokens;
    std::string current;
    bool inQuotes = false;

    for (size_t i = 0; i < input.size(); ++i) {
        char c = input[i];
        if (c == '"') {
            inQuotes = !inQuotes;
        } else if (std::isspace(static_cast<unsigned char>(c)) && !inQuotes) {
            if (!current.empty()) {
                tokens.push_back(current);
                current.clear();
            }
        } else {
            current += c;
        }
    }
    if (inQuotes) {
        throw std::invalid_argument("Ошибка синтаксиса: незакрытая кавычка в команде");
    }
    if (!current.empty()) {
        tokens.push_back(current);
    }
    return tokens;
}

Price CommandHandler::parseRublesToPrice(const std::string& str) {
    size_t pos = 0;
    double rubles = 0.0;
    try {
        rubles = std::stod(str, &pos);
    } catch (...) {
        throw std::invalid_argument("Некорректный формат цены '" + str + "' (ожидалось число в рублях, например 1000.50)");
    }
    if (pos != str.size() || rubles < 0.0) {
        throw std::invalid_argument("Цена должна быть неотрицательным числом: '" + str + "'");
    }
    std::int64_t kopecks = std::llround(rubles * 100.0);
    return Price(kopecks);
}

int CommandHandler::parseIntStrict(const std::string& str, const std::string& fieldName) {
    size_t pos = 0;
    int val = 0;
    try {
        val = std::stoi(str, &pos);
    } catch (...) {
        throw std::invalid_argument("Некорректное целое число для поля '" + fieldName + "': '" + str + "'");
    }
    if (pos != str.size()) {
        throw std::invalid_argument("Лишние символы в поле '" + fieldName + "': '" + str + "'");
    }
    return val;
}

double CommandHandler::parseDoubleStrict(const std::string& str, const std::string& fieldName) {
    size_t pos = 0;
    double val = 0.0;
    try {
        val = std::stod(str, &pos);
    } catch (...) {
        throw std::invalid_argument("Некорректное вещественное число для поля '" + fieldName + "': '" + str + "'");
    }
    if (pos != str.size()) {
        throw std::invalid_argument("Лишние символы в поле '" + fieldName + "': '" + str + "'");
    }
    return val;
}

std::unique_ptr<ICommand> CommandHandler::handle(const std::string& rawInput) {
    auto tokens = tokenize(rawInput);
    if (tokens.empty()) return nullptr;

    auto cmd = tryParse(tokens);
    if (cmd) return cmd;

    if (next_) return next_->handle(rawInput);

    throw std::invalid_argument("Неизвестная команда: '" + tokens.at(0) + "'. Введите 'help' для списка команд.");
}

std::unique_ptr<ICommand> SystemCommandHandler::tryParse(const std::vector<std::string>& tokens) {
    if (tokens.at(0) == "help") {
        if (tokens.size() != 1) throw std::invalid_argument("Команда 'help' не принимает аргументов");
        return std::make_unique<HelpCommand>();
    }
    if (tokens.at(0) == "show") {
        if (tokens.size() != 2) {
            throw std::invalid_argument("Неверные аргументы для 'show'. Используйте: show products | show orders | show statistics | show settings");
        }
        if (tokens.at(1) == "products")   return std::make_unique<ShowProductsCommand>();
        if (tokens.at(1) == "orders")     return std::make_unique<ShowOrdersCommand>();
        if (tokens.at(1) == "statistics") return std::make_unique<ShowStatisticsCommand>();
        if (tokens.at(1) == "settings")   return std::make_unique<ShowSettingsCommand>();
        throw std::invalid_argument("Неизвестный объект просмотра '" + tokens.at(1) + "'. Доступны: products, orders, statistics, settings");
    }
    return nullptr;
}

std::unique_ptr<ICommand> ProductCommandHandler::tryParse(const std::vector<std::string>& tokens) {
    if (tokens.size() >= 2 && tokens.at(0) == "add" && tokens.at(1) == "product") {
        if (tokens.size() != 6) {
            throw std::invalid_argument("Неверные аргументы: add product <type> <price_rub> <qty> <weight>");
        }
        std::string type = tokens.at(2);
        Price price = parseRublesToPrice(tokens.at(3));
        int qty = parseIntStrict(tokens.at(4), "qty");
        double weight = parseDoubleStrict(tokens.at(5), "weight");
        return std::make_unique<AddProductCommand>(type, price, qty, weight);
    }

    if (tokens.size() >= 2 && tokens.at(0) == "set" && tokens.at(1) == "price") {
        if (tokens.size() != 4) {
            throw std::invalid_argument("Неверные аргументы: set price <id> <price_rub>");
        }
        int id = parseIntStrict(tokens.at(2), "id");
        Price price = parseRublesToPrice(tokens.at(3));
        return std::make_unique<SetPriceCommand>(id, price);
    }

    if (tokens.size() >= 2 && tokens.at(0) == "change" && tokens.at(1) == "qty") {
        if (tokens.size() != 4) {
            throw std::invalid_argument("Неверные аргументы: change qty <id> <delta>");
        }
        int id = parseIntStrict(tokens.at(2), "id");
        int delta = parseIntStrict(tokens.at(3), "delta");
        return std::make_unique<ChangeQuantityCommand>(id, delta);
    }

    if (tokens.size() >= 2 && tokens.at(0) == "transfer" && tokens.at(1) == "product") {
        if (tokens.size() != 5) {
            throw std::invalid_argument("Неверные аргументы: transfer product <id> <from_wh> <to_wh>");
        }
        int id = parseIntStrict(tokens.at(2), "id");
        return std::make_unique<TransferProductCommand>(id, tokens.at(3), tokens.at(4));
    }

    if (tokens.size() >= 2 && tokens.at(0) == "remove" && tokens.at(1) == "product") {
        if (tokens.size() != 3) {
            throw std::invalid_argument("Неверные аргументы: remove product <id>");
        }
        int id = parseIntStrict(tokens.at(2), "id");
        return std::make_unique<RemoveProductCommand>(id);
    }

    if (tokens.at(0) == "add" || tokens.at(0) == "set" || tokens.at(0) == "change" ||
        tokens.at(0) == "transfer" || tokens.at(0) == "remove") {
        throw std::invalid_argument("Неполная или неверная товарная команда '" + tokens.at(0) + "'. Введите 'help'.");
    }

    return nullptr;
}

std::unique_ptr<ICommand> OrderCommandHandler::tryParse(const std::vector<std::string>& tokens) {
    if (tokens.size() >= 2 && tokens.at(0) == "create" && tokens.at(1) == "order") {
        if (tokens.size() < 5) {
            throw std::invalid_argument("Неверные аргументы: create order <client> <id:qty,...> <delivery> [discounts...]");
        }
        std::string client = tokens.at(2);
        std::string itemsRaw = tokens.at(3);
        std::string deliveryType = tokens.at(4);

        std::vector<std::pair<int, int>> items;
        std::stringstream ss(itemsRaw);
        std::string pairToken;
        while (std::getline(ss, pairToken, ',')) {
            size_t colon = pairToken.find(':');
            if (colon == std::string::npos || colon == 0 || colon + 1 >= pairToken.size()) {
                throw std::invalid_argument("Неверный формат позиции заказа '" + pairToken + "' (ожидалось <id>:<qty>)");
            }
            int id = parseIntStrict(pairToken.substr(0, colon), "productId");
            int qty = parseIntStrict(pairToken.substr(colon + 1), "quantity");
            items.emplace_back(id, qty);
        }

        std::vector<std::string> discounts;
        for (size_t i = 5; i < tokens.size(); ++i) {
            discounts.push_back(tokens.at(i));
        }
        return std::make_unique<CreateOrderCommand>(client, std::move(items), deliveryType, std::move(discounts));
    }

    if (tokens.size() >= 2 && tokens.at(0) == "confirm" && tokens.at(1) == "payment") {
        if (tokens.size() != 3) {
            throw std::invalid_argument("Неверные аргументы: confirm payment <orderId>");
        }
        int orderId = parseIntStrict(tokens.at(2), "orderId");
        return std::make_unique<ConfirmPaymentCommand>(orderId);
    }

    if (tokens.size() >= 2 && tokens.at(0) == "confirm" && tokens.at(1) == "delivery") {
        if (tokens.size() != 3) {
            throw std::invalid_argument("Неверные аргументы: confirm delivery <orderId>");
        }
        int orderId = parseIntStrict(tokens.at(2), "orderId");
        return std::make_unique<ConfirmDeliveryCommand>(orderId);
    }

    if (tokens.size() >= 2 && tokens.at(0) == "ship" && tokens.at(1) == "order") {
        if (tokens.size() != 3) {
            throw std::invalid_argument("Неверные аргументы: ship order <orderId>");
        }
        int orderId = parseIntStrict(tokens.at(2), "orderId");
        return std::make_unique<ShipOrderCommand>(orderId);
    }

    if (tokens.size() >= 2 && tokens.at(0) == "cancel" && tokens.at(1) == "order") {
        if (tokens.size() != 3) {
            throw std::invalid_argument("Неверные аргументы: cancel order <orderId>");
        }
        int orderId = parseIntStrict(tokens.at(2), "orderId");
        return std::make_unique<CancelOrderCommand>(orderId);
    }

    if (tokens.at(0) == "create" || tokens.at(0) == "confirm" || tokens.at(0) == "ship" || tokens.at(0) == "cancel") {
        throw std::invalid_argument("Неполная или неверная команда заказа '" + tokens.at(0) + "'. Введите 'help'.");
    }

    return nullptr;
}

std::unique_ptr<CommandHandler> buildDefaultCommandChain() {
    auto sysHandler = std::make_unique<SystemCommandHandler>();
    auto prodHandler = std::make_unique<ProductCommandHandler>();
    auto ordHandler = std::make_unique<OrderCommandHandler>();

    prodHandler->setNext(std::move(ordHandler));
    sysHandler->setNext(std::move(prodHandler));
    return sysHandler;
}
