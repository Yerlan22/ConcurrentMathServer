// Copyright 2021 Cquest
#include "paquete.hpp"

// Constructor
Paquete::Paquete(const HttpRequest &req, const HttpResponse &res,
                 const std::vector<int64_t> &nums,
                 const std::vector<std::vector<int64_t>> &resul)
    : request(req), response(res), numeros(nums), resultados(resul) {}

// Métodos get
const HttpRequest &Paquete::getRequest() const { return request; }

const HttpResponse &Paquete::getResponse() const { return response; }

const std::vector<int64_t> &Paquete::getNumeros() const { return numeros; }

const std::vector<std::vector<int64_t>> &Paquete::getResultados() const {
  return resultados;
}

// Métodos set
void Paquete::setResultados(const std::vector<std::vector<int64_t>> &res) {
  resultados = res;
}

// Método para agregar resultados
void Paquete::addResultado(const std::vector<int64_t> &resultado) {
  resultados.push_back(resultado);
}

// Sobrecarga del operador ==
bool Paquete::operator==(const Paquete &other) const {
  return request == other.request && response == other.response &&
         numeros == other.numeros && resultados == other.resultados;
}
