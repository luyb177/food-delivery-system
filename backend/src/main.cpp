#include "app/Application.h"

#include <exception>
#include <iostream>

int main() {
    try {
        fds::app::Application application;
        return application.run();
    } catch (const std::exception& error) {
        std::cerr << "程序异常: " << error.what() << "\n";
        return 1;
    }
}
