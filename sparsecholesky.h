#ifndef SPARSECHOLESKY_H
#define SPARSECHOLESKY_H 1

#include "multigraph.h"

#include <iostream>
#include <algorithm>
#include <vector>
#include <random>
#include <set>
#include <chrono>

struct CholeskyDecomposition{
  std::vector<int> P;
  std::vector<double> D;
  std::vector<std::list<Edge> > L;
};

bool operator <(const std::pair<double,Edge> &a,const std::pair<double,Edge> &b){
  return a.first<b.first;
}

CholeskyDecomposition SparseCholesky(const Multigraph &G0){
  static Multigraph G(G0);
  static std::random_device rd;
  static std::mt19937 generator(rd());
  CholeskyDecomposition ans;
  for(const auto& pair: G.adj_list){
    ans.P.push_back(pair.first);
  }
  std::shuffle(ans.P.begin(),ans.P.end(),generator);
  for(auto cur=ans.P.begin(); cur!=ans.P.end(); ++cur){
    //G.print_graph();
    auto& list_cur=G.adj_list[*cur];
    int deg=list_cur.size();
    std::uniform_real_distribution<double> real_dis(0.0,1.0);
    std::uniform_int_distribution<int> int_dis(0,deg-1);
    double d=0;
    for(const auto& edge: list_cur){
      d+=edge.weight;
    }
    ans.D.push_back(d);
    std::set<std::pair<double,Edge> > E1;
    std::vector<Edge> E2;
    double total_weight=0;
    for(auto it=list_cur.begin(); it!=list_cur.end(); ++it){
      total_weight+=(it->weight)/d;
      E1.insert(std::make_pair(total_weight,*it));
      E2.push_back(*it);
      (it->weight)/=d; //normalize
    }
    ans.L.push_back(list_cur);
    for(int i=1; i<=deg; ++i){ //=CliqueSample(G,*cur);
      double rand_real=real_dis(generator);
      int rand_int=int_dis(generator);
      Edge e1=E1.upper_bound(std::make_pair(rand_real,Edge(0,0)))->second;
      Edge e2=E2[rand_int];
      if(e1.target_vertex_id!=e2.target_vertex_id){
	G.add_edge(e1.target_vertex_id,e2.target_vertex_id,(e1.weight*e2.weight)/(e1.weight+e2.weight));
      }
    }
    G.remove_all_edges_of_vertex(*cur);
  }
  return ans;
}

#endif
