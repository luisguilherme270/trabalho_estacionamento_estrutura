#ifndef ESTACIONAMENTO_HPP
#define ESTACIONAMENTO_HPP

#include "carro.hpp"
#include "avl.hpp"
#include "hash.hpp"
#include "fila.hpp"
#include <memory>

class Estacionamento
{
  private:
    int extensao_;
    int espaco_ocupado_;
    std::unique_ptr<AvlTree> vagas_;
    std::unique_ptr<AvlTree> posicoes_; 
    Tabela_Hash              lista_carros; 
    Fila                     carros_aguardando;

  public:
    /**
      @brief Construtor da classe Estacionamento

      *Inicializa a via com uma unica vaga livre de comprimento total em centimetros

      @param tamanho_centimetros extensao total da via em centimetros

      @return Nenhuma (construtor)
    */
    Estacionamento(int tamanho_centimetros);

    /**
      @brief Cadastra e tenta estacionar um novo veiculo

      *Le os dados do veiculo, busca a menor vaga compativel ou insere na fila de espera

      @return void
    */
    void cadastrarVeiculo();

    /**
      @brief Realiza a saida de um veiculo estacionado

      *Remove o carro da via, mescla vagas livres adjacentes e verifica a fila de espera

      @param id identificador unico do veiculo que esta saindo

      @return void
    */
    void saidaVeiculos(int id);

    /**
      @brief Atende o primeiro veiculo da fila de espera

      *Verifica se ha vaga disponivel para o carro da frente da fila e pergunta ao usuario se deseja estacionar

      @return void
    */
    void atenderFila();

    /**
      @brief Exibe o estado atual completo do estacionamento

      *Mostra o mapa linear da via, ocupacao, arvore de vagas, tabela hash

      @return void
    */
    void exibirStatus();
};

#endif
