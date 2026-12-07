#ifndef MODULES_HPP
#define MODULES_HPP

#include <iostream>
#include <string>

/**
  @brief Le uma linha de texto da entrada padrao

  *Limpa o buffer e exibe uma mensagem solicitando uma string ao usuario

  @param mensagem texto exibido antes da leitura

  @return std::string texto digitado pelo usuario
*/
inline std::string entrada(const std::string& mensagem)
{
  std::string input;

  std::cout << mensagem << ">> ";
  std::getline(std::cin, input);

  return input;
}

/**
  @brief Le um numero inteiro da entrada padrao

  *Limpa o buffer, exibe uma mensagem e converte a linha lida para int

  @param mensagem texto exibido antes da leitura

  @return int valor inteiro informado pelo usuario
*/
inline int entradaInt(const std::string &mensagem)
{
  std::string input;
  std::cout << mensagem << ">> ";

  std::getline(std::cin, input);
  return stoi(input);
}

/**
  @brief Le um numero decimal da entrada padrao

  *Exibe uma mensagem e converte a linha lida para double

  @param mensagem texto exibido antes da leitura

  @return double valor decimal informado pelo usuario
*/
inline double entradaDouble(const std::string &mensagem)
{
  std::string input;
  std::cout << mensagem << ">> ";

  std::getline(std::cin, input);
  return stod(input);
}

#endif
