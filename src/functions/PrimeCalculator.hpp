// Copyright 2021 Cquest
#ifndef PRIME_CALCULATOR_HPP
#define PRIME_CALCULATOR_HPP
#include <cstdint>
#include <string>
#include <vector>
#include "Assembler.hpp"
#include "Encapsulator.hpp"

/**
 * @class PrimeCalculator
 * @brief Clase que calcula los factores primos de un número dado.
 *
 * Hereda de Assembler y utiliza colas para manejar la entrada y salida de
 * datos.
 */
class PrimeCalculator
    : public Assembler<
          Encapsulator<std::string, std::vector<int64_t>, bool, bool>,
          Encapsulator<std::string, std::vector<int64_t>,
                       std::vector<std::vector<int64_t>>, bool>> {
  DISABLE_COPY(PrimeCalculator);

 public:
  /**
   * @brief Constructor que inicializa el PrimeCalculator con colas de entrada y
   * salida.
   * @param inputQueue Puntero a la cola de entrada de paquetes.
   * @param outputQueue Puntero a la cola de salida de paquetes.
   */
  PrimeCalculator(
      Queue<Encapsulator<std::string, std::vector<int64_t>, bool, bool>>
          *inputQueue,
      Queue<Encapsulator<std::string, std::vector<int64_t>,
                         std::vector<std::vector<int64_t>>, bool>>
          *outputQueue);

  /**
   * @brief Constructor por defecto.
   */
  PrimeCalculator() = default;

  /**
   * @brief Consume los mensajes en su propio hilo de ejecución.
   * @return Entero que indica el resultado de la ejecución.
   */
  int run() override;

  /**
   * @brief Sobrescribe este método para procesar cualquier dato extraído de la
   * cola.
   * @param data Paquete de datos a procesar.
   */
  void consume(Encapsulator<std::string, std::vector<int64_t>, bool, bool> data)
      override;

 private:
  /**
   * @brief Encuentra los factores primos de un número dado dentro de un rango
   * específico.
   * @param start Inicio del rango.
   * @param end Fin del rango.
   * @param number Número para el cual se calculan los factores primos.
   * @param factors Vector donde se almacenan los factores primos encontrados.
   */
  void find_primefact(int64_t start, int64_t end, int64_t number,
                      std::vector<int64_t> &factors);
};

#endif  // PRIME_CALCULATOR_HPP
