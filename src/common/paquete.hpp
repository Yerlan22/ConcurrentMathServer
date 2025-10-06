// Copyright 2021 Cquest
#ifndef PAQUETE_HPP
#define PAQUETE_HPP
#include <cstdint>
#include <vector>
#include "HttpRequest.hpp"
#include "HttpResponse.hpp"


/**
 * @class Paquete
 * @brief Clase que encapsula una solicitud HTTP, una respuesta HTTP y un número
 * para procesamiento.
 */
class Paquete {
 public:
  /**
   * @brief Constructor que inicializa un Paquete con una solicitud HTTP, una
   * respuesta HTTP y números y resultados.
   * @param req Objeto HttpRequest.
   * @param res Objeto HttpResponse.
   * @param nums Vector de números asociado al paquete.
   * @param resul Vector de vectores de resultados asociado al paquete.
   */
  Paquete(const HttpRequest &req, const HttpResponse &res,
          const std::vector<int64_t> &nums,
          const std::vector<std::vector<int64_t>> &resul);

  /**
   * @brief Obtiene la solicitud HTTP.
   * @return Referencia constante al objeto HttpRequest.
   */
  const HttpRequest &getRequest() const;

  /**
   * @brief Obtiene la respuesta HTTP.
   * @return Referencia constante al objeto HttpResponse.
   */
  const HttpResponse &getResponse() const;

  /**
   * @brief Obtiene el vector de números asociado al paquete.
   * @return Vector de números asociado al paquete.
   */
  const std::vector<int64_t> &getNumeros() const;

  /**
   * @brief Obtiene los resultados calculados.
   * @return Referencia constante al vector de vectores de resultados.
   */
  const std::vector<std::vector<int64_t>> &getResultados() const;

  /**
   * @brief Establece los resultados calculados.
   * @param res Vector de vectores de resultados a establecer.
   */
  void setResultados(const std::vector<std::vector<int64_t>> &res);

  /**
   * @brief Agrega un resultado al vector de resultados.
   * @param resultado Vector de resultados a agregar.
   */
  void addResultado(const std::vector<int64_t> &resultado);

  /**
   * @brief Sobrecarga del operador de igualdad.
   * @param other Otro objeto Paquete para comparar.
   * @return true si los objetos son iguales, false en caso contrario.
   */
  bool operator==(const Paquete &other) const;

 private:
  HttpRequest request;          ///< Solicitud HTTP.
  HttpResponse response;        ///< Respuesta HTTP.
  std::vector<int64_t> numeros;  ///< Vector de números asociado al paquete.
  std::vector<std::vector<int64_t>>
      resultados;  ///< Vector de vectores de resultados calculados.
};

#endif  // PAQUETE_HPP
