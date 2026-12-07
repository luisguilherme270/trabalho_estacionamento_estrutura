#include <iostream>
#include "estacionamento.hpp"

using namespace std;

int main()
{
  double tamanho_metros = 0.0;

  do
  {
    cout << "Informe o tamanho da via (em metros): ";
    cin >> tamanho_metros;
    cin.ignore();
    if (tamanho_metros <= 0)
    {
      cout << "Valor invalido. Digite um tamanho maior que zero.\n";
    }
  } while (tamanho_metros <= 0);
  int tamanho_cent = static_cast<int>(tamanho_metros * 100 + 0.5);
  Estacionamento estacionamento(tamanho_cent);

  int opcao = -1;
  do
  {
    cout << "\n===== MENU ESTACIONAMENTO =====\n";
    cout << "1 - Entrada de veiculo\n";
    cout << "2 - Saida de veiculo\n";
    cout << "3 - printar via\n";
    cout << "0 - Sair\n";
    cout << "Escolha uma opcao: ";
    cin >> opcao;
    cin.ignore();

    switch (opcao)
    {
      case 1:
        estacionamento.cadastrarVeiculo();
        break;

      case 2:
      {
        int id;
        cout << "Informe o ID do veiculo para saida: ";
        cin >> id;
        estacionamento.saidaVeiculos(id);
        break;
      }
      case 3:
      {
        estacionamento.exibirStatus();
        break;
      }
      case 0:
        cout << "Encerrando o sistema...\n";
        break;

      default:
        cout << "Opcao invalida. Tente novamente.\n";
        break;
    }
  } while (opcao != 0);

  return 0;
}
