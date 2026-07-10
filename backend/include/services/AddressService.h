#pragma once

#include "domain/Models.h"
#include "repositories/AddressRepository.h"
#include "services/ServiceResult.h"

#include <memory>
#include <vector>

namespace fds::services {

class IAddressService {
public:
    virtual ~IAddressService() = default;
    [[nodiscard]] virtual std::vector<domain::Address> listByUser(int userId) const = 0;
    virtual ServiceResult<domain::Address> add(int userId,
                                               const std::string& receiver,
                                               const std::string& phone,
                                               const std::string& detail) = 0;
    virtual ServiceResult<domain::Address> update(int userId, int addressId,
                                                   const std::string& receiver,
                                                   const std::string& phone,
                                                   const std::string& detail) = 0;
    virtual ServiceResult<void> remove(int userId, int addressId) = 0;
};

class AddressService final : public IAddressService {
public:
    explicit AddressService(std::shared_ptr<repositories::IAddressRepository> addresses);

    [[nodiscard]] std::vector<domain::Address> listByUser(int userId) const override;
    ServiceResult<domain::Address> add(int userId,
                                       const std::string& receiver,
                                       const std::string& phone,
                                       const std::string& detail) override;
    ServiceResult<domain::Address> update(int userId, int addressId,
                                          const std::string& receiver,
                                          const std::string& phone,
                                          const std::string& detail) override;
    ServiceResult<void> remove(int userId, int addressId) override;

private:
    [[nodiscard]] int nextAddressId() const;

    std::shared_ptr<repositories::IAddressRepository> addresses_;
};

}  // namespace fds::services
