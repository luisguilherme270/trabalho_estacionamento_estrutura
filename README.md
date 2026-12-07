# 🚗 Sistema de Gerenciamento de Estacionamento

Aplicação em linha de comando para controle dinâmico de vagas em uma via contínua utilizando alocação pelo critério *Best-Fit* (menor vaga compatível), fila de espera e busca rápida de registros.

## 📋 Informações Acadêmicas e Técnicas

* 👤 **Autor:** Luis Guilherme Viana Camargo
* 🎓 **Turma:** Eng.Comp 4
* 📚 **Matéria:** Estrutura de Dados 2
* 💻 **Linguagem:** C++ (padrão C++17)
* 🌳 **Árvore Utilizada:** Árvore AVL (dupla indexação: uma ordenada por tamanho de vaga livre e outra por posição na via)
* 🗂️ **Estruturas Auxiliares:** Tabela Hash com encadeamento separado (registro de veículos) e Fila encadeada (lista de espera)

## 📂 Estrutura do Projeto

```text
├── app/          # Arquivo principal (main.cpp) e interface de menu
├── bin/          # Executável compilado (bin/estacionamento)
├── include/      # Cabeçalhos (.hpp) com documentação Doxygen
├── obj/          # Arquivos objeto intermediários (.o)
├── src/          # Implementações (.cpp) das estruturas de dados
└── Makefile      # Automação de compilação com -Wall -Wextra -pedantic

Compila todos os módulos e gera o executável em bin/estacionamento
make all

# Executa o programa
./bin/estacionamento

# Remove os arquivos objeto e o executável gerado
make clean

mkdir -p bin
g++ -std=c++17 -Wall -Wextra -pedantic -Iinclude src/*.cpp app/main.cpp -o bin/estacionamento
./bin/estacionamento
