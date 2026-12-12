// Verificador independiente del caso de prueba 1.
// Compilar: g++ -std=c++17 verificar.cpp definion.cpp -o verificar
// Uso:      ./verificar smart_scheduler_ejemplo.csv
#include "implimentation.h"
#include <iostream>
#include <set>
using namespace std;
int main(int argc,char**argv){
  vector<Curso> c; cargarCSV(argv[1],c);
  vector<Seccion> a; vector<vector<Seccion>> sol; Estadisticas st;
  backtrack(c,0,a,sol,st);
  int bad=0; set<string> uniq;
  for(auto&h:sol){ string key;
    if(h.size()!=c.size()) bad++;
    for(size_t i=0;i<h.size();i++){ key+=h[i].curso+h[i].codigo+";";
      if(h[i].curso!=c[i].codigo) bad++;
      for(size_t j=i+1;j<h.size();j++){
        // independent check: minute-by-minute per day
        for(char d:h[i].dias) if(h[j].dias.find(d)!=string::npos)
          for(int m=h[i].inicio;m<h[i].fin;m++) if(m>=h[j].inicio&&m<h[j].fin){bad++;goto nx;}
        nx:;
      }}
    uniq.insert(key);}
  // brute force count without backtracking
  long long brute=0; vector<size_t> idx(c.size(),0);
  while(true){ bool ok=true;
    for(size_t i=0;i<c.size()&&ok;i++)for(size_t j=i+1;j<c.size()&&ok;j++)
      if(hayConflicto(c[i].secciones[idx[i]],c[j].secciones[idx[j]]))ok=false;
    brute+=ok; size_t k=0; while(k<c.size()&&++idx[k]==c[k].secciones.size()){idx[k]=0;k++;} if(k==c.size())break;}
  cout<<"soluciones="<<sol.size()<<" distintas="<<uniq.size()<<" errores="<<bad<<" fuerza_bruta="<<brute<<"\n";
}

