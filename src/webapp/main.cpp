// Copyright 2021 Jeisson Hidalgo-Cespedes. Universidad de Costa Rica. CC BY 4.0
// Serial web server's initial code for parallelization

#ifdef WEBSERVER

#include <iostream>
#include <thread>
#include "FactWebApp.hpp"

#include "HttpServer.hpp"
#include "PrimeWebApp.hpp"

/// Start the web server
int main(int argc, char *argv[]) {
  // Get the singleton instance of the web server
  HttpServer *httpServer = HttpServer::getInstance();

  // Create a factorization web application, and other apps if you want
  FactWebApp factWebApp;
  PrimeWebApp primeWebApp;


  // Register the web application(s) with the web server
  httpServer->chainWebApp(&factWebApp);
  httpServer->chainWebApp(&primeWebApp);


  // Run the web server
  return httpServer->run(argc, argv);
}

#endif  // WEBSERVER
