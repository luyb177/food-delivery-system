#pragma once

#include "domain/Models.h"

#include <filesystem>
#include <vector>

namespace fds::repositories {

class IAddressRepository {
public:
    virtual ~IAddressRepository() = default;
    [[nodiscard]] virtual std::vector<domain::Address> findAll() const = 0;
    virtual void saveAll(const std::vector<domain::Address>& addresses) = 0;
};

class FileAddressRepository final : public IAddressRepository {
public:
    explicit FileAddressRepository(std::filesystem::path file);

    [[nodiscard]] std::vector<domain::Address> findAll() const override;
    void saveAll(const std::vector<domain::Address>& addresses) override;

private:
    std::filesystem::path file_;
};

}  // namespace fds::repositories

