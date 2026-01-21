#include "construtivo.h"
#include <algorithm>
#include <limits>
#include <vector>
#include <random>

Solucao construir_prim_rcl(
  const Grafo& g,
  int d,
  double alpha,
  std::mt19937_64& rng,
  bool aleatorio
){
  const int n = g.n;

  Solucao s;
  s.viavel = false;
  s.custo = 0;                 
  s.arestas.clear();
  s.grau.assign(n, 0);

  if (n <= 1) {
    s.viavel = true;
    s.custo = 0;
    return s;
  }
  if (d < 1) {
    return s; 
  }

  std::vector<bool> na_arvore(n, false);

  std::vector<int> melhor_u(n, -1);
  std::vector<int> melhor_w(n, std::numeric_limits<int>::max());

  int raiz = 0;
  if (aleatorio) {
    std::uniform_int_distribution<int> dist(0, n - 1);
    raiz = dist(rng);
  }

  na_arvore[raiz] = true;

  for (int v = 0; v < n; v++) {
    if (v == raiz) continue;
    if (s.grau[raiz] < d) {
      melhor_u[v] = raiz;
      melhor_w[v] = g.w(raiz, v);
    }
  }

  auto recomputar_melhor = [&](int v) {
    melhor_u[v] = -1;
    melhor_w[v] = std::numeric_limits<int>::max();
    for (int u = 0; u < n; u++) {
      if (!na_arvore[u]) continue;
      if (s.grau[u] >= d) continue;
      int w = g.w(u, v);
      if (w < melhor_w[v]) {
        melhor_w[v] = w;
        melhor_u[v] = u;
      }
    }
  };

  for (int passo = 1; passo <= n - 1; passo++) {

    int minW = std::numeric_limits<int>::max();
    int maxW = 0;

    std::vector<int> candidatos;
    candidatos.reserve(n);

    for (int v = 0; v < n; v++) {
      if (na_arvore[v]) continue;
      if (s.grau[v] >= d) continue;

      int u = melhor_u[v];
      if (u == -1) continue;
      if (!na_arvore[u]) continue;
      if (s.grau[u] >= d) {
        
        recomputar_melhor(v);
        u = melhor_u[v];
        if (u == -1) continue;
        if (s.grau[u] >= d) continue;
      }

      candidatos.push_back(v);
      minW = std::min(minW, melhor_w[v]);
      maxW = std::max(maxW, melhor_w[v]);
    }

    
    if (candidatos.empty()) {
      s.viavel = false;
      return s;
    }

    int v_escolhido = -1;

    if (!aleatorio) {
      v_escolhido = candidatos[0];
      for (int v : candidatos) {
        if (melhor_w[v] < melhor_w[v_escolhido]) v_escolhido = v;
      }
    } else {
      
      
      double limiar = (maxW == minW) ? (double)minW : ((double)minW + alpha * (double)(maxW - minW));


      std::vector<int> rcl;
      rcl.reserve(candidatos.size());
      for (int v : candidatos) {
        if ((double)melhor_w[v] <= limiar) rcl.push_back(v);
      }
      if (rcl.empty()) rcl = candidatos;

      std::uniform_int_distribution<int> pick(0, (int)rcl.size() - 1);
      v_escolhido = rcl[pick(rng)];
    }

    int u_escolhido = melhor_u[v_escolhido];

    
    if (u_escolhido < 0 || s.grau[u_escolhido] >= d || s.grau[v_escolhido] >= d) {
      s.viavel = false;
      return s;
    }

    na_arvore[v_escolhido] = true;
    s.arestas.push_back({u_escolhido, v_escolhido});
    s.grau[u_escolhido]++;
    s.grau[v_escolhido]++;
    s.custo += g.w(u_escolhido, v_escolhido);

    if (s.grau[v_escolhido] < d) {
      for (int v = 0; v < n; v++) {
        if (na_arvore[v]) continue;
        if (s.grau[v] >= d) continue;

        int w = g.w(v_escolhido, v);
        if (w < melhor_w[v]) {
          melhor_w[v] = w;
          melhor_u[v] = v_escolhido;
        }
      }
    }

  
    if (s.grau[u_escolhido] >= d) {
      for (int v = 0; v < n; v++) {
        if (na_arvore[v]) continue;
        if (melhor_u[v] == u_escolhido) {
          recomputar_melhor(v);
        }
      }
    }
  }

  s.viavel = ((int)s.arestas.size() == n - 1);
  return s;
}
