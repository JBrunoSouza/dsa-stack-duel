#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <windows.h> // Necessário para limpar a tela e dar pausas (Sleep)

#define MAX 8

typedef struct {
    char tipo[15]; 
    int valor;     
    int disponivel; 
} Carta;

typedef struct {
    Carta array[MAX]; 
    int topo1;        
    int topo2;        
} PilhaMultipla;

void criar_pilha(PilhaMultipla *pm) {
    pm->topo1 = -1;  
    pm->topo2 = MAX; 
}

int esta_cheia(PilhaMultipla *pm) { return (pm->topo1 + 1 == pm->topo2); }
int pilha1_vazia(PilhaMultipla *pm) { return (pm->topo1 == -1); }
int pilha2_vazia(PilhaMultipla *pm) { return (pm->topo2 == MAX); }

void push1(PilhaMultipla *pm, Carta x) {
    pm->topo1++;                  
    pm->array[pm->topo1] = x;     
}

void push2(PilhaMultipla *pm, Carta x) {
    pm->topo2--;                  
    pm->array[pm->topo2] = x;     
}

Carta pop1(PilhaMultipla *pm) {
    Carta x = pm->array[pm->topo1]; 
    pm->topo1--;                    
    return x;
}

Carta pop2(PilhaMultipla *pm) {
    Carta x = pm->array[pm->topo2]; 
    pm->topo2++;                    
    return x;
}

void inicializar_mesa(Carta mesa[10]) {
    strcpy(mesa[0].tipo, "ATAQUE -> 15"); mesa[0].valor = 15; mesa[0].disponivel = 1;
    strcpy(mesa[1].tipo, "ATAQUE -> 30");  mesa[1].valor = 30; mesa[1].disponivel = 1;
    strcpy(mesa[2].tipo, "ATAQUE -> 20"); mesa[2].valor = 20; mesa[2].disponivel = 1;
    strcpy(mesa[3].tipo, "ESCUDO -> 10");   mesa[3].valor = 10; mesa[3].disponivel = 1;
    strcpy(mesa[4].tipo, "ESCUDO -> 25");  mesa[4].valor = 25; mesa[4].disponivel = 1;
    strcpy(mesa[5].tipo, "ESCUDO -> 15");  mesa[5].valor = 15; mesa[5].disponivel = 1;
    strcpy(mesa[6].tipo, "CURA -> 12 ");  mesa[6].valor = 12; mesa[6].disponivel = 1;
    strcpy(mesa[7].tipo, "CURA -> 25");   mesa[7].valor = 25; mesa[7].disponivel = 1;
    strcpy(mesa[8].tipo, "CURA -> 18");  mesa[8].valor = 18; mesa[8].disponivel = 1;
    strcpy(mesa[9].tipo, "ATAQUE ->35");   mesa[9].valor = 35; mesa[9].disponivel = 1;
}

// ====== NOVA FUNÇÃO DE DESENHO EM ASCII ======
void desenhar_tela(PilhaMultipla *pm, Carta mesa[10], int hp_j, int hp_m, const char *mensagem) {
    system("cls"); // Efeito de frame: apaga tudo antes de desenhar
    
    printf("=================================================================\n");
    printf("||                    RPG DE ESTRUTURAS                        ||\n");
    printf("=================================================================\n\n");

    // Desenhando HP
    printf(" JOGADOR HP: %3d [", hp_j);
    for(int i = 0; i < 20; i++) { if(i < hp_j/5) printf("#"); else printf("-"); }
    printf("]\n");

    printf(" MONSTRO HP: %3d [", hp_m);
    for(int i = 0; i < 20; i++) { if(i < hp_m/5) printf("#"); else printf("-"); }
    printf("]\n\n");

    // Desenhando o Vetor Compartilhado
    printf("                   [ VETOR COMPARTILHADO ]\n");
    printf("     0      1      2      3      4      5      6      7\n");
    printf("  ---------------------------------------------------------\n  |");
    for(int k = 0; k < MAX; k++) {
        if (k <= pm->topo1) {
            printf(" [J]  |"); // Preenchido pelo Jogador
        } else if (k >= pm->topo2) {
            printf(" [M]  |"); // Preenchido pelo Monstro
        } else {
            printf("      |"); // Espaço Vazio
        }
    }
    printf("\n  ---------------------------------------------------------\n");
    printf("    Topo 1: %d                                     Topo 2: %d\n\n", pm->topo1, pm->topo2);

    // Desenhando a Mesa
    printf("----------------- CARTAS DISPONIVEIS NA MESA --------------------\n");
    // Vamos imprimir 5 linhas, e em cada linha imprimimos duas colunas
    for (int linha = 0; linha < 5; linha++) {
        // Coluna da esquerda: linha 0, 1, 2, 3, 4
        int k1 = linha;
        // Coluna da direita: linha 5, 6, 7, 8, 9
        int k2 = linha + 5;

        // Imprime a carta da esquerda
        if (mesa[k1].disponivel)
            printf(" [%02d] %-12s ", k1, mesa[k1].tipo);
        else
            printf(" [%02d] -ESCOLHIDA- ", k1);

        // Imprime a carta da direita
        if (mesa[k2].disponivel)
            printf(" [%02d] %-12s ", k2, mesa[k2].tipo);
        else
            printf(" [%02d] -ESCOLHIDA- ", k2);

        printf("\n"); // Pula para a próxima linha
    }
    printf("-----------------------------------------------------------------\n");
    
    // Mostrando os avisos
    printf("\n>> %s\n", mensagem);
    printf("=================================================================\n");
}

void escolha_do_monstro(Carta mesa[10], PilhaMultipla *pm, int hp_j, int hp_m) {
    if (esta_cheia(pm)) return; 

    int indice_aleatorio;
    char aviso[100];
    
    while(1) {
        indice_aleatorio = rand() % 10; 
        if (mesa[indice_aleatorio].disponivel == 1) {
            mesa[indice_aleatorio].disponivel = 0; 
            push2(pm, mesa[indice_aleatorio]); 
            
            // Cria a frase e desenha a tela
            sprintf(aviso, "O MONSTRO analisou as opcoes e pegou a carta [%d]!", indice_aleatorio);
            desenhar_tela(pm, mesa, hp_j, hp_m, aviso);
            Sleep(1500); // Pausa de 1.5s para você conseguir ler
            break; 
        }
    }
}

void escolha_do_jogador(Carta mesa[10], PilhaMultipla *pm, int hp_j, int hp_m) {
    int escolha_j = -1;
    if (esta_cheia(pm)) {
        desenhar_tela(pm, mesa, hp_j, hp_m, "Nao e possivel escolher, a memoria esta cheia!");
        Sleep(1500);
        return;
    }
    while(1) {
        desenhar_tela(pm, mesa, hp_j, hp_m, "SUA VEZ! Digite o indice da carta que quer comprar:");
        printf("Opcao: ");
        scanf("%d", &escolha_j);
        
        if(escolha_j >= 0 && escolha_j < 10 && mesa[escolha_j].disponivel) {
            mesa[escolha_j].disponivel = 0; 
            push1(pm, mesa[escolha_j]);
            break;
        }
        desenhar_tela(pm, mesa, hp_j, hp_m, "Escolha invalida ou carta ja levada! Tente novamente.");
        Sleep(1000);
    }
}

void realizar_combate(void) {
    PilhaMultipla combate;
    criar_pilha(&combate);
    
    Carta mesa[10];
    inicializar_mesa(mesa);
    
    int hp_jogador = 100;
    int hp_monstro = 100;
    char aviso[100];
    
    desenhar_tela(&combate, mesa, hp_jogador, hp_monstro, "FASE DE SELECAO DE DECK (SNAKE DRAFT)");
    Sleep(2000);
    
    // FASE DE DRAFT
    escolha_do_monstro(mesa, &combate, hp_jogador, hp_monstro);
    
    escolha_do_jogador(mesa, &combate, hp_jogador, hp_monstro);
    escolha_do_jogador(mesa, &combate, hp_jogador, hp_monstro);
    
    escolha_do_monstro(mesa, &combate, hp_jogador, hp_monstro);
    escolha_do_monstro(mesa, &combate, hp_jogador, hp_monstro);
    
    escolha_do_jogador(mesa, &combate, hp_jogador, hp_monstro);
    escolha_do_jogador(mesa, &combate, hp_jogador, hp_monstro);
    
    escolha_do_monstro(mesa, &combate, hp_jogador, hp_monstro);

    // BATALHA AUTOMÁTICA
    int rodada = 1;
    
    while(!pilha1_vazia(&combate) && !pilha2_vazia(&combate)) {
        sprintf(aviso, "Iniciando resolucao da RODADA %d...", rodada);
        desenhar_tela(&combate, mesa, hp_jogador, hp_monstro, aviso);
        Sleep(1500);
        
        Carta acao_j = pop1(&combate);
        Carta acao_m = pop2(&combate);
        
        int dano_m = 0, dano_j = 0;
        
        // Logica de Dano
        if(strstr(acao_j.tipo, "ATAQUE") || strstr(acao_j.tipo, "GOLGE") || strstr(acao_j.tipo, "GOLPE")) {
            if(strstr(acao_m.tipo, "ESCUDO") || strstr(acao_m.tipo, "BARREIRA")) {
                dano_m = acao_j.valor - acao_m.valor;
                if(dano_m < 0) dano_m = 0;
            } else {
                dano_m = acao_j.valor;
            }
        }
        
        if(strstr(acao_m.tipo, "ATAQUE") || strstr(acao_m.tipo, "GOLGE") || strstr(acao_m.tipo, "GOLPE")) {
            if(strstr(acao_j.tipo, "ESCUDO") || strstr(acao_j.tipo, "BARREIRA")) {
                dano_j = acao_m.valor - acao_j.valor;
                if(dano_j < 0) dano_j = 0;
            } else {
                dano_j = acao_m.valor;
            }
        }
        
        // Logica de Cura
        if(strstr(acao_j.tipo, "CURA") || strstr(acao_j.tipo, "POÇÃO")) hp_jogador += acao_j.valor;
        if(strstr(acao_m.tipo, "CURA") || strstr(acao_m.tipo, "POÇÃO")) hp_monstro += acao_m.valor;
        
        hp_jogador -= dano_j;
        hp_monstro -= dano_m;
        
        if(hp_jogador > 100) hp_jogador = 100;
        if(hp_monstro > 100) hp_monstro = 100;
        
        sprintf(aviso, "J: %s vs M: %s | Dano: J(-%d) M(-%d)", acao_j.tipo, acao_m.tipo, dano_j, dano_m);
        desenhar_tela(&combate, mesa, hp_jogador, hp_monstro, aviso);
        rodada++;
        
        printf("\nPressione ENTER para a proxima rodada...");
        fflush(stdin); 
        getchar();     // Segura a tela até você apertar Enter
    }
    
    // Resultado Final
    if(hp_jogador > hp_monstro) desenhar_tela(&combate, mesa, hp_jogador, hp_monstro, "VITORIA! Voce derrotou o Monstro!");
    else if(hp_monstro > hp_jogador) desenhar_tela(&combate, mesa, hp_jogador, hp_monstro, "GAME OVER... O Monstro te destruiu.");
    else desenhar_tela(&combate, mesa, hp_jogador, hp_monstro, "EMPATE! Uma batalha digna.");
}

int main(void) {
    srand(time(NULL)); 
    realizar_combate(); 
    return 0;
}