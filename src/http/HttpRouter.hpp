// Copyright 2021 Jeisson Hidalgo-Cespedes. Universidad de Costa Rica. CC BY 4.0
#ifndef HTTPROUTTER_H
#define HTTPROUTTER_H
#include <string>
#include "Dispatcher.hpp"
#include "HttpApp.hpp"
#include "HttpRequest.hpp"
#include "HttpResponse.hpp"

/**
 * @brief A build-in HttpApp that HttpRouter routes to when an HTTP request
 * couldn't be matched to any registered app.
 *
 */
class NotFoundHttpApp : public HttpApp {
  bool handleHttpRequest(HttpRequest &httpRequest,
                         HttpResponse &httpResponse) override;
  std::string getRouteKey() override;
};

/**
 * @brief Routes HTTP requests between registered HttpApps mapping the URL path
 * to the app's route key.
 *
 */
class HttpRouter : public Dispatcher<std::string, HttpRequest> {
 public:
  /**
   * @brief Creates a new HttpRouter object.
   *
   * @param queue The consuming queue. This is where to put the HTTP requests to
   * route.
   */
    explicit HttpRouter(Queue<HttpRequest> *queue);

  /**
   * @brief Destroys the HttpRouter.
   *
   * The HttpRouter doesn't own, and thus, doesn't destroys the consuming queue.
   */
  ~HttpRouter();

  /**
   * @brief This method runs when the router's thread is spawned.
   *
   * Will block the calling thread, waiting for new requests to process in the
   * consuming queue.
   *
   * @return int 0 for success
   */
  int run() override;

  /**
   * @brief Routes an HTTP request to the matching HttpApp.
   *
   * @param data The HTTP request to route.
   */
  void consume(HttpRequest data) override;

  /**
   * @brief Extracts the route key from an HTTP request.
   *
   * @param data The HTTP request to extract the route key from.
   * @return std::string The extracted route key.
   */
  std::string extractKey(const HttpRequest &data) const override;
  /**
   * @brief Registers a new HttpApp to the HttpRouter, to be a candidate for
   * routing.
   *
   * @param consumer The HttpApp.
   */
  void registerApp(HttpApp &consumer);

 private:
  NotFoundHttpApp *notFoundApp;
};

#endif  // HTTPROUTTER_H
