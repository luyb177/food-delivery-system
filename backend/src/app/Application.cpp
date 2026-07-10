#include "app/Application.h"

#include "config/Paths.h"
#include "http/SimpleHttpServer.h"
#include "http/AuthMiddleware.h"
#include "repositories/AddressRepository.h"
#include "repositories/CatalogRepository.h"
#include "repositories/OrderRepository.h"
#include "repositories/UserRepository.h"
#ifdef FDS_ENABLE_MYSQL
#include "repositories/mysql/MySqlConnection.h"
#include "repositories/mysql/MySqlRepositories.h"
#endif
#include "services/AddressService.h"
#include "services/AuthService.h"
#include "services/CartService.h"
#include "services/CatalogService.h"
#include "services/MailService.h"
#include "services/OrderService.h"
#include "services/TokenService.h"
#include "services/VerificationService.h"

#include <memory>
#include <stdexcept>

namespace fds::app {

Application::Application() {
    // 组合根负责读取配置并装配依赖，业务层只依赖接口，存储实现可由配置切换。
    const auto projectDir = config::projectDirPath();
    config_.load(projectDir / "config" / "app.yaml");
    auto paths = config::buildPaths(config_, projectDir);
    config::prepareStorage(paths);

    std::shared_ptr<repositories::IUserRepository> userRepository;
    std::shared_ptr<repositories::IAddressRepository> addressRepository;
    std::shared_ptr<repositories::ICatalogRepository> catalogRepository;
    std::shared_ptr<repositories::IOrderRepository> orderRepository;

    const auto storageType = config_.get("storage.type", "file");
    if (storageType == "file") {
        userRepository = std::make_shared<repositories::FileUserRepository>(paths.users);
        addressRepository = std::make_shared<repositories::FileAddressRepository>(paths.addresses);
        catalogRepository = std::make_shared<repositories::FileCatalogRepository>(paths.merchants, paths.dishes);
        orderRepository = std::make_shared<repositories::FileOrderRepository>(paths.orders);
        catalogRepository->seedIfEmpty();
    } else if (storageType == "mysql") {
#ifdef FDS_ENABLE_MYSQL
        auto mysqlConnection = std::make_shared<repositories::mysql::MySqlConnection>(config_);
        userRepository = std::make_shared<repositories::mysql::MySqlUserRepository>(mysqlConnection);
        addressRepository = std::make_shared<repositories::mysql::MySqlAddressRepository>(mysqlConnection);
        catalogRepository = std::make_shared<repositories::mysql::MySqlCatalogRepository>(mysqlConnection);
        orderRepository = std::make_shared<repositories::mysql::MySqlOrderRepository>(mysqlConnection);
        catalogRepository->seedIfEmpty();
#else
        throw std::runtime_error("配置为 MySQL 存储，但当前构建未启用 FDS_ENABLE_MYSQL。请安装 MySQL client 后使用 -DFDS_ENABLE_MYSQL=ON 重新构建。");
#endif
    } else {
        throw std::runtime_error("未知存储类型: " + storageType);
    }

    services::EmailConfig emailConfig;
    // 邮件发送通过 IMailer 隔离；关闭 SMTP 时使用控制台实现，便于本地开发。
    emailConfig.enabled = config_.get("email.enabled", "false") == "true";
    emailConfig.from = config_.get("email.from", "");
    emailConfig.password = config_.get("email.password", "");
    emailConfig.smtpHost = config_.get("email.smtp_host", "smtp.qq.com");
    emailConfig.smtpPort = config_.getInt("email.smtp_port", 25);
    std::shared_ptr<services::IMailer> mailer;
    if (emailConfig.enabled) {
        mailer = std::make_shared<services::SmtpMailer>(emailConfig);
    } else {
        mailer = std::make_shared<services::ConsoleMailer>();
    }
    auto verificationService = std::make_shared<services::VerificationService>(
        mailer, config_.getInt("security.verification_code_ttl_seconds", 300));
    auto tokenService = std::make_shared<services::TokenService>(
        config_.get("security.token_secret", "food_delivery_system_token_secret"),
        config_.getInt("security.token_ttl_seconds", 86400));

    auto authService = std::make_shared<services::AuthService>(
        userRepository, verificationService, config_.get("security.password_salt", "food_delivery_training_salt"));
    auto addressService = std::make_shared<services::AddressService>(addressRepository);
    auto catalogService = std::make_shared<services::CatalogService>(catalogRepository);
    auto cartService = std::make_shared<services::CartService>(catalogService);
    auto orderService =
        std::make_shared<services::OrderService>(orderRepository, catalogService, addressService, cartService);

    // Router 统一执行鉴权，再将已认证用户信息交给控制器和业务服务。
    router_.setAuthMiddleware(std::make_shared<http::AuthMiddleware>(tokenService));
    apiController_ = std::make_unique<http::ApiController>(
        authService, addressService, catalogService, cartService, orderService, tokenService);
    apiController_->registerRoutes(router_);
}

int Application::run() {
    const auto host = config_.get("http.host", "127.0.0.1");
    const auto port = config_.getInt("http.port", 8080);
    return http::SimpleHttpServer(host, port, router_).run();
}

}  // namespace fds::app
