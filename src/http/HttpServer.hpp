// Copyright 2021 Jeisson Hidalgo-Cespedes. Universidad de Costa Rica. CC BY 4.0

#ifndef HTTPSERVER_H
#define HTTPSERVER_H
#include <csignal>
#include <map>
#include <mutex>
#include <thread>
#include <vector>
#include <string>
#include "DispatcherFinal.hpp"
#include "Encapsulator.hpp"
#include "HttpApp.hpp"
#include "HttpRequest.hpp"
#include "HttpResponse.hpp"
#include "HttpRouter.hpp"
#include "Producer.hpp"
#include "Queue.hpp"
#include "TcpServer.hpp"
#include "paquete.hpp"


#define DEFAULT_PORT "8080"

template <typename T1, typename T2, typename T3, typename T4>
using EncapsulatorType = Encapsulator<T1, T2, T3, T4>;

/**
 * @class HttpServer
 * @brief Class representing an HTTP server.
 *
 * This class handles incoming connections and routes
 * HTTP requests to registered web applications.
 */
class HttpServer : public TcpServer, public Producer<Socket> {
  DISABLE_COPY(HttpServer);

 protected:
  /// Lookup criteria for searching network information about this host
  struct addrinfo hints;
  /**
   * @brief TCP port where this web server will listen for connections.
   */
  const char *port = DEFAULT_PORT;
  unsigned int handlerCount = std::thread::hardware_concurrency();
  int argc;
  char **argv;
  HttpRouter *router;
  DispatcherFinal *dispatcher;

  /**
   * @brief Chain of registered web applications.
   *
   * Each time an incoming HTTP request is received, the request is provided
   * to each application in this chain. If an application detects the request
   * is for it, the application will call httpResponse.send() and the chain
   * stops. If no web app serves the request, the not found page will be served.
   */
  std::vector<HttpApp *> applications;

 private:
  // Stores a single httpServer instance and ensures that there is only one
  // instance.
  static HttpServer *instance;
  /**
   * @brief Queue for storing the output responses from calculators.
   */

  /**
   * @brief Private constructor.
   */
  HttpServer();
  Queue<EncapsulatorType<std::string, std::vector<int64_t>,
                         std::vector<std::vector<int64_t>>, bool>>
      queue1;
  Queue<EncapsulatorType<std::string, HttpRequest, HttpResponse, bool>> queue2;
  Queue<Paquete> *queue3;
  std::mutex mutex;

 public:
  /**
   * @brief Destructor.
   */
  ~HttpServer();

  /**
   * @brief Gets the instance of the HTTP server.
   * @return Pointer to the single instance of HttpServer.
   */
  static HttpServer *getInstance();

  /**
   * @brief Registers a web application to the chain.
   * @param application Pointer to the web application to be registered.
   */
  void chainWebApp(HttpApp *application);

  /**
   * @brief Defines the server arguments and starts it to listen for client
   * connections and HTTP requests.
   *
   * Equivalent to calling setArguments and then calling run();
   *
   * @param argc Number of command-line arguments.
   * @param argv Array of command-line arguments.
   * @return Exit code.
   */
  int run(int argc, char *argv[]);

  /**
   * @brief Starts the web server to listen for client connections and HTTP
   * requests, using the already defined arguments.
   * @param argc Number of command-line arguments.
   * @param argv Array of command-line arguments.
   * @return Exit code.
   */
  int run() override;

  /**
   * @brief Stops the web server.
   *
   * The server may not stop immediately. It will stop listening for further
   * connection requests at once, but pending HTTP requests that are enqueued
   * will be allowed to finish.
   */
  void stop();

  /**
   * @brief Indefinitely listens for client connection requests and accepts all
   * of them.
   * @param port TCP port where the server will listen for connections.
   */
  void listenForever(const char *port);

  /**
   * @brief Gets the list of registered web applications.
   * @return Reference to a vector of pointers to web applications.
   */
  std::vector<HttpApp *> &getApplications();

  void setArguments(int argc, char *argv[]);

  HttpRouter *getHttpRouter();

  /**
   * @brief Static signal handler method.
   * @param signum Signal number received.
   */
  static void signalHandler(int signum);

  void addToQueue1(
      const EncapsulatorType<std::string, std::vector<int64_t>,
                             std::vector<std::vector<int64_t>>, bool> &paquete);
  void addToQueue2(const EncapsulatorType<std::string, HttpRequest,
                                          HttpResponse, bool> &paquete);
  void compareAndEnqueue();

  Queue<EncapsulatorType<std::string, std::vector<int64_t>,
                         std::vector<std::vector<int64_t>>, bool>> &
  getQueue1();
  Queue<EncapsulatorType<std::string, HttpRequest, HttpResponse, bool>> &
  getQueue2();
  Queue<Paquete> *getQueue3();
  std::map<int64_t, EncapsulatorType<std::string, std::vector<int64_t>,
                                     std::vector<std::vector<int64_t>>, bool>>
  getMapQueue1();
  std::map<int64_t,
           EncapsulatorType<std::string, HttpRequest, HttpResponse, bool>>
  getMapQueue2();

 protected:
  /// Analyze the command line arguments
  /// @return true if program can continue execution, false otherwise
  bool analyzeArguments(int argc, char *argv[]);

  /**
   * @brief Starts all registered applications, giving them a chance to
   * build their data structures just before starting to run.
   */
  void startApps();

  /**
   * @brief Stops all running applications, giving them a chance to clean up
   * their data structures.
   */
  void stopApps();

  /**
   * @brief This method is called each time a client connection request is
   * accepted.
   * @param client Client socket.
   */
  void handleClientConnection(Socket &client) override;

  /**
   * @brief Routes the request, providing an answer according to the URI value.
   * @param httpRequest Received HTTP request.
   * @param httpResponse HTTP response to be sent.
   * @return true if the request was handled, false otherwise.
   */
  bool route(HttpRequest &httpRequest, HttpResponse &httpResponse);

  /**
   * @brief Sends a page for a resource not found on this server.
   *
   * This method is called if none of the registered web applications handled
   * the request. If you want to override this method, create a web app,
   * e.g., NotFoundWebApp that reacts to all URIs, and chain it as the last
   * web app.
   * @param httpRequest Received HTTP request.
   * @param httpResponse HTTP response to be sent.
   * @return true if the request was handled, false otherwise.
   */
  bool serveNotFound(HttpRequest &httpRequest, HttpResponse &httpResponse);
};
#endif  // HTTPSERVER_H
