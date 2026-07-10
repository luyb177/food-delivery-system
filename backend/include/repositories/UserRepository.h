#pragma once

#include "domain/Models.h"

#include <filesystem>
#include <vector>

namespace fds::repositories {

class IUserRepository {
public:
    virtual ~IUserRepository() = default;
    [[nodiscard]] virtual std::vector<domain::User> findAll() const = 0;
    virtual void saveAll(const std::vector<domain::User>& users) = 0;
};

class FileUserRepository final : public IUserRepository {
public:
    explicit FileUserRepository(std::filesystem::path file);

    [[nodiscard]] std::vector<domain::User> findAll() const override;
    void saveAll(const std::vector<domain::User>& users) override;

private:
    std::filesystem::path file_;
};

}  // namespace fds::repositories

