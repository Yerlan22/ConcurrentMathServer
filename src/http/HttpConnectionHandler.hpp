// Copyright 2024 Cquest
#ifndef HTTPCONNECTIONHANDLER_H
#define HTTPCONNECTIONHANDLER_H

#include "HttpRequest.hpp"
#include "HttpResponse.hpp"
#include "HttpServer.hpp"
#include "Assembler.hpp"

class HttpConnectionHandler : public Assembler<Socket, HttpRequest> {
 public:
  explicit HttpConnectionHandler(HttpServer& server);
    ~HttpConnectionHandler() override;

  int run() override;
  void consume(Socket data) override;

 protected:
    HttpServer &server;

 private:
    /// Called each time an HTTP request is received. Web server should analyze
    /// the request object and assemble a response with the response object.
    /// Finally send the response calling the httpResponse.send() method.
    /// @return true on success and the server will continue handling further
    /// HTTP requests, or false if server should stop accepting requests from
    /// this client (e.g: HTTP/1.0)
    bool handleHttpRequest(HttpRequest& httpRequest);
};

#endif  // HTTPCONNECTIONHANDLER_H
