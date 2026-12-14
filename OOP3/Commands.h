//
//  Command.h
//  OOP3
//
//  Created by Анастасия Калегина on 14.12.2026.
#pragma once
#include <string>
#include <vector>
#include <utility>
#include "ShopFacade.h"

class ICommand {
public:
    virtual ~ICommand() = default;
    virtual std::string execute(ShopFacade& facade) = 0;
};

class AddProductCommand : public ICommand {
    std::string type_;
    Price price_;
    int qty_;
    double weight_;
public:
    AddProductCommand(std::string type, Price price, int qty, double weight)
        : type_(std::move(type)), price_(price), qty_(qty), weight_(weight) {}
    std::string execute(ShopFacade& facade) override;
};

class SetPriceCommand : public ICommand {
    int productId_;
    Price newPrice_;
public:
    SetPriceCommand(int productId, Price newPrice) : productId_(productId), newPrice_(newPrice) {}
    std::string execute(ShopFacade& facade) override;
};

class ChangeQuantityCommand : public ICommand {
    int productId_;
    int delta_;
public:
    ChangeQuantityCommand(int productId, int delta) : productId_(productId), delta_(delta) {}
    std::string execute(ShopFacade& facade) override;
};

class TransferProductCommand : public ICommand {
    int productId_;
    std::string fromWh_, toWh_;
public:
    TransferProductCommand(int productId, std::string fromWh, std::string toWh)
        : productId_(productId), fromWh_(std::move(fromWh)), toWh_(std::move(toWh)) {}
    std::string execute(ShopFacade& facade) override;
};

class RemoveProductCommand : public ICommand {
    int productId_;
public:
    explicit RemoveProductCommand(int productId) : productId_(productId) {}
    std::string execute(ShopFacade& facade) override;
};

class CreateOrderCommand : public ICommand {
    std::string client_;
    std::vector<std::pair<int, int>> items_;
    std::string deliveryType_;
    std::vector<std::string> discounts_;
public:
    CreateOrderCommand(std::string client, std::vector<std::pair<int, int>> items,
                       std::string deliveryType, std::vector<std::string> discounts)
        : client_(std::move(client)), items_(std::move(items)),
          deliveryType_(std::move(deliveryType)), discounts_(std::move(discounts)) {}
    std::string execute(ShopFacade& facade) override;
};

class ConfirmPaymentCommand : public ICommand {
    int orderId_;
public:
    explicit ConfirmPaymentCommand(int orderId) : orderId_(orderId) {}
    std::string execute(ShopFacade& facade) override;
};

class ShipOrderCommand : public ICommand {
    int orderId_;
public:
    explicit ShipOrderCommand(int orderId) : orderId_(orderId) {}
    std::string execute(ShopFacade& facade) override;
};

class ConfirmDeliveryCommand : public ICommand {
    int orderId_;
public:
    explicit ConfirmDeliveryCommand(int orderId) : orderId_(orderId) {}
    std::string execute(ShopFacade& facade) override;
};

class CancelOrderCommand : public ICommand {
    int orderId_;
public:
    explicit CancelOrderCommand(int orderId) : orderId_(orderId) {}
    std::string execute(ShopFacade& facade) override;
};

class ShowProductsCommand : public ICommand {
public:
    std::string execute(ShopFacade& facade) override;
};

class ShowOrdersCommand : public ICommand {
public:
    std::string execute(ShopFacade& facade) override;
};

class ShowStatisticsCommand : public ICommand {
public:
    std::string execute(ShopFacade& facade) override;
};

class ShowSettingsCommand : public ICommand {
public:
    std::string execute(ShopFacade& facade) override;
};

class HelpCommand : public ICommand {
public:
    std::string execute(ShopFacade& facade) override;
};
