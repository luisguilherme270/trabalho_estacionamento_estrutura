#ifndef FILA_HPP
#define FILA_HPP

#include "carro.hpp"

struct noFila
{
  int id_fila;
  noFila *proximo;

  /**
    @brief Construtor do no da fila de espera

    *Inicializa um no com o ID do veiculo e ponteiro proximo nulo

    @param id identificador unico do veiculo na fila

    @return Nenhuma (construtor)
  */
  noFila(int id);
};

struct Fila
{
  noFila *inicio, *fim;
  int qnt_fila;

  /**
    @brief Construtor padrao da fila de espera

    *Inicializa uma fila vazia com ponteiros nulos e contador zerado

    @return Nenhuma (construtor)
  */
  Fila();

  /**
    @brief Destrutor da fila de espera

    *Desaloca todos os nos restantes da fila ao encerrar o objeto

    @return Nenhuma (destrutor)
  */
  ~Fila();

  /**
    @brief Insere um veiculo no final da fila de espera

    *Aloca um novo no com o ID informado e o encadeia no fim da fila

    @param id identificador unico do veiculo que vai aguardar vaga

    @return void
  */
  void inserirNaFila(int id);

  /**
    @brief Remove e retorna o primeiro veiculo da fila

    *Retira o no do inicio da fila, libera sua memoria e atualiza o ponteiro inicio

    @return int ID do veiculo removido ou -1 se a fila estiver vazia
  */
  int removerDaFila();

  /**
    @brief Busca um veiculo na fila pelo seu ID

    *Percorre a fila do inicio ao fim procurando o identificador informado

    @param id identificador unico do veiculo buscado

    @return const noFila* ponteiro para o no encontrado ou nullptr se nao existir
  */
  const noFila *buscarFila(int id);

  /**
    @brief Obtem a quantidade de veiculos na fila

    *Retorna o numero total de carros aguardando vaga

    @return int total de elementos na fila
  */
  int getQntFila() const;

  /**
    @brief Consulta o ID do primeiro veiculo da fila sem remove-lo

    *Retorna o identificador do carro que esta aguardando ha mais tempo

    @return int ID do veiculo na frente da fila ou -1 se estiver vazia
  */
  int getFrente() const;
};

#endif
