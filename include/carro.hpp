#ifndef CARRO_HPP
#define CARRO_HPP

#include <string>

enum Estado
{
  AGUARDANDO,
  ESTACIONADO
};

class Carro
{
  private:
    unsigned int id_;
    int tamanho_;
    Estado estado_;
    int posicao_via;

  public:
    /**
      @brief Construtor padrao da classe Carro

      *Inicializa um veiculo com valores padrao no estado AGUARDANDO

      @return Nenhuma (construtor)
    */
    Carro();

    /**
      @brief Construtor parametrizado da classe Carro

      *Cria um veiculo com tamanho em centimetros e identificacao unica

      @param tamanho espaco ocupado pelo veiculo em centimetros
      @param id identificador unico do veiculo

      @return Nenhuma (construtor)
    */
    Carro(int tamanho, unsigned int id);

    /**
      @brief Define o tamanho do veiculo

      *Atualiza o comprimento ocupado pelo veiculo em centimetros

      @param tamanho novo tamanho em centimetros

      @return void
    */
    void setTamanho(int tamanho);

    /**
      @brief Alterna o estado do veiculo

      *Muda o estado do veiculo entre AGUARDANDO e ESTACIONADO

      @return void
    */
    void trocarEstado();

    /**
      @brief Define a posicao do veiculo na via

      *Registra a posicao inicial em centimetros onde o veiculo esta estacionado

      @param posicao coordenada inicial na via em centimetros

      @return void
    */
    void setPosicao(int posicao);

    /**
      @brief Obtem o identificador do veiculo

      *Retorna o numero de identificacao unico do carro

      @return unsigned int identificador do veiculo
    */
    unsigned int getId() const;

    /**
      @brief Obtem o tamanho do veiculo

      *Retorna o espaco ocupado pelo carro em centimetros

      @return int tamanho em centimetros
    */
    int getTamanho() const;

    /**
      @brief Obtem o estado atual do veiculo

      *Retorna uma string representando se o veiculo esta AGUARDANDO ou ESTACIONADO

      @return const std::string& texto com o estado atual
    */
    std::string getEstado() const;

    /**
      @brief Obtem a posicao do veiculo na via

      *Retorna a posicao inicial em centimetros ocupada pelo carro

      @return int posicao inicial em centimetros
    */
    int getPosicao() const;
};

#endif
