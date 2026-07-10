#include "services/AddressService.h"

#include "utils/StringUtils.h"

#include <algorithm>

namespace fds::services {

AddressService::AddressService(std::shared_ptr<repositories::IAddressRepository> addresses)
    : addresses_(std::move(addresses)) {}

std::vector<domain::Address> AddressService::listByUser(int userId) const {
    std::vector<domain::Address> result;
    for (const auto& address : addresses_->findAll()) {
        if (address.userId == userId) {
            result.push_back(address);
        }
    }
    return result;
}

ServiceResult<domain::Address> AddressService::add(int userId,
                                                   const std::string& receiver,
                                                   const std::string& phone,
                                                   const std::string& detail) {
    domain::Address address;
    address.id = nextAddressId();
    address.userId = userId;
    address.receiver = utils::trim(receiver);
    address.phone = utils::trim(phone);
    address.detail = utils::trim(detail);
    if (address.receiver.empty() || address.phone.empty() || address.detail.empty()) {
        return ServiceResult<domain::Address>::fail("地址信息不能为空");
    }

    auto addresses = addresses_->findAll();
    addresses.push_back(address);
    addresses_->saveAll(addresses);
    return ServiceResult<domain::Address>::ok(address, "地址已添加");
}

ServiceResult<domain::Address> AddressService::update(int userId, int addressId,
                                                       const std::string& receiver,
                                                       const std::string& phone,
                                                       const std::string& detail) {
    auto addresses = addresses_->findAll();
    for (auto& address : addresses) {
        if (address.id == addressId && address.userId == userId) {
            const auto nextReceiver = utils::trim(receiver);
            const auto nextPhone = utils::trim(phone);
            const auto nextDetail = utils::trim(detail);
            if (nextReceiver.empty() || nextPhone.empty() || nextDetail.empty()) {
                return ServiceResult<domain::Address>::fail("地址信息不能为空");
            }
            address.receiver = nextReceiver;
            address.phone = nextPhone;
            address.detail = nextDetail;
            addresses_->saveAll(addresses);
            return ServiceResult<domain::Address>::ok(address, "地址已修改");
        }
    }
    return ServiceResult<domain::Address>::fail("地址不存在");
}

ServiceResult<void> AddressService::remove(int userId, int addressId) {
    auto addresses = addresses_->findAll();
    const auto oldSize = addresses.size();
    addresses.erase(std::remove_if(addresses.begin(), addresses.end(), [&](const domain::Address& address) {
        return address.id == addressId && address.userId == userId;
    }), addresses.end());
    if (addresses.size() == oldSize) {
        return ServiceResult<void>::fail("地址不存在");
    }
    addresses_->saveAll(addresses);
    return ServiceResult<void>::ok("地址已删除");
}

int AddressService::nextAddressId() const {
    int id = 1;
    for (const auto& address : addresses_->findAll()) {
        id = std::max(id, address.id + 1);
    }
    return id;
}

}  // namespace fds::services
