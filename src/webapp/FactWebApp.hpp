// Copyright 2021 Jeisson Hidalgo-Cespedes. Universidad de Costa Rica. CC BY 4.0
#ifndef FACTWEBAPP_HPP
#define FACTWEBAPP_HPP
#include <string>
#include "HttpApp.hpp"

/**
 * @brief A web application that calculates prime factors.
 */
class FactWebApp : public HttpApp {
  /// Objects of this class cannot be copied
  DISABLE_COPY(FactWebApp);

 public:
  /**
   * @brief Constructor.
   */
  FactWebApp();

  /**
   * @brief Destructor.
   */
  ~FactWebApp();

  /**
   * @brief Handle HTTP requests.
   *
   * This function handles incoming HTTP requests. If the request URI starts
   * with "/fact", it forwards the request to the serveFactorization method.
   * Otherwise, it sends the homepage.
   *
   * @param httpRequest The HTTP request object.
   * @param httpResponse The HTTP response object.
   * @return true If this application handled the request, false otherwise and
   * another chained application should handle it.
   */
  bool handleHttpRequest(HttpRequest &httpRequest,
                         HttpResponse &httpResponse) override;


  std::string getRouteKey() override;

 protected:
  /**
   * @brief Handle a HTTP request that serves the homepage.
   *
   * This function serves the homepage as an HTTP response.
   *
   * @param httpRequest The HTTP request object.
   * @param httpResponse The HTTP response object.
   * @return true If this application handled the request, false otherwise.
   */
  bool serveHomepage(HttpRequest &httpRequest, HttpResponse &httpResponse);

  /**
   * @brief Handle a HTTP request that starts with "/fact".
   *
   * This function handles factorization requests.
   *
   * @param httpRequest The HTTP request object.
   * @param httpResponse The HTTP response object.
   * @return true If this application handled the request, false otherwise.
   */
  bool serveFactorization(HttpRequest &httpRequest, HttpResponse &httpResponse);
};

#endif  // FACTWEBAPP_HPP
