#include <iostream>
#include <string>
#include <algorithm>
#include <iomanip>

using namespace std;

// 1. ESTRUTURA PARA REPRESENTAR O ALUNO
struct Aluno {
    int matricula;
    string nome;
    string curso;
    float nota1;
    float nota2;
    float mediaFinal;

    // Construtor: calcula a média final automaticamente no momento da criação
    Aluno(int mat, string n, string c, float n1, float n2) {
        matricula = mat;
        nome = n;
        curso = c;
        nota1 = n1;
        nota2 = n2;
        mediaFinal = (n1 + n2) / 2.0f; 
    }
};

// 2. ESTRUTURA DOS NÓS DA ÁRVORE AVL(FUNCIONANDO COMO MAPA)
struct NoAVL {
    int chave;          // Matrícula utilizada como chave do "mapa"
    Aluno* aluno;       // Ponteiro para o registro com os dados do aluno
    NoAVL* esquerdo;
    NoAVL* direito;
    int altura;

    // Construtor do nó: todo novo nó inserido em uma AVL nasce como folha(altura = 1)
    NoAVL(Aluno* al) {
        chave = al->matricula;
        aluno = al;
        esquerdo = nullptr;
        direito = nullptr;
        altura = 1;
    }
};

// 3. CLASSE DA ÁRVORE AVL
class ArvoreAVL {
private:
    NoAVL* raiz;

    // Retorna a altura de um nó de forma segura contra ponteiros nulos
    int obterAltura(NoAVL* no) {
        return no ? no->altura : 0;
    }

    // Calcula o Fator de Balanceamento: FB = Altura_Esquerda - Altura_Direita
    int obterFatorBalanceamento(NoAVL* no) {
        return no ? obterAltura(no->esquerdo) - obterAltura(no->direito) : 0;
    }

    // Rotação Simples à Direita(usada quando o desbalanceamento é para a esquerda)
    NoAVL* rotacaoDireita(NoAVL* y) {
        NoAVL* x = y->esquerdo;
        NoAVL* T2 = x->direito;

        // Executa a rotação propriamente dita
        x->direito = y;
        y->esquerdo = T2;

        // Atualiza as alturas dos nós afetados (o cálculo depende da altura dos filhos)
        y->altura = max(obterAltura(y->esquerdo), obterAltura(y->direito)) + 1;
        x->altura = max(obterAltura(x->esquerdo), obterAltura(x->direito)) + 1;

        // Retorna a nova raiz da subárvore modificada
        return x;
    }

    // Rotação Simples à Esquerda(usada quando o desbalanceamento é para a direita)
    NoAVL* rotacaoEsquerda(NoAVL* x) {
        NoAVL* y = x->direito;
        NoAVL* T2 = y->esquerdo;

        // Executa a rotação propriamente dita
        y->esquerdo = x;
        x->direito = T2;

        // Atualiza as alturas dos nós afetados
        x->altura = max(obterAltura(x->esquerdo), obterAltura(x->direito)) + 1;
        y->altura = max(obterAltura(y->esquerdo), obterAltura(y->direito)) + 1;

        // Retorna a nova raiz da subárvore modificada
        return y;
    }

    // Função recursiva interna para inserção e balanceamento automático
    NoAVL* inserirRecursivo(NoAVL* no, Aluno* aluno) {
        // 1. Executa a inserção padrão de uma Árvore Binária de Busca
        if (!no) return new NoAVL(aluno);

        if (aluno->matricula < no->chave)
            no->esquerdo = inserirRecursivo(no->esquerdo, aluno);
        else if (aluno->matricula > no->chave)
            no->direito = inserirRecursivo(no->direito, aluno);
        else {
            // Chaves duplicadas não são permitidas
            cout << "\n[Erro] Ja existe um aluno cadastrado com a matricula " << aluno->matricula << ".\n";
            return no;
        }

        // 2. Atualiza a altura do nó pai atual de baixo para cima
        no->altura = max(obterAltura(no->esquerdo), obterAltura(no->direito)) + 1;

        // 3. Obtém o Fator de Balanceamento para verificar se houve desbalanceamento
        int fb = obterFatorBalanceamento(no);

        // --- CASOS DE DESBALANCEAMENTO ---

        // Caso Esquerda-Esquerda (Sinais iguais positivos)
        if (fb > 1 && aluno->matricula < no->esquerdo->chave)
            return rotacaoDireita(no);

        // Caso Direita-Direita (Sinais iguais negativos)
        if (fb < -1 && aluno->matricula > no->direito->chave)
            return  rotacaoEsquerda(no);

        // Caso Esquerda-Direita (Sinais opostos, exige rotação dupla)
        if (fb > 1 && aluno->matricula > no->esquerdo->chave) {
            no->esquerdo =  rotacaoEsquerda(no->esquerdo);
            return rotacaoDireita(no);
        }

        // Caso Direita-Esquerda (Sinais opostos, exige rotação dupla)
        if (fb < -1 && aluno->matricula < no->direito->chave) {
            no->direito = rotacaoDireita(no->direito);
            return  rotacaoEsquerda(no);
        }

        return no;
    }

    // Percurso Em-Ordem: Esquerda -> Raiz -> Direita(Garante a ordenação crescente por matrícula)
    void emOrdem(NoAVL* no) {
        if (no) {
            emOrdem(no->esquerdo);
            cout << left << setw(12) << no->aluno->matricula 
                 << setw(25) << no->aluno->nome 
                 << setw(20) << no->aluno->curso 
                 << fixed << setprecision(2) << no->aluno->mediaFinal << "\n";
            emOrdem(no->direito);
        }
    }

    // Função auxiliar para acumular de forma recursiva as médias e a contagem total de alunos
    void calcularAcumulados(NoAVL* no, float& somaMedias, int& totalAlunos) {
        if (no) {
            calcularAcumulados(no->esquerdo, somaMedias, totalAlunos);
            somaMedias += no->aluno->mediaFinal;
            totalAlunos++;
            calcularAcumulados(no->direito, somaMedias, totalAlunos);
        }
    }

    // Função para liberar a memória alocada dinamicamente ao fechar o programa
    void destruirArvore(NoAVL* no) {
        if (no) {
            destruirArvore(no->esquerdo);
            destruirArvore(no->direito);
            delete no->aluno; // Libera os dados do aluno
            delete no;        // Libera o nó da árvore
        }
    }

public:
    ArvoreAVL() { raiz = nullptr; }
    
    ~ArvoreAVL() { destruirArvore(raiz); }

    // Interface pública de inserção
    void inserir(Aluno* aluno) {
        raiz = inserirRecursivo(raiz, aluno);
    }

    // Interface pública de busca iterativa (eficiente e economiza pilha de execução)
    Aluno* buscar(int matricula) {
        NoAVL* atual = raiz;
        while (atual) {
            if (matricula == atual->chave) return atual->aluno;
            atual = (matricula < atual->chave) ? atual->esquerdo : atual->direito;
        }
        return nullptr;
    }

    // Interface pública para listar os dados formatados
    void listar() {
        if (!raiz) {
            cout << "Nenhum aluno cadastrado no sistema.\n";
            return;
        }
        cout << "\n----------------------------------------------------------------------\n";
        cout << left << setw(12) << "MATRICULA" << setw(25) << "NOME" << setw(20) << "CURSO" << "MEDIA FINAL\n";
        cout << "----------------------------------------------------------------------\n";
        emOrdem(raiz);
        cout << "----------------------------------------------------------------------\n";
    }

    // Interface pública para calcular e exibir a estatística de médias gerais
    void exibirMediaGeral() {
        float somaMedias = 0.0f;
        int totalAlunos = 0;
        calcularAcumulados(raiz, somaMedias, totalAlunos);

        if (totalAlunos == 0) {
            cout << "\nNao ha alunos registrados para calcular a media geral da turma.\n";
        } else {
            float mediaGeral = somaMedias / totalAlunos;
            cout << "\n====================================\n";
            cout << "      ESTATISTICAS DA TURMA       \n";
            cout << "====================================\n";
            cout << "Total de alunos cadastrados: " << totalAlunos << "\n";
            cout << "Media geral das medias finais: " << fixed << setprecision(2) << mediaGeral << "\n";
            cout << "====================================\n";
        }
    }
};

// 4. MENU INTERATIVO(INTERFACE PRINCIPAL)
int main() {
    ArvoreAVL sistema;
    int opcao;

    do {
        cout << "\n====================================\n";
        cout << "    SISTEMA DE GESTAO DE ALUNOS     \n";
        cout << "====================================\n";
        cout << "1 - Inserir aluno\n";
        cout << "2 - Buscar aluno\n";
        cout << "3 - Listar alunos em ordem\n";
        cout << "4 - Exibir a media geral da turma\n";
        cout << "5 - Sair\n";
        cout << "====================================\n";
        cout << "Escolha uma opcao: ";
        
        // Validação básica para evitar loops infinitos se o usuário digitar letras no menu
        if (!(cin >> opcao)) {
            cout << "\n[Erro] Entrada invalida. Por favor, escolha um numero entre 1 e 5.\n";
            cin.clear();
            cin.ignore(10000, '\n');
            continue;
        }

        if (opcao == 1) {
            int mat;
            string nome, curso;
            float n1, n2;

            cout << "\nDigite a matricula (apenas numeros): ";
            cin >> mat;

            // Verifica antecipadamente se a matrícula já existe para evitar coletar o resto dos dados à toa
            if (sistema.buscar(mat) != nullptr) {
                cout << "\n[Erro] Esta matricula ja esta associada a outro aluno!\n";
                continue;
            }

            cin.ignore(); // Limpa o caractere '\n' deixado pelo cin antes de usar getline
            cout << "Digite o nome completo: ";
            getline(cin, nome);
            cout << "Digite o curso: ";
            getline(cin, curso);
            cout << "Digite a Nota 1: ";
            cin >> n1;
            cout << "Digite a Nota 2: ";
            cin >> n2;

            // Criação do aluno dinamicamente(será guardado de forma persistente dentro da árvore)
            Aluno* novoAluno = new Aluno(mat, nome, curso, n1, n2);
            sistema.inserir(novoAluno);
            cout << "\n[Sucesso] Aluno cadastrado com sucesso e AVL balanceada!\n";

        } else if (opcao == 2) {
            int mat;
            cout << "\nDigite a matricula do aluno que deseja buscar: ";
            cin >> mat;

            Aluno* resultado = sistema.buscar(mat);
            if (resultado) {
                cout << "\n====================================\n";
                cout << "         REGISTRO ENCONTRADO        \n";
                cout << "====================================\n";
                cout << "Matricula:   " << resultado->matricula << "\n";
                cout << "Nome:        " << resultado->nome << "\n";
                cout << "Curso:       " << resultado->curso << "\n";
                cout << "Nota 1:      " << fixed << setprecision(2) << resultado->nota1 << "\n";
                cout << "Nota 2:      " << resultado->nota2 << "\n";
                cout << "Media Final: " << resultado->mediaFinal << "\n";
                cout << "====================================\n";
            } else {
                cout << "\n[Aviso] Aluno nao encontrado com a matricula informada.\n";
            }

        } else if (opcao == 3) {
            sistema.listar();

        } else if (opcao == 4) {
            sistema.exibirMediaGeral();
        }

    } while (opcao != 5);

    cout << "\nEncerrando a aplicacao... Memoria liberada. Ate logo!\n";
    return 0;
}