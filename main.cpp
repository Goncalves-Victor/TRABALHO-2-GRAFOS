#include "grafo.h"
#include "algoritmos.h"
#include <iostream>
#include <chrono>
#include <random>

int main(int argc,char** argv){
  if(argc<4){
    std::cout<<"Uso: ./dcmst instancia d algoritmo\n";
    return 0;
  }

  Grafo g=carregar_instancia(argv[1]);
  int d=std::stoi(argv[2]);
  std::string algo=argv[3];

  uint64_t seed=std::chrono::high_resolution_clock::now().time_since_epoch().count();
  std::mt19937_64 rng(seed);

  Solucao s;
  if(algo=="guloso") s=guloso_dc_mst(g,d);
  else if(algo=="grasp") s=grasp_dc_mst(g,d,0.3,100,rng);
  else s=grasp_reativo_dc_mst(g,d,{0.1,0.3,0.5},300,40,rng);

  int maxG = 0;
  for(int x : s.grau) maxG = std::max(maxG, x);
  std::cout << "Maior grau: " << maxG << "\n";

  std::cout<<"Seed: "<<seed<<"\n";
  std::cout<<"Viavel: "<<s.viavel<<"\n";
  std::cout<<"Custo: "<<s.custo<<"\n";
}
