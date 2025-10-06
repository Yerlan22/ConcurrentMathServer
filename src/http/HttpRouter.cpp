// Copyright 2021 Jeisson Hidalgo-Cespedes. Universidad de Costa Rica. CC BY 4.0
#include "HttpRouter.hpp"
#include <string>
HttpRouter::HttpRouter(Queue<HttpRequest> *queue)
    : Dispatcher<std::string, HttpRequest>(queue, HttpRequest(Socket()),
                                           false) {
  this->notFoundApp = new NotFoundHttpApp();
  this->notFoundApp->startThread();
}

HttpRouter::~HttpRouter() { delete this->notFoundApp; }

int HttpRouter::run() {
  this->consumeForever();
  return 0;
}

void HttpRouter::consume(HttpRequest data) {
  try {
    Dispatcher::consume(data);
  } catch (std::runtime_error e) {
    this->notFoundApp->getConsumingQueue()->enqueue(data);
  }
}

std::string HttpRouter::extractKey(const HttpRequest &data) const {
  std::string uri = data.getURI().substr(1);
  size_t slashPos = uri.find('/');
  if (slashPos == std::string::npos) {
    slashPos = uri.find('?');
  }
  if (slashPos != std::string::npos) {
    uri = uri.substr(0, slashPos);
  }

  return data.getMethod() + " /" + uri;
}

void HttpRouter::registerApp(HttpApp &consumer) {
  this->registerRedirect(consumer.getRouteKey(), consumer.getConsumingQueue());
}

bool NotFoundHttpApp::handleHttpRequest(HttpRequest &httpRequest,
                                        HttpResponse &httpResponse) {
  (void)httpRequest;

  // Set HTTP response metadata (headers)
  httpResponse.setStatusCode(404);
  httpResponse.setHeader("Server", "AttoServer v1.0");
  httpResponse.setHeader("Content-type", "text/html; charset=ascii");

  // Build the body of the response
  std::string title = "Not found";
  httpResponse.body()
      << "<!DOCTYPE html>\n"
      << "<html lang=\"en\">\n"
      << "  <meta charset=\"ascii\"/>\n"
      << "  <title>" << title << "</title>\n"
      << "  <style>body {font-family: monospace} h1 {color: red}</style>\n"
      << "  <h1>" << title << "</h1>\n"
      << "  <p>The requested resouce was not found on this server.</p>\n"
      << "  <hr><p><a href=\"/\">Homepage</a></p>\n"
      << "</html>\n";

  // Send the response to the client (user agent)
  return httpResponse.send();
}

std::string NotFoundHttpApp::getRouteKey() { return "notfound"; }
