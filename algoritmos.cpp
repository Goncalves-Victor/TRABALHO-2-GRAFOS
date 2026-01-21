#include "algoritmos.h"
#include "construtivo.h"
#include <algorithm>
#include <limits>
#include <vector>
#include <random>

Solucao guloso_dc_mst(const Grafo& g,int d){
  std::mt19937_64 rng(0);
  return construir_prim_rcl(g,d,0.0,rng,false);
}

Solucao grasp_dc_mst(const Grafo& g,int d,double alpha,int iters,std::mt19937_64& rng){
  Solucao melhor;
  melhor.viavel = false;
  melhor.custo = (long long)4e18;

  for(int i=0;i<iters;i++){
    auto s = construir_prim_rcl(g,d,alpha,rng,true);
    if(s.viavel && s.custo < melhor.custo) melhor = s;
  }
  return melhor;
}

Solucao grasp_reativo_dc_mst(
  const Grafo& g,
  int d,
  const std::vector<double>& alphas,
  int iters,
  int bloco,
  std::mt19937_64& rng
){
  const int m = (int)alphas.size();
  Solucao melhor_global;
  melhor_global.viavel = false;
  melhor_global.custo = (long long)4e18;

  if(m == 0) return melhor_global;
  if(bloco <= 0) bloco = 40;

  // Probabilidades iniciais iguais
  std::vector<double> prob(m, 1.0 / m);

  // Estatísticas por alpha
  std::vector<int> usado(m, 0);
  std::vector<long long> melhor_por_alpha(m, (long long)4e18);

  std::uniform_real_distribution<double> U(0.0, 1.0);

  auto escolhe_alpha = [&](){
    double r = U(rng);
    double acc = 0.0;
    for(int i=0;i<m;i++){
      acc += prob[i];
      if(r <= acc) return i;
    }
    return m-1;
  };

  auto atualiza_prob = [&](){
    std::vector<double> q(m, 0.0);
    double soma = 0.0;

    long long bg = (melhor_global.viavel ? melhor_global.custo : (long long)4e18);

    for(int i=0;i<m;i++){
      double base = 1e-9;
      if(usado[i] == 0 || melhor_por_alpha[i] >= (long long)3e18 || bg >= (long long)3e18){
        q[i] = base;
      } else {
        q[i] = std::max(base, (double)bg / (double)melhor_por_alpha[i]);
      }
      soma += q[i];
    }

    for(int i=0;i<m;i++) prob[i] = q[i] / soma;
  };

  for(int it=1; it<=iters; it++){
    int idx = escolhe_alpha();
    double a = alphas[idx];

    auto s = construir_prim_rcl(g,d,a,rng,true);
    usado[idx]++;

    if(s.viavel){
      if(s.custo < melhor_por_alpha[idx]) melhor_por_alpha[idx] = s.custo;
      if(!melhor_global.viavel || s.custo < melhor_global.custo) melhor_global = s;
    }

    if(it % bloco == 0){
      atualiza_prob();
    }
  }

  return melhor_global;
}
