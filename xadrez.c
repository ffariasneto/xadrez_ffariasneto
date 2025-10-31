#include <stdio.h>

/*
========================================================
 DESAFIO XADREZ – NÍVEL MESTRE
 Peças e técnicas:
  - Torre (recursão)
  - Bispo (recursão + loops aninhados: externo = vertical, interno = horizontal)
  - Rainha (recursão)
  - Cavalo (loops aninhados com múltiplas variáveis/condições, continue/break)
 
 Observações:
  - Saída em linhas por casa percorrida.
  - Variáveis inteiras e strings (const char*).
  - Sem entradas do usuário: valores definidos em constantes/variáveis.
========================================================
*/

// -----------------------------------------------------
// Funções auxiliares de impressão (mantém padronização)
// -----------------------------------------------------
void imprimeDireita(int passo)  { printf("Casa %d: Direita\n",  passo); }
void imprimeEsquerda(int passo) { printf("Casa %d: Esquerda\n", passo); }
void imprimeCima(int passo)     { printf("Casa %d: Cima\n",     passo); }
void imprimeBaixo(int passo)    { printf("Casa %d: Baixo\n",    passo); }

// -----------------------------------------------------
// TORRE (Recursividade) – mover N casas para a Direita
// -----------------------------------------------------
// moverTorreDireitaRec(casas, passoAtual)
// Base: casas == 0 → fim.
// Passo recursivo: imprime Direita e chama com (casas-1, passo+1).
void moverTorreDireitaRec(int casas, int passo) {
    if (casas <= 0) return;               // Condição de parada (evita estouro de pilha)
    imprimeDireita(passo);
    moverTorreDireitaRec(casas - 1, passo + 1);
}

// -----------------------------------------------------
// RAINHA (Recursividade) – mover N casas para a Esquerda
// -----------------------------------------------------
void moverRainhaEsquerdaRec(int casas, int passo) {
    if (casas <= 0) return;
    imprimeEsquerda(passo);
    moverRainhaEsquerdaRec(casas - 1, passo + 1);
}

// -----------------------------------------------------
// BISPO (Recursividade + Loops aninhados)
// Movimento diagonal: "Cima" e "Direita" a cada casa.
//
// Requisito do nível mestre: usar recursividade e,
// adicionalmente, loops aninhados onde o laço MAIS EXTERNO
// representa o movimento vertical e o MAIS INTERNO o horizontal.
//
// Estratégia: a cada passo recursivo, simulamos UMA diagonal
// com dois laços aninhados: externo (vertical) e interno (horizontal).
// -----------------------------------------------------
void moverBispoCimaDireitaRec(int casas, int passo) {
    if (casas <= 0) return;

    // Loops aninhados: externo = vertical, interno = horizontal
    // Aqui ambos iteram 1 vez para representar uma única casa diagonal.
    for (int v = 0; v < 1; v++) {        // vertical (Cima)
        imprimeCima(passo);
        for (int h = 0; h < 1; h++) {    // horizontal (Direita)
            // Para manter a contagem de "Casa" sequencial por peça,
            // a segunda direção do mesmo movimento usa o mesmo "passo".
            // A especificação do básico imprimia "Cima, Direita" na mesma casa;
            // no nível mestre pedimos saídas linha a linha, então dividimos em duas linhas.
            // Caso prefira em uma única linha, poderíamos usar: printf("Casa %d: Cima, Direita\n", passo);
            printf("Casa %d: Direita\n", passo);
        }
    }

    moverBispoCimaDireitaRec(casas - 1, passo + 1);
}

// -----------------------------------------------------
// CAVALO (Loops aninhados mais complexos)
// Movimento em "L": 2 para CIMA e 1 para a DIREITA.
// Requisitos: loops aninhados com múltiplas variáveis/condições
// e uso de continue/break para controle de fluxo.
// -----------------------------------------------------
void moverCavaloCimaDireita() {
    // Pretendemos produzir exatamente 3 emissões:
    // "Cima", "Cima", "Direita" — uma por casa.
    const int alvoCima = 2;
    const int alvoDireita = 1;

    int contagemPassos = 0;   // número sequencial de "Casa" desta peça
    int subidas = 0;          // casas já movidas para cima
    int idasDireita = 0;      // casas já movidas para a direita

    printf("\n=== Movimento do Cavalo ===\n");

    // Laço externo: controla até completar 3 movimentos válidos
    for (int ciclo = 0; ciclo < 10; ciclo++) { // 10 é um teto de segurança
        // Condição de término: quando já fizemos as 3 saídas
        if ((subidas + idasDireita) >= (alvoCima + alvoDireita)) {
            break; // já concluímos 2 "Cima" e 1 "Direita"
        }

        // Laço interno: decide qual direção executar neste ciclo,
        // usando múltiplas variáveis e condições, e ilustra continue/break.
        for (int decide = 0; decide < 2; decide++) {
            // Se ainda há "Cima" a fazer, prioriza "Cima"
            if (subidas < alvoCima) {
                contagemPassos++;
                imprimeCima(contagemPassos);
                subidas++;
                // Já executamos algo válido neste ciclo → sair do interno
                break;
            }

            // Se "Cima" já concluiu, então partimos para "Direita"
            if (idasDireita < alvoDireita) {
                // Exemplo de uso de continue:
                // Se o contador interno for 0, pulamos para a próxima
                // iteração apenas para ilustrar o controle de fluxo.
                if (decide == 0) {
                    continue; // pula para decide == 1 antes de executar
                }
                contagemPassos++;
                imprimeDireita(contagemPassos);
                idasDireita++;
                break;
            }

            // Caso chegue aqui, nada a fazer neste ciclo interno.
        }
        // Próxima iteração do laço externo até completarmos as 3 saídas.
    }
}

// -----------------------------------------------------
// Função principal
// -----------------------------------------------------
int main() {
    // Valores definidos no código (sem entrada do usuário)
    const int casasTorre  = 5;  // Direita
    const int casasBispo  = 5;  // Diagonal (Cima + Direita)
    const int casasRainha = 8;  // Esquerda

    // ============================================
    // TORRE (recursiva)
    // ============================================
    printf("=== Movimento da Torre ===\n");
    moverTorreDireitaRec(casasTorre, 1);

    // Linha em branco separadora
    printf("\n");

    // ============================================
    // BISPO (recursiva + loops aninhados V/H)
    // ============================================
    printf("=== Movimento do Bispo ===\n");
    moverBispoCimaDireitaRec(casasBispo, 1);

    // Linha em branco separadora
    printf("\n");

    // ============================================
    // RAINHA (recursiva)
    // ============================================
    printf("=== Movimento da Rainha ===\n");
    moverRainhaEsquerdaRec(casasRainha, 1);

    // CAVAlo com loops complexos
    moverCavaloCimaDireita();

    // Finalização
    printf("\nSimulacao concluida com sucesso!\n");
    return 0;
}