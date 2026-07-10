#pragma once

#include "domain/Models.h"

#include <filesystem>
#include <vector>

namespace fds::repositories {

class IOrderRepository {
public:
    virtual ~IOrderRepository() = default;
    [[nodiscard]] virtual std::vector<domain::Order> findAll() const = 0;
    virtual void saveAll(const std::vector<domain::Order>& orders) = 0;
};

class FileOrderRepository final : public IOrderRepository {
public:
    explicit FileOrderRepository(std::filesystem::path file);

    [[nodiscard]] std::vector<domain::Order> findAll() const override;
    void saveAll(const std::vector<domain::Order>& orders) override;

private:
    std::filesystem::path file_;
};

}  // namespace fds::repositories

