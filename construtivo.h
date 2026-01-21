#pragma once
#include "grafo.h"
#include "solucao.h"
#include <random>

Solucao construir_prim_rcl(
  const Grafo& g,
  int d,
  double alpha,
  std::mt19937_64& rng,
  bool aleatorio
);
