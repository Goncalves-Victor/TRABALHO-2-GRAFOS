#pragma once
#include <vector>
#include <string>

struct Grafo {
  int n = 0;
  std::vector<int> peso;

  int w(int i, int j) const {
    return peso[i * n + j];
  }
};

Grafo carregar_instancia(const std::string& caminho);
