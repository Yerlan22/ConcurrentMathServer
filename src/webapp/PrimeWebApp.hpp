// Copyright 2021 Jeisson Hidalgo-Cespedes. Universidad de Costa Rica. CC BY 4.0
#ifndef PrimeWebApp_HPP
#define PrimeWebApp_HPP
#include <string>
#include <vector>
#include "Assembler.hpp"
#include "Encapsulator.hpp"
#include "HttpApp.hpp"
#include "PrimeCalculator.hpp"
#include "Queue.hpp"

/**
 * @class PrimeWebApp
 * @brief Clase para manejar solicitudes HTTP relacionadas con cálculos de
 * números primos.
 *
 * PrimeWebApp hereda de HttpApp y Assembler. Maneja solicitudes HTTP para
 * calcular números primos.
 */
class PrimeWebApp
    : public HttpApp,
      public Assembler<
          HttpRequest,
          Encapsulator<std::string, std::vector<int64_t>, bool, bool>> {
  DISABLE_COPY(PrimeWebApp);

 public:
  /**
   * @brief Constructor de la clase PrimeWebApp.
   */
  PrimeWebApp();

  /**
   * @brief Destructor de la clase PrimeWebApp.
   */
  ~PrimeWebApp();

  /**
   * @brief Detiene la aplicación.
   */
  void stop() override;

  /**
   * @brief Inicia la aplicación.
   */
  void start() override;

  /**
   * @brief Consume una solicitud HTTP.
   * @param Request La solicitud HTTP a consumir.
   */
  void consume(HttpRequest Request) override;

  /**
   * @brief Maneja una solicitud HTTP.
   * @param httpRequest La solicitud HTTP a manejar.
   * @param httpResponse La respuesta HTTP a construir.
   * @return true si la solicitud fue manejada correctamente, false de lo
   * contrario.
   */
  bool handleHttpRequest(HttpRequest &httpRequest,
                         HttpResponse &httpResponse) override;

  /**
   * @brief Obtiene la clave de ruta para la solicitud HTTP.
   * @return La clave de ruta como una cadena.
   */
  std::string getRouteKey() override;

 protected:
  /**
   * @brief maneja las colas de salida de la aplicación.
   * @param httpRequest La solicitud HTTP.
   * @param httpResponse La respuesta HTTP a construir.
   * @return true si la solicitud fue manejada correctamente, false de lo
   * contrario.
   */
  bool servePrime(HttpRequest &httpRequest, HttpResponse &httpResponse);

 private:
  /**
   * @brief Configura los encabezados de la respuesta HTTP.
   * @param httpResponse La respuesta HTTP a configurar.
   */
  void setHttpResponseHeaders(HttpResponse &httpResponse);

  /**
   * @brief Reemplaza comas codificadas en una cadena de números.
   * @param numbersStr La cadena de números a modificar.
   */
  void replaceEncodedComma(std::string &numbersStr);

  /**
   * @brief Analiza una cadena de números y los convierte en un vector de
   * enteros.
   * @param numbersStr La cadena de números a analizar.
   * @return Un vector de números enteros.
   */
  std::vector<int64_t> parseNumbers(const std::string &numbersStr);

  /**
   * @brief Construye el cuerpo de la respuesta HTTP.
   * @param httpResponse La respuesta HTTP a construir.
   * @param numbers El vector de números a incluir en el cuerpo.
   */
  void buildResponseBody(HttpResponse &httpResponse,
                         const std::vector<int64_t> &numbers);

  /**
   * @brief Construye una respuesta HTTP para una solicitud inválida.
   * @param httpResponse La respuesta HTTP a construir.
   */
  void buildInvalidRequestResponse(HttpResponse &httpResponse);

  /**
   * @brief Ejecuta la aplicación.
   * @return El estado de ejecución.
   */
  int run();

  Queue<Encapsulator<std::string, std::vector<int64_t>, bool, bool>>
      entradaCalculadoras;  ///< Cola de entrada para calculadoras de números
                           ///< primos.
  std::vector<PrimeCalculator *>
      calculators;  ///< Vector de punteros a calculadoras de números primos.
};

#endif  // PrimeWebApp_HPP
