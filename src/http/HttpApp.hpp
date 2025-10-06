// Copyright 2021 Jeisson Hidalgo-Cespedes. Universidad de Costa Rica. CC BY 4.0

#ifndef HTTPAPP_H
#define HTTPAPP_H
#include <string>
#include "common.hpp"
#include "HttpRequest.hpp"
#include "HttpResponse.hpp"
#include "Consumer.hpp"

class HttpRequest;
class HttpResponse;

/**
@brief Base class for all web applications that can be registered with the
web server.
*/
class HttpApp : public Consumer<HttpRequest> {
  /// Web application objects are usually complex. This base class does not
  /// require child classes to allow copying
  DISABLE_COPY(HttpApp);

 public:
  /// Constructor
  HttpApp();
  /// Destructor
  ~HttpApp();
  /// Called by the web server when the web server is started
  virtual void start();
  /// Handle HTTP requests. @see HttpServer::handleHttpRequest()
  /// @return true If this application handled the request, false otherwise
  /// and another chained application should handle it

  virtual bool handleHttpRequest(HttpRequest& httpRequest,
HttpResponse& httpResponse) = 0;
  /// Called when the web server stops, in order to allow the web application
  /// clean up and finish as well
  virtual void stop();

  /// @brief Gets the route key of the HttpApp.
  /// The route key is a string formatted as "
  /// <HTTP method> /<fist URL path index>".
  /// This key is the indicator that a given HTTP
  /// request is headed to this application.
  /// @return The route key string.
  virtual std::string getRouteKey();

  int run() override;

  /// @brief Processes an HTTP request.
  /// @param req The request to process.
  void consume(HttpRequest req) override;
};

#endif  // HTTPAPP_H
