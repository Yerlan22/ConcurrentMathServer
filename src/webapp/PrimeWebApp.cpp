// Copyright 2021 Jeisson Hidalgo-Cespedes. Universidad de Costa Rica. CC BY 4.0
#include "PrimeWebApp.hpp"
#include <algorithm>
#include <cassert>
#include <iostream>
#include <random>
#include <regex>
#include <sstream>
#include <stdexcept>
#include <string>
#include "HttpRequest.hpp"
#include "HttpResponse.hpp"
#include "HttpRouter.hpp"
#include "HttpServer.hpp"
#include "PrimeCalculator.hpp"

PrimeWebApp::PrimeWebApp()
    : Assembler(nullptr, nullptr, HttpRequest(Socket())) {}

PrimeWebApp::~PrimeWebApp() {}

bool PrimeWebApp::handleHttpRequest(HttpRequest &httpRequest,
                                    HttpResponse &httpResponse) {
  if (httpRequest.getURI().rfind("/prime", 0) == 0) {
    return this->servePrime(httpRequest, httpResponse);
  }
  return false;
}

void PrimeWebApp::start() {
  HttpServer *httpServer = HttpServer::getInstance();
  this->startThread();
  uint64_t calccount = std::thread::hardware_concurrency();
  this->setProducingQueue(&entradaCalculadoras);
  for (uint64_t i = 0; i < calccount; ++i) {
    this->calculators.push_back(
        new PrimeCalculator(&entradaCalculadoras, &httpServer->getQueue1()));
    this->calculators[i]->startThread();
  }
}

void PrimeWebApp::stop() {
  this->waitToFinish();

  for (auto &calculator : this->calculators) {
    calculator->waitToFinish();
  }
  for (auto &calculator : this->calculators) {
    delete calculator;
  }
}
std::string generate_random_key(size_t length = 16) {
  const std::string characters =
      "abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789";
  std::random_device rd;
  std::mt19937 generator(rd());
  std::uniform_int_distribution<> distribution(0, characters.size() - 1);

  std::string random_key;
  for (size_t i = 0; i < length; ++i) {
    random_key += characters[distribution(generator)];
  }
  return random_key;
}
bool PrimeWebApp::servePrime(HttpRequest &httpRequest,
                             HttpResponse &httpResponse) {
  setHttpResponseHeaders(httpResponse);
  std::string key = generate_random_key();
  std::smatch matches;
  std::regex inQuery("^/prime(/|\\?number=)([\\d,%2C]+)$");

  if (std::regex_search(httpRequest.getURI(), matches, inQuery)) {
    assert(matches.length() >= 3);
    std::string numbersStr = matches[2];
    replaceEncodedComma(numbersStr);

    std::vector<int64_t> numbers = parseNumbers(numbersStr);
    for (int64_t &num : numbers) {
      Encapsulator<std::string, std::vector<int64_t>, bool, bool> pack(
          key, {num}, false, false);
      produce(pack);
    }
    Encapsulator<std::string, HttpRequest, HttpResponse, bool> pack2(
        key, httpRequest, httpResponse, false);
    HttpServer *httpServer = HttpServer::getInstance();
    httpServer->addToQueue2(pack2);

  } else {
    buildInvalidRequestResponse(httpResponse);
  }
  return httpResponse.send();
}

void PrimeWebApp::setHttpResponseHeaders(HttpResponse &httpResponse) {
  httpResponse.setHeader("Server", "AttoServer v1.0");
  httpResponse.setHeader("Content-type", "text/html; charset=ascii");
}

void PrimeWebApp::replaceEncodedComma(std::string &numbersStr) {
  std::string::size_type n = 0;
  while ((n = numbersStr.find("%2C", n)) != std::string::npos) {
    numbersStr.replace(n, 3, ",");
    n += 1;
  }
}

std::vector<int64_t> PrimeWebApp::parseNumbers(const std::string &numbersStr) {
  std::stringstream ss(numbersStr);
  std::string numberStr;
  std::vector<int64_t> numbers;

  while (std::getline(ss, numberStr, ',')) {
    numbers.push_back(std::stoll(numberStr));
  }

  return numbers;
}

void PrimeWebApp::buildResponseBody(HttpResponse &httpResponse,
                                    const std::vector<int64_t> &numbers) {
  httpResponse.body() << "<!DOCTYPE html>\n"
                      << "<html lang=\"en\">\n"
                      << "  <meta charset=\"ascii\"/>\n"
                      << "  <title>Prime Factorizations</title>\n"
                      << "  <style>body {font-family: monospace}</style>\n"
                      << "  <h1>Prime Factorizations</h1>\n";

  for (const auto &number : numbers) {
    std::vector<int64_t> factors;
    httpResponse.body() << "  <h2>Prime factorization of " << number
                        << "</h2>\n";
    if (factors.empty()) {
      httpResponse.body() << "  <p>" << number << " is prime</p>\n";
    } else {
      httpResponse.body() << "  <p>" << number << " = ";
      for (size_t i = 0; i < factors.size(); ++i) {
        if (i > 0) {
          httpResponse.body() << " * ";
        }
        httpResponse.body() << factors[i];
      }
      httpResponse.body() << "</p>\n";
    }
  }

  httpResponse.body() << "  <hr><p><a href=\"/\">Back</a></p>\n"
                      << "</html>\n";
}

void PrimeWebApp::buildInvalidRequestResponse(HttpResponse &httpResponse) {
  std::string title = "Invalid request";
  httpResponse.body()
      << "<!DOCTYPE html>\n"
      << "<html lang=\"en\">\n"
      << "  <meta charset=\"ascii\"/>\n"
      << "  <title>" << title << "</title>\n"
      << "  <style>body {font-family: monospace} .err {color: red}</style>\n"
      << "  <h1 class=\"err\">" << title << "</h1>\n"
      << "  <p>Invalid request for factorization</p>\n"
      << "  <hr><p><a href=\"/\">Back</a></p>\n"
      << "</html>\n";
}

int PrimeWebApp::run() {
  HttpApp::consumeForever();
  return 0;
}

void PrimeWebApp::consume(HttpRequest request) {
  HttpResponse response(request.getSocket());
  this->handleHttpRequest(request, response);
}

std::string PrimeWebApp::getRouteKey() { return "GET /prime"; }
