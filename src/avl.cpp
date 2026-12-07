#include "avl.hpp"
#include <utility>
#include <iostream>
#include <string>
#include <cstdlib>
#include <iomanip>

using namespace std;


// ==============================================================================
// Classe AvlTree:
// ==============================================================================

// Construtor
AvlTree::AvlTree(struct Trecho vaga, criterio escolha) : trecho_disponivel(vaga), altura(0), criteiro_escolhido(escolha), dir(nullptr), esq(nullptr) {}

// Getters
const struct Trecho& AvlTree::getTrechoDisponivel()const { return this->trecho_disponivel; }
int AvlTree::getAltura()  const { return altura; }

// Setters
int maior(int a, int b) { return (a > b) ? a : b; }

int Altura(const unique_ptr<AvlTree>& no)
{
  if(no == nullptr) return -1;
  return no->altura;
}

void AvlTree::AtualizarAltura(const std::unique_ptr<AvlTree>& no)
{
  if(no == nullptr) return;
  no->altura = 1 + maior(Altura(no->esq), Altura(no->dir));
}

int AvlTree::FatorBalanceamento(const unique_ptr<AvlTree>& no) 
{ 
  if(no == nullptr) return 0;  
  return Altura(no->esq) - Altura(no->dir);
}

unique_ptr<AvlTree> AvlTree::rotacaoDir(unique_ptr<AvlTree> y)
{
  unique_ptr<AvlTree> x  = move(y->esq);
  unique_ptr<AvlTree> T2 = move(x->dir);

  y->esq = move(T2);
  y->AtualizarAltura(y);

  x->dir = move(y);
  x->AtualizarAltura(x);

  return x;
}

unique_ptr<AvlTree> AvlTree::rotacaoEsq(unique_ptr<AvlTree> x)
{
  unique_ptr<AvlTree> y  = move(x->dir);
  unique_ptr<AvlTree> T2 = move(y->esq);
  
  x->dir = move(T2);
  x->AtualizarAltura(x);

  y->esq = move(x);
  y->AtualizarAltura(y);

  return y;
}

const unique_ptr<AvlTree>& AvlTree::encontrarMin(const unique_ptr<AvlTree>& no)
{
  if(no == nullptr) return no;

  if(no->esq == nullptr) return no;

  return this->encontrarMin(no->esq);
}


unique_ptr<AvlTree> AvlTree::removerNo(unique_ptr<AvlTree> no, const Trecho &trecho)
{
  if(no == nullptr) return nullptr;

  if(vemAntes(trecho, no->trecho_disponivel))      no->esq = this->removerNo(move(no->esq), trecho);
  else if(vemAntes(no->trecho_disponivel,trecho))  no->dir = this->removerNo(move(no->dir), trecho);
  else
  {
    if(no->dir == nullptr || no->esq == nullptr)
    {
      unique_ptr<AvlTree> filho = no->esq ? move(no->esq) : move(no->dir);
      return filho;
    }
    const unique_ptr<AvlTree>& suc = this->encontrarMin(no->dir);
    no->trecho_disponivel = suc->trecho_disponivel;
    no->dir   = this->removerNo(move(no->dir), no->trecho_disponivel);
  }

  this->AtualizarAltura(no);

  no = this->rebalancear(move(no));

  return no;
}

const unique_ptr<AvlTree>& AvlTree::buscarElemento(const unique_ptr<AvlTree>& raiz, const Trecho &trecho) const
{
  if(raiz == nullptr) return raiz;

  if(vemAntes(trecho, raiz->trecho_disponivel)) return buscarElemento(raiz->esq, trecho);
  else if(vemAntes(raiz->trecho_disponivel, trecho)) return buscarElemento(raiz->dir, trecho);

  return raiz;
}

int AvlTree::AlturaReal(const unique_ptr<AvlTree>& no)
{
  if(no == nullptr) return -1;
  return 1 + maior(this->AlturaReal(no->esq), this->AlturaReal(no->dir));
}

int AvlTree::ehAvl(const unique_ptr<AvlTree>& no)
{
  if(no == nullptr) return 1;

  if(no->altura != this->AlturaReal(no)) return 0;

  if(abs(this->FatorBalanceamento(no)) > 1) return 0;

  return this->ehAvl(no->esq) && this->ehAvl(no->dir);
}

unique_ptr<AvlTree> AvlTree::rebalancear(unique_ptr<AvlTree>no)
{
  if(no == nullptr) return no;
  
  int fb = this->FatorBalanceamento(no);

  if(fb > 1 && this->FatorBalanceamento(no->esq) >= 0) // ll
    return this->rotacaoDir(move(no));

  if(fb > 1 && this->FatorBalanceamento(no->esq) < 0) // LR
  {
    no->esq = this->rotacaoEsq(move(no->esq));
    return this->rotacaoDir(move(no));
  }

  if(fb < -1 && this->FatorBalanceamento(no->dir) <= 0)
    return this->rotacaoEsq(move(no));

  if(fb < -1 && this->FatorBalanceamento(no->dir) > 0)
  {
    no->dir = this->rotacaoDir(move(no->dir));
    return this->rotacaoEsq(move(no));
  }
  return no;
}

unique_ptr<AvlTree> AvlTree::inserir(unique_ptr<AvlTree> no, const Trecho &trecho)
{
  if(no == nullptr) return make_unique<AvlTree>(trecho, this->criteiro_escolhido);

  if(vemAntes(trecho, no->trecho_disponivel)) 
    no->esq = this->inserir(move(no->esq), trecho);
  else if(vemAntes(no->trecho_disponivel, trecho))
    no->dir = this->inserir(move(no->dir), trecho);

  this->AtualizarAltura(no);
  no = this->rebalancear(move(no));  
  return no;
}

const unique_ptr<AvlTree>& AvlTree::melhorVaga(const unique_ptr<AvlTree>& no, int tamanho_carro)
{ 
  if(verificarNull(no)) return no;

  if(no->trecho_disponivel.tamanho >= tamanho_carro)
  {
    auto& mlhr_caso = this->melhorVaga(no->esq, tamanho_carro);
    return (verificarNull(mlhr_caso)) ? no : mlhr_caso;
  }
  else
    return this->melhorVaga(no->dir, tamanho_carro);
}

const unique_ptr<AvlTree>& AvlTree::vizinhoEsq(const unique_ptr<AvlTree>&no, int alvo)
{
  if(verificarNull(no)) return no;

  if(no->trecho_disponivel.posicao < alvo)
  {
    const auto& candidato_valido = this->vizinhoEsq(no->dir, alvo);
    return (verificarNull(candidato_valido)) ? no : candidato_valido;
  }
  else
    return this->vizinhoEsq(no->esq, alvo);
}

const unique_ptr<AvlTree>& AvlTree::vizinhoDir(const unique_ptr<AvlTree>&no, int alvo)
{
  if(verificarNull(no)) return no;

  if(no->trecho_disponivel.posicao > alvo)
  {
    const auto& candidato_valido = this->vizinhoDir(no->esq, alvo);
    return (verificarNull(candidato_valido)) ? no : candidato_valido;
  }
  else
    return this->vizinhoDir(no->dir, alvo);
}

void AvlTree::printarArvore(const unique_ptr<AvlTree>& raiz, int nivel)
{
  if(verificarNull(raiz)) return;

  int fator_balanceamento = this->FatorBalanceamento(raiz);

  printarArvore(raiz->dir, nivel + 1);

  for(int i = 0; i < nivel; ++i)
  {
    cout << "    ";
  }

  cout << "[Tam: " << raiz->trecho_disponivel.tamanho
       << " | Pos: " << raiz->trecho_disponivel.posicao
       << " | FB: " << fator_balanceamento
       << " | H: " << raiz->getAltura() << "]" << endl;

  printarArvore(raiz->esq, nivel + 1);
}

void AvlTree::printarLinear(const unique_ptr<AvlTree>& raiz)
{
  if(verificarNull(raiz)) return;

  printarLinear(raiz->esq);

  double tamanho_metros = raiz->trecho_disponivel.tamanho / 100.0;
  cout << fixed << setprecision(2);

  if(raiz->trecho_disponivel.vaga_disponivel == DISPONIVEL)
    cout << "[livre " << tamanho_metros << "] ";
  else
    cout << "[" << raiz->trecho_disponivel.id_veiculo << " " << tamanho_metros << "] ";

  printarLinear(raiz->dir);
}

int receberEntrada(const string& mensagem)
{
  cin.ignore();
  string entrada;
  cout << mensagem << ">> ";

  getline(cin, entrada);

  return stoi(entrada);
}

bool verificarNull(const unique_ptr<AvlTree>& no)
{
  if(no == nullptr) return true;

  return false;
}

//funcao que verifica a vagas
bool AvlTree::vemAntes(const Trecho& trechoA, const Trecho& trechoB) const
{
  if(this->criteiro_escolhido == POR_POSICAO)
    return (trechoA.posicao < trechoB.posicao) ? true : false;

  if(trechoA.tamanho < trechoB.tamanho) 
    return true;
  else if(trechoA.tamanho > trechoB.tamanho)
    return false; 

  return (trechoA.posicao < trechoB.posicao) ? true : false;
}
