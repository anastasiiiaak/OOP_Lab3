
//
//  CommandParserChain.h.h
//  OOP3
//
//  Created by Анастасия Калегина on 14.12.2026.
#pragma once
#include <string>
#include <vector>
#include <memory>
#include "Commands.h"

class CommandHandler {
protected:
    std::unique_ptr<CommandHandler> next_;

    static std::vector<std::string> tokenize(const std::string& input);
    static Price parseRublesToPrice(const std::string& str);
    static int parseIntStrict(const std::string& str, const std::string& fieldName);
    static double parseDoubleStrict(const std::string& str, const std::string& fieldName);

public:
    virtual ~CommandHandler() = default;

    CommandHandler* setNext(std::unique_ptr<CommandHandler> next) {
        next_ = std::move(next);
        return next_.get();
    }

    std::unique_ptr<ICommand> handle(const std::string& rawInput);

protected:
    virtual std::unique_ptr<ICommand> tryParse(const std::vector<std::string>& tokens) = 0;
};

class SystemCommandHandler : public CommandHandler {
protected:
    std::unique_ptr<ICommand> tryParse(const std::vector<std::string>& tokens) override;
};

class ProductCommandHandler : public CommandHandler {
protected:
    std::unique_ptr<ICommand> tryParse(const std::vector<std::string>& tokens) override;
};

class OrderCommandHandler : public CommandHandler {
protected:
    std::unique_ptr<ICommand> tryParse(const std::vector<std::string>& tokens) override;
};

std::unique_ptr<CommandHandler> buildDefaultCommandChain();
