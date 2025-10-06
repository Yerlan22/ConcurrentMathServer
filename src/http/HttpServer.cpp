// Copyright 2021 Jeisson Hidalgo-Cespedes. Universidad de Costa Rica. CC BY 4.0

#include <cassert>
#include <csignal>
#include <stdexcept>
#include <string>

#include "HttpApp.hpp"
#include "HttpConnectionHandler.hpp"
#include "HttpRequest.hpp"
#include "HttpResponse.hpp"
#include "HttpServer.hpp"
#include "Log.hpp"
#include "NetworkAddress.hpp"
#include "Socket.hpp"

const char *const usage =
    "Usage: webserv [port] [handlers]\n"
    "\n"
    "  port        Network port to listen incoming HTTP requests, "
    "default " DEFAULT_PORT "\n"
    "  handlers     Number of connection handler threads\n";

HttpServer *HttpServer::instance = nullptr;

HttpServer::HttpServer() : Producer(new Queue<Socket>()) {
  this->router = new HttpRouter(new Queue<HttpRequest>);
  // Register the signal handler for SIGINT y SIGTERM
  std::signal(SIGINT, HttpServer::signalHandler);
  std::signal(SIGTERM, HttpServer::signalHandler);
}

HttpServer::~HttpServer() {
  this->stop();
  delete this->router;
  // Liberar la memoria de la cola
  delete this->dispatcher;
}

HttpServer *HttpServer::getInstance() {
  if (instance == nullptr) {
    instance = new HttpServer();
  }
  return instance;
}

void HttpServer::listenForever(const char *port) {
  return TcpServer::listenForever(port);
}

void HttpServer::chainWebApp(HttpApp *application) {
  assert(application);
  this->applications.push_back(application);
  this->router->registerApp(*application);
}

std::vector<HttpApp *> &HttpServer::getApplications() {
  return this->applications;
}

int HttpServer::run(int argc, char *argv[]) {
  this->setArguments(argc, argv);
  return this->run();
}

int HttpServer::run() {
  bool stopApps = false;
  std::vector<HttpConnectionHandler *> handlers(this->handlerCount);
  this->router->startThread();
  queue3 = new Queue<Paquete>();
  // Inicializa el dispatcher

  this->dispatcher = new DispatcherFinal(this->getQueue3());
  try {
    if (this->analyzeArguments(this->argc, this->argv)) {
      // Start the log service
      Log::getInstance().start();
      // Start all web applications
      this->startApps();
      stopApps = true;

      // Inicia el dispatcher
      this->dispatcher->startThread();

      try {
        // Start waiting for connections
        this->listenForConnections(this->port);
        const NetworkAddress &address = this->getNetworkAddress();
        Log::append(Log::INFO, "webserver",
                    "Listening on " + address.getIP() + " port " +
                        std::to_string(address.getPort()));

        for (unsigned int i = 0; i < this->handlerCount; i++) {
          handlers[i] = new HttpConnectionHandler(*this);
          handlers[i]->startThread();
        }
        // Accept all client connections. The main process will get blocked
        // running this method and will not return. When HttpServer::stop() is
        // called from another execution thread, an exception will be launched
        // that stops the acceptAllConnections() invocation and enters in the
        // catch below. Then, the main thread can continue stopping apps,
        /// finishing the server and any further cleaning it requires.
        this->acceptAllConnections();
      } catch (const std::runtime_error &error) {
        std::cerr << "Error accepting connections: " << error.what()
                  << std::endl;
      }
    }
  } catch (const std::runtime_error &error) {
    std::cerr << "error: " << error.what() << std::endl;
  }
  // If applications were started
  if (stopApps) {
    this->stopApps();
  }
  // Stop the log service
  Log::getInstance().stop();

  // Stop all handlers
  for (auto handler : handlers) {
    delete handler;
  }

  // Detén el dispatcher
  this->dispatcher->stop();

  return EXIT_SUCCESS;
}

void HttpServer::startApps() {
  // Start web applications
  for (auto &app : this->applications) {
    app->start();
  }
}

void HttpServer::stopApps() {
  // Stop web applications. Give them an opportunity to clean up
  for (auto &app : this->applications) {
    app->stop();
  }
}

void HttpServer::stop() {
  // Stop listening for incoming client connection requests. When stopListing()
  // method is called -maybe by a secondary thread-, the web server -running
  // by the main thread- will stop executing the acceptAllConnections() method.
  this->stopListening();
  this->produce(Socket());  // Send a dummy socket to stop handlers
  std::cerr << "Server stopped listening for new connections." << std::endl;
}

bool HttpServer::analyzeArguments(int argc, char *argv[]) {
  // Traverse all arguments
  for (int index = 1; index < argc; ++index) {
    const std::string argument = argv[index];
    if (argument.find("help") != std::string::npos) {
      std::cout << usage;
      return false;
    }
  }

  if (argc > 1) {
    this->port = argv[1];
  }
  if (argc > 2) {
    this->handlerCount = std::stoi(argv[2]);
  }
  return true;
}

void HttpServer::handleClientConnection(Socket &client) {
  this->produce(client);
}

void HttpServer::signalHandler(int signum) {
  std::cout << "\nInterrupt signal (" << signum << ") received." << std::endl;
  HttpServer::getInstance()->stop();
  exit(signum);
}

HttpRouter *HttpServer::getHttpRouter() { return this->router; }

void HttpServer::setArguments(int argc, char *argv[]) {
  this->argc = argc;
  this->argv = argv;
}

void HttpServer::addToQueue1(
    const EncapsulatorType<std::string, std::vector<int64_t>,
                           std::vector<std::vector<int64_t>>, bool> &paquete) {
  queue1.enqueue(paquete);
}

void HttpServer::addToQueue2(
    const EncapsulatorType<std::string, HttpRequest, HttpResponse, bool>
        &paquete) {
  queue2.enqueue(paquete);
}
// Ojo va en otro hilo
void HttpServer::compareAndEnqueue() {
  std::unique_lock<std::mutex> lock(mutex);
  std::vector<EncapsulatorType<std::string, std::vector<int64_t>,
                               std::vector<std::vector<int64_t>>, bool>>
      tempQueue1;
  std::vector<EncapsulatorType<std::string, HttpRequest, HttpResponse, bool>>
      tempQueue2;
  // Procesar todos los elementos de la cola 1 y almacenarlos en un vector
  // temporal
  while (!queue1.empty()) {
    tempQueue1.push_back(queue1.dequeue());
  }
  // Procesar todos los elementos de la cola 2 y almacenarlos en un vector
  // temporal
  while (!queue2.empty()) {
    tempQueue2.push_back(queue2.dequeue());
  }
  // Comparar elementos de ambos vectores basados en el atributo común
  // (getFirst)
  for (const auto &paquete1 : tempQueue1) {
    for (auto it = tempQueue2.begin(); it != tempQueue2.end(); ++it) {
      if (paquete1.getFirst() == it->getFirst()) {
        auto paquete2 = *it;

        // Crear un nuevo paquete combinando atributos de paquete1 y paquete2
        Paquete combinedPaquete(paquete2.getSecond(), paquete2.getThird(),
                                paquete1.getSecond(), paquete1.getThird());

        // Enviar el paquete combinado a la cola 3
        queue3->enqueue(combinedPaquete);

        // Eliminar el paquete procesado del vector temporal
        tempQueue2.erase(it);
        break;
      }
    }
  }
  // Limpiar los vectores temporales
  tempQueue1.clear();
  tempQueue2.clear();
}

Queue<EncapsulatorType<std::string, std::vector<int64_t>,
                       std::vector<std::vector<int64_t>>, bool>> &
HttpServer::getQueue1() {
  std::lock_guard<std::mutex> lock(mutex);
  return queue1;
}

Queue<EncapsulatorType<std::string, HttpRequest, HttpResponse, bool>> &
HttpServer::getQueue2() {
  std::lock_guard<std::mutex> lock(mutex);
  return queue2;
}

Queue<Paquete> *HttpServer::getQueue3() {
  std::lock_guard<std::mutex> lock(mutex);
  return queue3;
}
