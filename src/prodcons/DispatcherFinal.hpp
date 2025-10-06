/// @copyright 2020 ECCI, Universidad de Costa Rica. All rights reserved
/// This code is released under the GNU Public License version 3
/// @author Jeisson Hidalgo-Céspedes <jeisson.hidalgo@ucr.ac.cr>
#ifndef DISPATCHER_FINAL_HPP
#define DISPATCHER_FINAL_HPP
#include <vector>
#include <functional>
#include <string>
#include "Consumer.hpp"
#include "HttpRequest.hpp"
#include "HttpResponse.hpp"
#include "Queue.hpp"
#include "TcpServer.hpp"
#include "Thread.hpp"
#include "paquete.hpp"


/**
 * @brief Clase que maneja un hilo para procesar solicitudes HTTP completas.
 *
 * @tparam DataType Tipo de datos que maneja el dispatcher.
 */
class DispatcherFinal : public Consumer<Paquete> {
 public:
  /**
   * @brief Constructor.
   *
   * @param consumingQueue Cola de paquetes para procesar solicitudes completas.
   */
  explicit DispatcherFinal(Queue<Paquete> *consumingQueue)
      : Consumer<Paquete>(consumingQueue,
                          Paquete(HttpRequest(Socket()), HttpResponse(Socket()),
                                  std::vector<int64_t>(),
                                  std::vector<std::vector<int64_t>>()),
                          false) {}

  /**
   * @brief Inicia el dispatcher.
   */
  void start() {
    this->startThread();
    this->setConsumingQueue(
        this->consumingQueue);
    this->consumeForever();
  }

  /**
   * @brief Detiene el dispatcher.
   */
  void stop() {
    this->waitToFinish();
    delete this
        ->consumingQueue;
  }

  /**
   * @brief Método principal del hilo.
   */
  int run() override {
    this->consumeForever();
    return 0;
  }

  /**
   * @brief Consume un paquete.
   *
   * @param paquete El paquete que contiene la solicitud HTTP completa a ser
   * procesada.
   */
  void consume(Paquete paquete) override { handleRequest(paquete); }

  /**
   * @brief Maneja una solicitud HTTP completa.
   *
   * @param paquete El paquete que contiene la solicitud HTTP completa a ser
   * procesada.
   */
  void handleRequest(Paquete paquete) {
    // Ensambla el mensaje de respuesta HTTP
    HttpResponse response = paquete.getResponse();
    HttpRequest request = paquete.getRequest();
    const std::vector<std::vector<int64_t>> nums = paquete.getResultados();
    if (request.getURI().rfind("/prime", 0) == 0) {
      responsePrime(response, nums);
    } else if (request.getURI().rfind("/goldbach", 0) == 0) {
      responseGoldbach(response, nums);
    }
    response.send();
  }

  /**
   * @brief Genera la respuesta HTTP para la solicitud de factorización prima.
   *
   * @param httpResponse La respuesta HTTP que será enviada.
   * @param numbers Los números a ser factorizados.
   */
  void responsePrime(HttpResponse &httpResponse,
                     const std::vector<std::vector<int64_t>> &numbers) {
    httpResponse.setHeader("Server", "AttoServer v1.0");
    httpResponse.setHeader("Content-type", "text/html; charset=ascii");
    httpResponse.body() << "<!DOCTYPE html>\n"
                        << "<html lang=\"en\">\n"
                        << "  <meta charset=\"ascii\"/>\n"
                        << "  <title>Prime Factorizations</title>\n"
                        << "  <style>body {font-family: monospace}</style>\n"
                        << "  <h1>Prime Factorizations</h1>\n";

    // Process each vector of numbers
    for (const std::vector<int64_t> &factors :
         numbers) {  // Iterating over vector of vectors
      if (factors.empty()) {
        continue;  // Skip if the vector is empty
      }

      int64_t number = 1;
      for (const int64_t &factor :
           factors) {  // Iterating over each factor in the vector
        number *= factor;  // Reconstruct the original number
      }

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

  void responseGoldbach(HttpResponse &httpResponse,
                        const std::vector<std::vector<int64_t>> &numbers) {
    httpResponse.setHeader("Server", "AttoServer v1.0");
    httpResponse.setHeader("Content-type", "text/html; charset=ascii");
    httpResponse.body() << "<!DOCTYPE html>\n"
                        << "<html lang=\"en\">\n"
                        << "  <meta charset=\"ascii\"/>\n"
                        << "  <title>Goldbach Sums</title>\n"
                        << "  <style>body {font-family: monospace}</style>\n"
                        << "  <h1>Goldbach Sums</h1>\n";

    // Process each vector of numbers
    for (const std::vector<int64_t> &sums :
         numbers) {  // Iterating over vector of vectors
      if (sums.empty()) {
        continue;  // Skip if the vector is empty
      }

      int64_t number = 0;
      for (const int64_t &sum : sums) {
      // Iterating over each sum in the vector
        number += sum;  // Calculate the sum
      }

      httpResponse.body() << "  <h2>Goldbach sums of " << number << "</h2>\n";
      if (sums.empty()) {
        httpResponse.body() << "  <p>No sums found for " << number << "</p>\n";
      } else {
        httpResponse.body() << "  <p>" << number << " = ";
        for (size_t i = 0; i < sums.size(); ++i) {
          if (i > 0) {
            httpResponse.body() << ", ";
          }
          httpResponse.body() << sums[i];
        }
        httpResponse.body() << "</p>\n";
      }
    }

    httpResponse.body() << "  <hr><p><a href=\"/\">Back</a></p>\n"
                        << "</html>\n";
  }
};
#endif  // DISPATCHER_FINAL_HPP

