#pragma once

#include "config/AppConfig.h"
#include "http/ApiController.h"
#include "http/Router.h"

#include <memory>

namespace fds::app {

class Application {
public:
    Application();
    int run();

private:
    config::AppConfig config_;
    http::Router router_;
    std::unique_ptr<http::ApiController> apiController_;
};

}  // namespace fds::app
