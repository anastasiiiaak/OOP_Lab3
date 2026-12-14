//
//  Command.cpp
//  OOP3
//
//  Created by Анастасия Калегина on 14.12.2026.
#include "Commands.h"

std::string AddProductCommand::execute(ShopFacade& facade) {
    return facade.addProduct(type_, price_, qty_, weight_);
}

std::string SetPriceCommand::execute(ShopFacade& facade) {
    return facade.setProductPrice(productId_, newPrice_);
}

std::string ChangeQuantityCommand::execute(ShopFacade& facade) {
    return facade.changeProductQuantity(productId_, delta_);
}

std::string TransferProductCommand::execute(ShopFacade& facade) {
    return facade.transferProduct(productId_, fromWh_, toWh_);
}

std::string RemoveProductCommand::execute(ShopFacade& facade) {
    return facade.removeProduct(productId_);
}

std::string CreateOrderCommand::execute(ShopFacade& facade) {
    return facade.createOrder(client_, items_, deliveryType_, discounts_);
}

std::string ConfirmPaymentCommand::execute(ShopFacade& facade) {
    return facade.confirmPayment(orderId_);
}

std::string ShipOrderCommand::execute(ShopFacade& facade) {
    return facade.shipOrder(orderId_);
}

std::string ConfirmDeliveryCommand::execute(ShopFacade& facade) {
    return facade.confirmDelivery(orderId_);
}

std::string CancelOrderCommand::execute(ShopFacade& facade) {
    return facade.cancelOrder(orderId_);
}

std::string ShowProductsCommand::execute(ShopFacade& facade) { return facade.showProducts(); }
std::string ShowOrdersCommand::execute(ShopFacade& facade) { return facade.showOrders(); }
std::string ShowStatisticsCommand::execute(ShopFacade& facade) { return facade.showStatistics(); }
std::string ShowSettingsCommand::execute(ShopFacade& facade) { return facade.showSettings(); }
std::string HelpCommand::execute(ShopFacade& facade) { return facade.getHelp(); }
