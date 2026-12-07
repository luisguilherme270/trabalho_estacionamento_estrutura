#include "fila.hpp"
#include <iostream>

using namespace std;

noFila::noFila(int id) : id_fila(id), proximo(nullptr) {}

Fila::Fila() : inicio(nullptr), fim(nullptr), qnt_fila(0) {}


void Fila::inserirNaFila(int id)
{
  if(this->inicio == nullptr)
  {
    auto novoNaFila = new noFila(id);
    this->inicio = novoNaFila;
    this->fim    = novoNaFila;
    this->qnt_fila++;
    return;
  }

  auto novoNaFila = new noFila(id);

  this->fim->proximo = novoNaFila;
  this->fim = novoNaFila;
  this->qnt_fila++;
  return;
}

int Fila::removerDaFila()
{ 
  int id = 0;
  if(this->inicio == nullptr) return -1;
  
  auto aux     = inicio;
  this->inicio = this->inicio->proximo;

  if(this->inicio == nullptr) this->fim = nullptr;

  id = aux->id_fila;
  
  delete aux;
  this->qnt_fila--;

  return id;
}

const noFila *Fila::buscarFila(int id)
{
  auto aux = this->inicio;
  while(aux != nullptr && aux->id_fila != id)
  {
    aux = aux->proximo;
  }

  return aux;
}

Fila::~Fila()
{ 
  while(inicio != nullptr)
  {
    auto aux = inicio;
    inicio = inicio->proximo;
    delete aux;
  }
}

int Fila::getQntFila() const { return this->qnt_fila; }
int Fila::getFrente() const { return (inicio) ? inicio->id_fila : -1; }

