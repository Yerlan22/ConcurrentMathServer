// Copyright 2024 Cquest
#include "HttpConnectionHandler.hpp"
#include <vector>
#include <string>
#include "HttpApp.hpp"
#include "HttpMessage.hpp"
#include "Log.hpp"
#include "NetworkAddress.hpp"

HttpConnectionHandler::HttpConnectionHandler(HttpServer &server) :
Assembler<Socket, HttpRequest>(server.getProducingQueue()), server(server) {
    this->setProducingQueue(server.getHttpRouter()->getConsumingQueue());
}

HttpConnectionHandler::~HttpConnectionHandler() {}

int HttpConnectionHandler::run() {
  this->consumeForever();
  return 0;
}

void HttpConnectionHandler::consume(Socket client) {
  // While the same client asks for HTTP requests in the same connection
  while (true) {
    // Create an object that parses the HTTP request from the socket
    HttpRequest httpRequest(client);

        // If the request is not valid or an error happened
        if (!httpRequest.parse()) {
            // Non-valid requests are normal after
            // a previous valid request. Do not
            // close the connection yet, because
            // the valid request may take time to
            // be processed. Just stop waiting for more requests
            break;
        }

        // Give subclass a chance to respond the HTTP request
        const bool handled = this->handleHttpRequest(httpRequest);

    // If subclass did not handle the request or the client used HTTP/1.0
    if (!handled || httpRequest.getHttpVersion() == "HTTP/1.0") {
      // The socket will not be more used, close the connection
      client.close();
      break;
    }
  }
}

bool HttpConnectionHandler::handleHttpRequest(HttpRequest& httpRequest) {
    // Print IP and port from client
    const NetworkAddress& address = httpRequest.getNetworkAddress();
    Log::append(Log::INFO, "connection",
    std::string("connection established with client ")
        + address.getIP()
        + " port " + std::to_string(address.getPort()));

  // Print HTTP request
  Log::append(Log::INFO, "request",
              httpRequest.getMethod() + ' ' + httpRequest.getURI() + ' ' +
                  httpRequest.getHttpVersion());

    this->produce(httpRequest);
    return true;
}
