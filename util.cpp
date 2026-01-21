#include "util.h"
#include <chrono>
#include <sstream>

double tempo_atual() {
  using clock=std::chrono::steady_clock;
  static auto t0=clock::now();
  return std::chrono::duration<double>(clock::now()-t0).count();
}

std::string nome_base(const std::string& caminho) {
  size_t p=caminho.find_last_of("/\\");
  return (p==std::string::npos)?caminho:caminho.substr(p+1);
}

std::vector<double> ler_alphas(const std::string& s) {
  std::vector<double> a;
  std::stringstream ss(s);
  std::string x;
  while(getline(ss,x,',')) a.push_back(stod(x));
  return a;
}
