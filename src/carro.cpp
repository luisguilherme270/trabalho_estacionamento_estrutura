#include "carro.hpp"
#include <iostream>
#include <string>
using namespace std;

// ==============================================================================
// Classe Carro
// ==============================================================================

//Construtor
Carro::Carro(){}
Carro::Carro(int tamanho, unsigned int id) : id_(id),tamanho_(tamanho), estado_(AGUARDANDO), posicao_via(-1) {}

//Setters
void Carro::setTamanho(int tamanho) { tamanho_ = tamanho; }
void Carro::trocarEstado() 
{ 
  if(estado_ == AGUARDANDO) estado_ = ESTACIONADO; 
  else estado_ = AGUARDANDO;
}
void Carro::setPosicao(int posicao) { this->posicao_via = posicao; }

//Getters
unsigned int Carro::getId() const { return id_; }
int Carro::getTamanho() const { return tamanho_; }
string Carro::getEstado() const 
{
  if(estado_ == 0) return "AGUARDANDO";

  return "ESTACIONADO";
}
int Carro::getPosicao() const { return this->posicao_via; }
