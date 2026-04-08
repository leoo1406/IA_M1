#include <iostream>
#include <vector>
#include <queue>
#include <stack>
#include <chrono>
#include <iomanip>

using namespace std;
using namespace chrono;

// Estado do tabuleiro: rainhas[i] = coluna da rainha na linha i
struct Estado {
    vector<int> rainhas;
};

// Resultado de uma busca
struct Resultado {
    bool encontrou;
    vector<int> solucao;
    long long estadosExplorados;
    long long picoMemoria;       // maximo de estados simultaneos na fila/pilha
    double tempoMs;
};

// Verifica se colocar uma rainha na linha 'linha' e coluna 'col'
// eh seguro considerando as rainhas ja posicionadas.
bool ehSeguro(const vector<int>& rainhas, int linha, int col) {
    for (int i = 0; i < linha; i++) {
        if (rainhas[i] == col)
            return false;
        if (abs(rainhas[i] - col) == abs(i - linha))
            return false;
    }
    return true;
}

// Imprime o tabuleiro de uma solucao
void imprimirTabuleiro(const vector<int>& solucao, int N) {
    cout << "\n    ";
    for (int c = 0; c < N; c++)
        cout << setw(2) << c;
    cout << "\n";
    for (int i = 0; i < N; i++) {
        cout << "  " << setw(2) << i << " ";
        for (int j = 0; j < N; j++)
            cout << (solucao[i] == j ? "Q " : ". ");
        cout << "\n";
    }
    cout << "\n";
}

// Estima memoria em KB: cada estado tem um vector<int> com ate N inteiros
// mais o overhead do proprio vector (~24 bytes) e do struct
double estimarMemoriaKB(long long picoEstados, int N) {
    long long bytePorEstado = 24 + (long long)N * sizeof(int); // vector overhead + dados
    return (picoEstados * bytePorEstado) / 1024.0;
}

// ============================================================
//  BUSCA EM LARGURA (BFS)
// ============================================================
Resultado bfs(int N) {
    Resultado res = { false, {}, 0, 0, 0 };
    auto inicio = high_resolution_clock::now();

    queue<Estado> fila;
    fila.push({ {} });
    long long pico = 1;

    while (!fila.empty()) {
        Estado atual = fila.front();
        fila.pop();
        res.estadosExplorados++;

        int linha = (int)atual.rainhas.size();

        if (linha == N) {
            res.encontrou = true;
            res.solucao = atual.rainhas;
            break;
        }

        for (int col = 0; col < N; col++) {
            if (ehSeguro(atual.rainhas, linha, col)) {
                Estado filho;
                filho.rainhas = atual.rainhas;
                filho.rainhas.push_back(col);
                fila.push(filho);
            }
        }

        if ((long long)fila.size() > pico)
            pico = (long long)fila.size();
    }

    res.picoMemoria = pico;
    auto fim = high_resolution_clock::now();
    res.tempoMs = duration_cast<microseconds>(fim - inicio).count() / 1000.0;
    return res;
}

// ============================================================
//  BUSCA EM PROFUNDIDADE (DFS)
// ============================================================
Resultado dfs(int N) {
    Resultado res = { false, {}, 0, 0, 0 };
    auto inicio = high_resolution_clock::now();

    stack<Estado> pilha;
    pilha.push({ {} });
    long long pico = 1;

    while (!pilha.empty()) {
        Estado atual = pilha.top();
        pilha.pop();
        res.estadosExplorados++;

        int linha = (int)atual.rainhas.size();

        if (linha == N) {
            res.encontrou = true;
            res.solucao = atual.rainhas;
            break;
        }

        for (int col = N - 1; col >= 0; col--) {
            if (ehSeguro(atual.rainhas, linha, col)) {
                Estado filho;
                filho.rainhas = atual.rainhas;
                filho.rainhas.push_back(col);
                pilha.push(filho);
            }
        }

        if ((long long)pilha.size() > pico)
            pico = (long long)pilha.size();
    }

    res.picoMemoria = pico;
    auto fim = high_resolution_clock::now();
    res.tempoMs = duration_cast<microseconds>(fim - inicio).count() / 1000.0;
    return res;
}

// ============================================================
//  MAIN
// ============================================================
int main() {
    cout << "============================================================\n";
    cout << "   PROBLEMA DAS N-RAINHAS: BFS vs DFS\n";
    cout << "============================================================\n\n";

    int tamanhos[] = { 8, 10, 12 };

    // Tabela de tempo e estados
    cout << "+---------+----------------+----------------+----------------+----------------+\n";
    cout << "|    N    |   BFS Tempo    | BFS Estados    |   DFS Tempo    | DFS Estados    |\n";
    cout << "+---------+----------------+----------------+----------------+----------------+\n";

    // Guarda resultados para a tabela de memoria
    Resultado resultBfs[3], resultDfs[3];

    for (int i = 0; i < 3; i++) {
        int N = tamanhos[i];
        resultBfs[i] = bfs(N);
        resultDfs[i] = dfs(N);

        cout << "| " << setw(4) << N << "x" << left << setw(2) << N << " |";
        cout << " " << right << setw(10) << fixed << setprecision(2) << resultBfs[i].tempoMs << " ms |";
        cout << " " << right << setw(14) << resultBfs[i].estadosExplorados << " |";
        cout << " " << right << setw(10) << fixed << setprecision(2) << resultDfs[i].tempoMs << " ms |";
        cout << " " << right << setw(14) << resultDfs[i].estadosExplorados << " |";
        cout << "\n";
    }

    cout << "+---------+----------------+----------------+----------------+----------------+\n\n";

    // Tabela de consumo de memoria
    cout << "+---------+---------------------+---------------------+\n";
    cout << "|    N    |    BFS Memoria      |    DFS Memoria      |\n";
    cout << "+---------+---------------------+---------------------+\n";

    for (int i = 0; i < 3; i++) {
        int N = tamanhos[i];
        double memBfs = estimarMemoriaKB(resultBfs[i].picoMemoria, N);
        double memDfs = estimarMemoriaKB(resultDfs[i].picoMemoria, N);

        cout << "| " << setw(4) << N << "x" << left << setw(2) << N << " |";

        // BFS
        cout << right << setw(8) << resultBfs[i].picoMemoria << " estados salvos (";
        if (memBfs >= 1024)
            cout << fixed << setprecision(1) << memBfs / 1024.0 << " MB) |";
        else
            cout << fixed << setprecision(1) << memBfs << " KB) |";

        // DFS
        cout << setw(8) << resultDfs[i].picoMemoria << " estados salvos (";
        if (memDfs >= 1024)
            cout << fixed << setprecision(1) << memDfs / 1024.0 << " MB) |";
        else
            cout << fixed << setprecision(1) << memDfs << " KB) |";

        cout << "\n";
    }

    cout << "+---------+---------------------+---------------------+\n\n";

    // Mostra tabuleiro 8x8
    cout << "============================================================\n";
    cout << "   EXEMPLO DE SOLUCAO 8x8\n";
    cout << "============================================================\n";

    cout << "\n  BFS - Estados: " << resultBfs[0].estadosExplorados
        << " | Tempo: " << fixed << setprecision(2) << resultBfs[0].tempoMs << " ms"
        << " | Pico memoria: " << resultBfs[0].picoMemoria << " estados";
    imprimirTabuleiro(resultBfs[0].solucao, 8);

    cout << "  DFS - Estados: " << resultDfs[0].estadosExplorados
        << " | Tempo: " << fixed << setprecision(2) << resultDfs[0].tempoMs << " ms"
        << " | Pico memoria: " << resultDfs[0].picoMemoria << " estados";
    imprimirTabuleiro(resultDfs[0].solucao, 8);

    // Analise
    cout << "============================================================\n";
    cout << "   ANALISE DOS RESULTADOS\n";
    cout << "============================================================\n\n";

    cout << "QUAL ALGORITMO APRESENTOU MELHOR DESEMPENHO?\n\n";
    cout << "   A DFS apresenta desempenho muito superior em todos\n";
    cout << "   os criterios: tempo, estados explorados e memoria.\n\n";
    cout << "   - TEMPO: A DFS encontra a solucao ordens de grandeza\n";
    cout << "     mais rapido, pois vai direto a profundidade maxima.\n\n";
    cout << "   - ESTADOS: A DFS explora muito menos estados porque\n";
    cout << "     nao precisa visitar todos os nos de cada nivel.\n\n";
    cout << "   - MEMORIA: A BFS armazena todos os estados do nivel\n";
    cout << "     atual na fila, gerando um consumo de memoria que\n";
    cout << "     cresce exponencialmente. A DFS mantem apenas os\n";
    cout << "     estados do caminho atual na pilha, consumindo\n";
    cout << "     memoria proporcional a profundidade (N).\n\n";

    return 0;
}