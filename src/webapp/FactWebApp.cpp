// Copyright 2021 Jeisson Hidalgo-Cespedes. Universidad de Costa Rica. CC BY 4.0
#include "FactWebApp.hpp"
#include <algorithm>
#include <cassert>
#include <iostream>
#include <regex>
#include <stdexcept>
#include <string>

#include "HttpRequest.hpp"
#include "HttpResponse.hpp"
#include "PrimeWebApp.hpp"
FactWebApp::FactWebApp() {}

FactWebApp::~FactWebApp() {}

bool FactWebApp::handleHttpRequest(HttpRequest &httpRequest,
                                   HttpResponse &httpResponse) {
  // If the home page was asked
  if (httpRequest.getMethod() == "GET" && httpRequest.getURI() == "/") {
    return this->serveHomepage(httpRequest, httpResponse);
  }
  // Unrecognized request
  return false;
}

// TODO(you): Fix code redundancy in the following methods

bool FactWebApp::serveHomepage(HttpRequest &httpRequest,
                               HttpResponse &httpResponse) {
  (void)httpRequest;

  // Set HTTP response metadata (headers)
  httpResponse.setHeader("Server", "AttoServer v1.1");
  httpResponse.setHeader("Content-type", "text/html; charset=ascii");

  // Build the body of the response
  std::string title = "Proyecto 01";
  httpResponse.body() << "<!DOCTYPE html>\n"
                      << "<html lang=\"en\">\n"
                      << "  <meta charset=\"ascii\"/>\n"
                      << "  <title>" << title << "</title>\n"
                      << "  <style>body {font-family: monospace}</style>\n"
                      << "  <h1>" << title << "</h1>\n"
                      << "  <form method=\"get\" action=\"/prime\">\n"
                      << "    <label for=\"number\">Number</label>\n"
                      << "    <input type=\"text\" name=\"number\" required/>\n"
                      << "    <button type=\"submit\">Prime</button>\n"
                      << "  </form>\n"
                      << "  <form method=\"get\" action=\"/goldbach\">\n"
                      << "    <label for=\"numbers\">Number</label>\n"
                      << "    <input type=\"text\" name=\"number\" required/>\n"
                      << "    <button type=\"submit\">Goldbach</button>\n"
                      << "  </form>\n"
                      << "</html>\n";

  // Send the response to the client (user agent)
  return httpResponse.send();
}

std::string FactWebApp::getRouteKey() {
  return "GET /";
}
