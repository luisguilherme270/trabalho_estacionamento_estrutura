#ifndef HASH_HPP
#define HASH_HPP
#include "carro.hpp"

struct No;

class Tabela_Hash
{
  private:
    int tamanho_tabela_, quantidade_veiculos_;
    No **veiculos_tabela_;

    /**
      @brief Calcula o indice na tabela pelo metodo da divisao

      *Aplica a funcao de dispersao h(k) = k mod m sobre a chave informada

      @param k chave numerica (ID do veiculo)

      @return int indice correspondente na tabela hash
    */
    int metodo_divisao(int k);

  public:
    /**
      @brief Construtor padrao da tabela hash

      *Aloca a tabela hash com um tamanho primo padrao

      @return Nenhuma (construtor)
    */
    Tabela_Hash();

    /**
      @brief Construtor parametrizado da tabela hash

      *Aloca a tabela hash com o tamanho primo especificado

      @param m quantidade de posicoes da tabela hash

      @return Nenhuma (construtor)
    */
    Tabela_Hash(int m);

    /**
      @brief Destrutor da tabela hash

      *Libera toda a memoria alocada para os nos encadeados e o vetor da tabela

      @return Nenhuma (destrutor)
    */
    ~Tabela_Hash();

    /**
      @brief Obtem a quantidade de veiculos armazenados

      *Retorna o total de registros atualmente inseridos na tabela hash

      @return int numero de veiculos na tabela
    */
    int getQuantidadeTabela() const;

    /**
      @brief Obtem a capacidade da tabela hash

      *Retorna o tamanho total (m) do vetor da tabela hash

      @return int tamanho da tabela
    */
    int getTamanhoTabela() const;

    /**
      @brief Obtem o ponteiro para o vetor interno da tabela

      *Retorna o vetor de ponteiros para as listas encadeadas de cada indice

      @return No** ponteiro para a estrutura interna da tabela
    */
    No **getVeiculosTabela() const;

    /**
      @brief Busca um veiculo na tabela hash pelo ID

      *Percorre a lista encadeada do indice correspondente ate encontrar o veiculo

      @param id identificador unico do veiculo buscado

      @return Carro* ponteiro para o carro encontrado ou nullptr se nao existir
    */
    Carro *buscar(unsigned int id);

    /**
      @brief Insere um novo veiculo na tabela hash

      *Adiciona o veiculo no inicio da lista encadeada do indice calculado

      @param novoCarro objeto do tipo Carro a ser armazenado

      @return void
    */
    void inserirCarro(Carro novoCarro);

    /**
      @brief Remove um veiculo da tabela hash

      *Recebe um objeto do tipo Carro e o remove da lista encadeada se estiver na tabela

      @param carroBuscar objeto do tipo Carro a ser removido

      @return void
    */
    void removerCarro(Carro carroBuscar);

    /**
      @brief Calcula o fator de carga atual da tabela

      *Divide a quantidade de veiculos armazenados pelo tamanho total da tabela

      @return double fator de carga (alpha)
    */
    double fatordeCarga() const;

    /**
      @brief Exibe a tabela hash completa no terminal

      *Imprime cada indice, sua lista de colisoes e o fator de carga atual

      @return void
    */
    void printarHash() const;
};
#endif
