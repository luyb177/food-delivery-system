#pragma once

#include "http/Router.h"

#include <string>

namespace fds::http {

class SimpleHttpServer {
public:
    SimpleHttpServer(std::string host, int port, const Router& router);
    int run() const;

private:
    std::string host_;
    int port_{};
    const Router& router_;
};

}  // namespace fds::http

