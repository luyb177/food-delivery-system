#include "http/SimpleHttpServer.h"

#include "http/JsonPresenter.h"
#include "utils/StringUtils.h"

#include <arpa/inet.h>
#include <netinet/in.h>
#include <signal.h>
#include <sys/socket.h>
#include <unistd.h>

#include <cstring>
#include <exception>
#include <iostream>
#include <sstream>

namespace fds::http {

namespace {

HttpRequest parseRequest(const std::string& raw) {
    HttpRequest request;
    const auto headerEnd = raw.find("\r\n\r\n");
    const std::string head = raw.substr(0, headerEnd);
    request.body = headerEnd == std::string::npos ? "" : raw.substr(headerEnd + 4);

    std::istringstream in(head);
    std::string requestLine;
    std::getline(in, requestLine);
    requestLine = utils::trim(requestLine);
    std::istringstream requestLineStream(requestLine);
    std::string target;
    requestLineStream >> request.method >> target;
    const auto question = target.find('?');
    request.path = question == std::string::npos ? target : target.substr(0, question);
    request.query = question == std::string::npos ? "" : target.substr(question + 1);

    std::string line;
    while (std::getline(in, line)) {
        line = utils::trim(line);
        const auto colon = line.find(':');
        if (colon != std::string::npos) {
            request.headers[utils::trim(line.substr(0, colon))] = utils::trim(line.substr(colon + 1));
        }
    }
    return request;
}

std::string statusText(int status) {
    if (status == 200) return "OK";
    if (status == 201) return "Created";
    if (status == 204) return "No Content";
    if (status == 400) return "Bad Request";
    if (status == 401) return "Unauthorized";
    if (status == 403) return "Forbidden";
    if (status == 404) return "Not Found";
    if (status == 409) return "Conflict";
    if (status == 500) return "Internal Server Error";
    return "OK";
}

std::string serializeResponse(const HttpResponse& response) {
    std::ostringstream out;
    out << "HTTP/1.1 " << response.status << ' ' << statusText(response.status) << "\r\n";
    out << "Content-Type: " << response.contentType << "\r\n";
    out << "Access-Control-Allow-Origin: *\r\n";
    out << "Access-Control-Allow-Methods: GET, POST, PUT, DELETE, OPTIONS\r\n";
    out << "Access-Control-Allow-Headers: Content-Type, Authorization\r\n";
    for (const auto& [name, value] : response.headers) {
        out << name << ": " << value << "\r\n";
    }
    out << "Content-Length: " << response.body.size() << "\r\n";
    out << "Connection: close\r\n\r\n";
    out << response.body;
    return out.str();
}

}  // namespace

SimpleHttpServer::SimpleHttpServer(std::string host, int port, const Router& router)
    : host_(std::move(host)), port_(port), router_(router) {}

int SimpleHttpServer::run() const {
    signal(SIGPIPE, SIG_IGN);

    const int serverFd = socket(AF_INET, SOCK_STREAM, 0);
    if (serverFd < 0) {
        std::cerr << "创建 socket 失败\n";
        return 1;
    }

    int opt = 1;
    setsockopt(serverFd, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt));

    sockaddr_in address{};
    address.sin_family = AF_INET;
    address.sin_port = htons(static_cast<uint16_t>(port_));
    if (inet_pton(AF_INET, host_.c_str(), &address.sin_addr) <= 0) {
        std::cerr << "HTTP 监听地址无效: " << host_ << "\n";
        close(serverFd);
        return 1;
    }

    if (bind(serverFd, reinterpret_cast<sockaddr*>(&address), sizeof(address)) < 0) {
        std::cerr << "绑定端口失败: " << host_ << ':' << port_ << "\n";
        close(serverFd);
        return 1;
    }
    if (listen(serverFd, 16) < 0) {
        std::cerr << "监听端口失败\n";
        close(serverFd);
        return 1;
    }

    std::cout << "HTTP 服务已启动: http://" << host_ << ':' << port_ << "\n";
    while (true) {
        sockaddr_in clientAddress{};
        socklen_t clientLength = sizeof(clientAddress);
        const int clientFd = accept(serverFd, reinterpret_cast<sockaddr*>(&clientAddress), &clientLength);
        if (clientFd < 0) {
            continue;
        }

        char buffer[8192]{};
        const ssize_t bytesRead = read(clientFd, buffer, sizeof(buffer) - 1);
        if (bytesRead > 0) {
            HttpResponse response;
            try {
                const auto request = parseRequest(std::string(buffer, static_cast<size_t>(bytesRead)));
                response = router_.handle(request);
            } catch (const std::exception& error) {
                std::cerr << "请求处理异常: " << error.what() << "\n";
                response = HttpResponse::json(400, messageJson(false, error.what()));
            }
            const auto rawResponse = serializeResponse(response);
            send(clientFd, rawResponse.c_str(), rawResponse.size(), 0);
        }
        close(clientFd);
    }
}

}  // namespace fds::http
