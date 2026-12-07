#ifndef AVL_HPP
#define AVL_HPP

#include <memory>
#include <string>

enum trecho_disponivel
{
  OCUPADO,
  DISPONIVEL
};

enum criterio
{
  POR_VAGA,
  POR_POSICAO
};

struct Trecho
{
  int tamanho;
  int posicao, id_veiculo;
  trecho_disponivel vaga_disponivel;
};

class AvlTree
{   
  private:
    struct Trecho trecho_disponivel;
    int altura;
    const criterio criteiro_escolhido;
    std::unique_ptr<AvlTree> dir;
    std::unique_ptr<AvlTree> esq;

  public:
    /**
      @brief Construtor de um no da arvore AVL

      *Inicializa o no com os dados do trecho, altura zero e criterio de ordenacao

      @param vaga estrutura Trecho contendo tamanho, posicao, estado e ID
      @param escolha criterio de ordenacao da arvore (POR_VAGA ou POR_POSICAO)

      @return Nenhuma (construtor)
    */
    AvlTree(struct Trecho vaga, criterio escolha);

    /**
      @brief Obtem os dados do trecho armazenado no no

      *Retorna uma referencia constante para a struct Trecho do no atual

      @return const struct Trecho& dados do trecho
    */
    const struct Trecho& getTrechoDisponivel() const;

    /**
      @brief Obtem a altura do no na arvore

      *Retorna o valor armazenado no atributo altura do no

      @return int altura do no
    */
    int getAltura() const;

    /**
      @brief Retorna a altura de um ponteiro de no

      *Devolve -1 caso o ponteiro seja nulo ou a altura armazenada no no

      @param no referencia constante para o ponteiro do no

      @return int altura do no ou -1 se nulo
    */
    friend int Altura(const std::unique_ptr<AvlTree>& no);

    /**
      @brief Recalcula e atualiza a altura de um no

      *Define a altura do no como 1 mais a maior altura entre seus filhos

      @param no referencia constante para o no a ser atualizado

      @return void
    */
    void AtualizarAltura(const std::unique_ptr<AvlTree>& no);

    /**
      @brief Calcula o fator de balanceamento de um no

      *Subtrai a altura da subarvore direita da altura da subarvore esquerda

      @param no referencia constante para o no avaliado

      @return int fator de balanceamento (altura esquerda - altura direita)
    */
    int FatorBalanceamento(const std::unique_ptr<AvlTree>& no);

    /**
      @brief Insere um novo trecho na arvore AVL

      *Insere recursivamente seguindo o criterio da arvore e rebalanceia no retorno

      @param no raiz da subarvore atual
      @param trecho_a_ser_inserido dados do trecho a ser adicionado

      @return std::unique_ptr<AvlTree> nova raiz da subarvore apos insercao e balanceamento
    */
    std::unique_ptr<AvlTree> inserir(std::unique_ptr<AvlTree> no, const Trecho &trecho_a_ser_inserido);

    /**
      @brief Executa uma rotacao simples a direita

      *Reorganiza os ponteiros para corrigir desbalanceamento a esquerda e atualiza alturas

      @param no no raiz desbalanceado

      @return std::unique_ptr<AvlTree> nova raiz da subarvore rotacionada
    */
    std::unique_ptr<AvlTree> rotacaoDir(std::unique_ptr<AvlTree> no);

    /**
      @brief Executa uma rotacao simples a esquerda

      *Reorganiza os ponteiros para corrigir desbalanceamento a direita e atualiza alturas

      @param no no raiz desbalanceado

      @return std::unique_ptr<AvlTree> nova raiz da subarvore rotacionada
    */
    std::unique_ptr<AvlTree> rotacaoEsq(std::unique_ptr<AvlTree> no);

    /**
      @brief Remove um trecho da arvore AVL

      *Localiza o no correspondente, remove-o usando sucessor se necessario e rebalanceia

      @param no raiz da subarvore atual
      @param trecho trecho a ser removido

      @return std::unique_ptr<AvlTree> nova raiz da subarvore apos remocao
    */
    std::unique_ptr<AvlTree> removerNo(std::unique_ptr<AvlTree> no, const Trecho &trecho);

    /**
      @brief Busca um trecho especifico na arvore

      *Percorre a arvore comparando chaves conforme o criterio escolhido

      @param raiz raiz da subarvore onde a busca e realizada
      @param trecho trecho procurado

      @return const std::unique_ptr<AvlTree>& referencia para o no encontrado ou ponteiro nulo
    */
    const std::unique_ptr<AvlTree>& buscarElemento(const std::unique_ptr<AvlTree>& raiz, const Trecho &trecho) const;

    /**
      @brief Retorna o maior entre dois numeros inteiros

      *Funcao auxiliar utilizada no calculo de altura dos nos

      @param a primeiro valor inteiro
      @param b segundo valor inteiro

      @return int maior valor entre a e b
    */
    friend int maior(int a, int b);

    /**
      @brief Encontra o no com a menor chave da subarvore

      *Desce sempre a esquerda ate encontrar o menor elemento

      @param no raiz da subarvore avaliada

      @return const std::unique_ptr<AvlTree>& referencia para o menor no
    */
    const std::unique_ptr<AvlTree>& encontrarMin(const std::unique_ptr<AvlTree>& no);

    /**
      @brief Calcula recursivamente a altura real de uma subarvore

      *Percorre todos os nos filhos para verificar a altura efetiva da estrutura

      @param no raiz da subarvore

      @return int altura real calculada
    */
    int AlturaReal(const std::unique_ptr<AvlTree>& no);

    /**
      @brief Verifica se a arvore satisfaz as propriedades AVL

      *Checa se as alturas armazenadas sao consistentes e se o fator de balanceamento esta entre -1 e 1

      @param no raiz da arvore avaliada

      @return int 1 se for uma AVL valida ou 0 caso contrario
    */
    int ehAvl(const std::unique_ptr<AvlTree>& no);

    /**
      @brief Rebalanceia um no caso seu fator de balanceamento exceda o limite

      *Identifica os casos LL, LR, RR ou RL e aplica as rotacoes necessarias

      @param no no a ser verificado e balanceado

      @return std::unique_ptr<AvlTree> nova raiz da subarvore balanceada
    */
    std::unique_ptr<AvlTree> rebalancear(std::unique_ptr<AvlTree> no);

    /**
      @brief Busca a menor vaga disponivel que comporte o veiculo

      *Desce a arvore de vagas buscando o menor trecho com tamanho maior ou igual ao do carro

      @param no raiz da arvore de vagas disponiveis
      @param tamanho_carro comprimento do veiculo em centimetros

      @return const std::unique_ptr<AvlTree>& referencia para a melhor vaga ou ponteiro nulo
    */
    const std::unique_ptr<AvlTree>& melhorVaga(const std::unique_ptr<AvlTree>& no, int tamanho_carro);

    /**
      @brief Encontra o trecho imediatamente anterior a uma posicao na via

      *Busca na arvore de posicoes o antecessor com maior posicao inicial menor que alvo

      @param no raiz da arvore de posicoes
      @param alvo posicao inicial em centimetros do trecho de referencia

      @return const std::unique_ptr<AvlTree>& referencia para o vizinho esquerdo ou ponteiro nulo
    */
    const std::unique_ptr<AvlTree>& vizinhoEsq(const std::unique_ptr<AvlTree>& no, int alvo);

    /**
      @brief Encontra o trecho imediatamente posterior a uma posicao na via

      *Busca na arvore de posicoes o sucessor com menor posicao inicial maior que alvo

      @param no raiz da arvore de posicoes
      @param alvo posicao inicial em centimetros do trecho de referencia

      @return const std::unique_ptr<AvlTree>& referencia para o vizinho direito ou ponteiro nulo
    */
    const std::unique_ptr<AvlTree>& vizinhoDir(const std::unique_ptr<AvlTree>& no, int alvo);

    /**
      @brief Compara dois trechos segundo o criterio da arvore

      *Define a ordem entre trechoA e trechoB por posicao ou por tamanho com desempate pela posicao

      @param trechoA primeiro trecho a ser comparado
      @param trechoB segundo trecho a ser comparado

      @return bool true se trechoA deve vir antes de trechoB na arvore
    */
    bool vemAntes(const Trecho& trechoA, const Trecho& trechoB) const;

    /**
      @brief Imprime a estrutura hierarquica da arvore AVL

      *Exibe cada no indentado por nivel com tamanho, posicao, fator de balanceamento e altura

      @param raiz raiz da arvore a ser impressa
      @param nivel profundidade atual do no na impressao (padrao 0)

      @return void
    */
    void printarArvore(const std::unique_ptr<AvlTree>& raiz, int nivel = 0);

    /**
      @brief Imprime o mapa linear da via em ordem

      *Percorre a arvore de posicoes em ordem exibindo trechos livres e ocupados em metros

      @param raiz raiz da arvore de posicoes

      @return void
    */
    void printarLinear(const std::unique_ptr<AvlTree>& raiz);
};

/**
  @brief Le um valor inteiro a partir de uma linha da entrada padrao

  *Exibe uma mensagem e converte a entrada do usuario para inteiro

  @param mensagem texto exibido antes da leitura

  @return int numero inteiro digitado
*/
int receberEntrada(const std::string& mensagem);

/**
  @brief Verifica se um ponteiro unique_ptr de AvlTree e nulo

  *Auxilia nas checagens de folha ou subarvore vazia

  @param no referencia constante para o ponteiro avaliado

  @return bool true se o ponteiro for nullptr, false caso contrario
*/
bool verificarNull(const std::unique_ptr<AvlTree>& no);

#endif
