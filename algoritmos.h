#pragma once
#include "grafo.h"
#include "solucao.h"
#include <random>

Solucao guloso_dc_mst(const Grafo& g,int d);
Solucao grasp_dc_mst(const Grafo& g,int d,double alpha,int iters,std::mt19937_64& rng);
Solucao grasp_reativo_dc_mst(const Grafo& g,int d,const std::vector<double>& alphas,int iters,int bloco,std::mt19937_64& rng);
