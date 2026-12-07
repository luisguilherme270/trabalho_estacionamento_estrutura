#include "estacionamento.hpp"
#include "modules.hpp"
#include "carro.hpp"
#include "hash.hpp"
#include "avl.hpp"
#include "fila.hpp"
#include <memory>
#include <iostream>
#include <iomanip>
using namespace std;

Estacionamento::Estacionamento(int metros)
{
  extensao_               = metros;
  espaco_ocupado_         = 0;
  Trecho inicial;
  inicial.posicao         = 0;
  inicial.tamanho         = metros;
  inicial.vaga_disponivel = DISPONIVEL;
  inicial.id_veiculo      = -1;

  vagas_    = make_unique<AvlTree>(inicial, POR_VAGA);
  posicoes_ = make_unique<AvlTree>(inicial, POR_POSICAO);
}

void Estacionamento::cadastrarVeiculo()
{
  double input    = entradaDouble("Digite o tamanho do veículo");
  unsigned int id = entradaInt("Digite o id do veículo");
  int tamanho_cent = static_cast<int>(input * 100 + 0.5);

  if(tamanho_cent > extensao_)
  {
    cout << "veiculo ultrapassa o limite da via" << endl;
    return;
  }
  
  Carro novoCarro(tamanho_cent, id);

  
  if(lista_carros.buscar(novoCarro.getId()) != nullptr) return;

  if(verificarNull(this->vagas_))
  { 
    lista_carros.inserirCarro(novoCarro);
    carros_aguardando.inserirNaFila(novoCarro.getId());
    return;
  }
  const auto& vaga = vagas_->melhorVaga(vagas_, novoCarro.getTamanho());

  if(verificarNull(vaga))
  {
    carros_aguardando.inserirNaFila(novoCarro.getId());
    lista_carros.inserirCarro(novoCarro);
    return;
  }

  Trecho original = vaga->getTrechoDisponivel();
  Trecho trecho_carro;
  trecho_carro.tamanho = novoCarro.getTamanho();
  trecho_carro.posicao = original.posicao;
  trecho_carro.vaga_disponivel = OCUPADO;
  novoCarro.trocarEstado();
  trecho_carro.id_veiculo = novoCarro.getId();
  novoCarro.setPosicao(original.posicao);

  lista_carros.inserirCarro(novoCarro);

    

  Trecho sobra;
  sobra.tamanho = original.tamanho - novoCarro.getTamanho();
  sobra.posicao = original.posicao + novoCarro.getTamanho();
  sobra.vaga_disponivel = DISPONIVEL;
  sobra.id_veiculo = -1;

  vagas_    = vagas_->removerNo(move(vagas_), original);
  posicoes_ = posicoes_->removerNo(move(posicoes_), original);

  if(verificarNull(posicoes_)) 
    posicoes_ = make_unique<AvlTree>(trecho_carro, POR_POSICAO);
  else
    posicoes_ = posicoes_->inserir(move(posicoes_), trecho_carro);  
    
  if(sobra.tamanho > 0)
  {
    if(verificarNull(vagas_)) 
      vagas_ = make_unique<AvlTree>(sobra, POR_VAGA);
    else
      vagas_ = vagas_->inserir(move(vagas_), sobra);

    posicoes_ = posicoes_->inserir(move(posicoes_), sobra);
  }
}

void Estacionamento::saidaVeiculos(int id)
{  
  auto busca = lista_carros.buscar(id);
  if(busca == nullptr)
  {
    cout << "O id do veiculo não existe " << "ID: " << id << endl; 
    return;
  }
  if(busca->getEstado() == "AGUARDANDO")
  {
    cout << "veiculo aguardando vaga para estacionar" << "ID: " << busca->getId() << endl;
    return;
  }
  const auto& vizinho_esq = posicoes_->vizinhoEsq(posicoes_, busca->getPosicao());
  const auto& vizinho_dir = posicoes_->vizinhoDir(posicoes_, busca->getPosicao());

  Trecho novoLivre;

  novoLivre.posicao = busca->getPosicao();
  novoLivre.tamanho = busca->getTamanho();
  novoLivre.vaga_disponivel = DISPONIVEL;
  novoLivre.id_veiculo = -1;

  Trecho trecho_carro = novoLivre;
  Trecho copia_dir, copia_esq;
  bool mesclou_esq = false, mesclou_dir = false;


  if (!verificarNull(vizinho_esq) && vizinho_esq->getTrechoDisponivel().vaga_disponivel == DISPONIVEL)
  {
    copia_esq = vizinho_esq->getTrechoDisponivel();
    novoLivre.tamanho += copia_esq.tamanho;
    novoLivre.posicao = copia_esq.posicao;
    mesclou_esq = true;
  }
  if (!verificarNull(vizinho_dir) && vizinho_dir->getTrechoDisponivel().vaga_disponivel == DISPONIVEL)
  {
    copia_dir = vizinho_dir->getTrechoDisponivel();
    novoLivre.tamanho += copia_dir.tamanho;
    mesclou_dir = true;
  }
  
  posicoes_ = posicoes_->removerNo(move(posicoes_), trecho_carro);

  if (mesclou_esq)
  {
    posicoes_ = posicoes_->removerNo(move(posicoes_), copia_esq);
    vagas_    = vagas_->removerNo(move(vagas_), copia_esq);
  }
  if (mesclou_dir)
  {
    posicoes_ = posicoes_->removerNo(move(posicoes_), copia_dir);
    vagas_    = vagas_->removerNo(move(vagas_), copia_dir);
  }

  if (verificarNull(posicoes_))
    posicoes_ = make_unique<AvlTree>(novoLivre, POR_POSICAO);
  else
    posicoes_ = posicoes_->inserir(move(posicoes_), novoLivre);

  if (verificarNull(vagas_))
    vagas_ = make_unique<AvlTree>(novoLivre, POR_VAGA);
  else
    vagas_ = vagas_->inserir(move(vagas_), novoLivre);


  lista_carros.removerCarro(*busca);
  atenderFila();
}

void Estacionamento::atenderFila()
{
  while(carros_aguardando.getQntFila() > 0 && !verificarNull(vagas_))
  {
    int  id_buscarFila = carros_aguardando.getFrente();
    if(id_buscarFila == -1) return;

    auto carroBuscado = lista_carros.buscar(id_buscarFila);
    if(carroBuscado == nullptr) return;
    
    const auto& melhor_vaga = vagas_->melhorVaga(vagas_, carroBuscado->getTamanho());

    if(verificarNull(melhor_vaga)) return;

    char opcao;
    cout << "Vaga encontrada, deseja estacionar 's/n'" << ">> ";
    cin  >> opcao;

    if(opcao != 's' && opcao != 'S') break;

    int carro_retirado = carros_aguardando.removerDaFila();

    if(carro_retirado == -1) break;

    Trecho original = melhor_vaga->getTrechoDisponivel();
        
    Trecho novo;
    novo.tamanho = carroBuscado->getTamanho();
    novo.posicao = original.posicao;
    novo.vaga_disponivel = OCUPADO;
    carroBuscado->trocarEstado();
    carroBuscado->setPosicao(original.posicao);
    novo.id_veiculo = carroBuscado->getId();

    Trecho sobra;
    sobra.tamanho = original.tamanho - carroBuscado->getTamanho();
    sobra.posicao = original.posicao + carroBuscado->getTamanho();
    sobra.vaga_disponivel = DISPONIVEL;
    sobra.id_veiculo = -1;

    vagas_    = vagas_->removerNo(move(vagas_), original);
    posicoes_ = posicoes_->removerNo(move(posicoes_), original);


    if(verificarNull(posicoes_)) 
      posicoes_ = make_unique<AvlTree>(novo, POR_POSICAO);
    else
      posicoes_ = posicoes_->inserir(move(posicoes_), novo);  
    
    if(sobra.tamanho > 0)
    {
      if(verificarNull(vagas_)) 
        vagas_ = make_unique<AvlTree>(sobra, POR_VAGA);
      else
        vagas_ = vagas_->inserir(move(vagas_), sobra);

      posicoes_ = posicoes_->inserir(move(posicoes_), sobra);  
    }
    cout << "Veiculo estacionado, e retirado da fila: " << "ID: " << carro_retirado << endl;  
  }
}

void Estacionamento::exibirStatus()
{
  double via_m = extensao_ / 100.0;
  double porcentagem = (static_cast<double>(espaco_ocupado_) / extensao_) * 100.0;

  cout << fixed << setprecision(2);
  cout << "\nVia: " << via_m << " m\n";
  cout << "Ocupacao: " << porcentagem << "%\n";

  if (!verificarNull(posicoes_))
    posicoes_->printarLinear(posicoes_);

  cout << "\n\n--- Arvore de Vagas Disponiveis ---\n";
  if (!verificarNull(vagas_))
    vagas_->printarArvore(vagas_);

  lista_carros.printarHash();
}
