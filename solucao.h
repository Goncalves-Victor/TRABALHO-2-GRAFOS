#pragma once
#include <vector>
#include <utility>

struct Solucao {
  bool viavel = false;
  long long custo = (long long)4e18;
  std::vector<std::pair<int,int>> arestas;
  std::vector<int> grau;
};
