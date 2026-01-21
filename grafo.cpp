#include "grafo.h"
#include "util.h"
#include <fstream>
#include <cmath>
#include <stdexcept>

static int inferir_n(const std::string& nome) {
  int p = nome.size() - 1;
  while (p >= 0 && isdigit(nome[p])) p--;
  std::string num = nome.substr(p + 1);

  if (num.size() == 3) {
    int v = stoi(num);
    if (v >= 100 && v <= 109) return 100;
    return stoi(num.substr(0,2));
  }
  return stoi(num.substr(0,2));
}

Grafo carregar_instancia(const std::string& caminho) {
  std::string base = nome_base(caminho);
  int n = inferir_n(base);

  std::ifstream fin(caminho);
  if (!fin) throw std::runtime_error("Erro ao abrir arquivo");

  std::vector<long long> dados;
  long long x;
  while (fin >> x) dados.push_back(x);

  Grafo g;
  g.n = n;
  g.peso.assign(n*n, 0);

  auto set = [&](int i,int j,int v){
    g.peso[i*n+j]=v;
    g.peso[j*n+i]=v;
  };

  if (base.rfind("crd",0)==0) {
    for (int i=0;i<n;i++)
      for (int j=0;j<i;j++) {
        long long dx=dados[2*i]-dados[2*j];
        long long dy=dados[2*i+1]-dados[2*j+1];
        set(i,j,(int)std::sqrt(dx*dx+dy*dy));
      }
  } else {
    int k=0;
    for (int i=0;i<n;i++)
      for (int j=0;j<i;j++)
        set(i,j,(int)dados[k++]);
  }
  return g;
}
