#pragma once

#include <optional>
#include <string>
#include <utility>

namespace fds::services {

template <typename T>
struct ServiceResult {
    bool success{};
    std::string message;
    std::optional<T> data;

    static ServiceResult ok(T value, std::string msg = "ok") {
        return {true, std::move(msg), std::move(value)};
    }

    static ServiceResult fail(std::string msg) {
        return {false, std::move(msg), std::nullopt};
    }
};

template <>
struct ServiceResult<void> {
    bool success{};
    std::string message;

    static ServiceResult ok(std::string msg = "ok") {
        return {true, std::move(msg)};
    }

    static ServiceResult fail(std::string msg) {
        return {false, std::move(msg)};
    }
};

}  // namespace fds::services
