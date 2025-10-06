// Copyright 2021 Jeisson Hidalgo-Cespedes. Universidad de Costa Rica. CC BY 4.0

#include "HttpApp.hpp"
#include <string>

HttpApp::HttpApp() : Consumer(new Queue<HttpRequest>(),
HttpRequest(Socket()), false) {}

HttpApp::~HttpApp() {
  delete this->getConsumingQueue();
}

void HttpApp::start() {
  this->startThread();
}

void HttpApp::stop() {
  // Default base class implementation does nothing
}

int HttpApp::run() {
    this->consumeForever();
    return 0;
}

void HttpApp::consume(HttpRequest req) {
  HttpResponse resp(req.getSocket());
  this->handleHttpRequest(req, resp);
}

std::string HttpApp::getRouteKey() {
  return "";
}
