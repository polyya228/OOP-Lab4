#include "LoggingProxy.h"
#include "Loggers.h"
#include "Formatters.h"
#include <stdexcept>

LoggingProxy::LoggingProxy(std::unique_ptr<ILogger> logger,
    std::shared_ptr<ILogFormatter> formatter)
    : currentLogger_(std::move(logger)), formatter_(std::move(formatter)) {
    if (!formatter_) {
        formatter_ = std::make_shared<TextFormatter>();
    }
    if (!currentLogger_) {
        currentLogger_ = std::make_unique<NullLogger>();
    }
    currentLogger_->setFormatter(formatter_);
}

void LoggingProxy::log(const LogEvent& event) {
    if (!currentLogger_) return;
    if (formatter_) {
        std::string formatted = formatter_->format(event);
        currentLogger_->logRaw(formatted);
    }
    else {
        currentLogger_->log(event);
    }
}

void LoggingProxy::setLogger(std::unique_ptr<ILogger> logger) {
    if (!logger) {
        throw std::invalid_argument("Передан пустой указатель на логгер.");
    }
    logger->setFormatter(formatter_);
    currentLogger_ = std::move(logger);
}

void LoggingProxy::setFormatter(std::shared_ptr<ILogFormatter> formatter) {
    if (!formatter) {
        throw std::invalid_argument("Передан пустой указатель на форматтер.");
    }
    formatter_ = std::move(formatter);
    if (currentLogger_) {
        currentLogger_->setFormatter(formatter_);
    }
}

void LoggingProxy::setLoggerFromString(const std::string& type, const std::string& filePath) {
    if (type == "console") {
        setLogger(std::make_unique<ConsoleLogger>());
    }
    else if (type == "file") {
        if (filePath.empty()) {
            throw std::invalid_argument("Для файлового логгера необходимо указать путь к файлу.");
        }
        setLogger(std::make_unique<FileLogger>(filePath));
    }
    else if (type == "null") {
        setLogger(std::make_unique<NullLogger>());
    }
    else {
        throw std::invalid_argument("Неизвестный тип логгера: " + type);
    }
}

void LoggingProxy::setFormatterFromString(const std::string& formatName) {
    setFormatter(createFormatter(formatName));
}