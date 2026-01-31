#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define TAMANHO_LINHA 10000

long long comparacoes_carga = 0;
long long comparacoes_busca = 0;
int modo_contagem = 0;

// Nó para armazenar os números das linhas (Lista ligada simples)
typedef struct NoLinha {
    int numero;
    struct NoLinha *prox;
} NoLinha;

// Nó principal - arvore e listaa
typedef struct No {
    char *palavra;          
    int ocorrencias;         
    
    //linhas em que a palavra aparece
    NoLinha *linhas_head;    
    NoLinha *linhas_tail;   

    // Ponteiros para arvore
    struct No *esq;
    struct No *dir;

    // Ponteiro para Lista ligada
    struct No *proximo; 
} No;

typedef struct {
    char **linhas;
    int qtd_linhas;
    int capacidade;
} TextoMemoria;

char* normalizar_palavra(char *token) {
    if (!token) return NULL;
    int len = strlen(token);
    char *nova = (char*) malloc(len + 1);
    int j = 0;
    for (int i = 0; i < len; i++) {
        if (isalnum(token[i])) {
            nova[j++] = tolower(token[i]);
        }
    }
    nova[j] = '\0';
    if (j == 0) { free(nova); return NULL; }
    return nova;
}

void adicionar_linha(No *no, int linha) {
    no->ocorrencias++;
    if (no->linhas_tail && no->linhas_tail->numero == linha) return;

    NoLinha *nl = (NoLinha*) malloc(sizeof(NoLinha));
    nl->numero = linha;
    nl->prox = NULL;

    if (no->linhas_head == NULL) {
        no->linhas_head = nl;
        no->linhas_tail = nl;
    } else {
        no->linhas_tail->prox = nl;
        no->linhas_tail = nl;
    }
}

No* criar_no(char *palavra, int linha) {
    No *novo = (No*) malloc(sizeof(No));
    novo->palavra = palavra;
    novo->ocorrencias = 0;
    novo->linhas_head = NULL;
    novo->linhas_tail = NULL;
    novo->esq = NULL;
    novo->dir = NULL;
    novo->proximo = NULL;
    adicionar_linha(novo, linha);
    return novo;
}


// ===========================
// LIBERAR MEMORIA
// ===========================

void liberar_nos_linhas(NoLinha *head) {
    NoLinha *atual = head;
    while (atual) {
        NoLinha *prox = atual->prox;
        free(atual);
        atual = prox;
    }
}

void liberar_arvore(No *raiz) {
    if (!raiz) return;

    liberar_arvore(raiz->esq);
    liberar_arvore(raiz->dir);

    if (raiz->palavra) free(raiz->palavra);
    liberar_nos_linhas(raiz->linhas_head);
    free(raiz);
}

void liberar_lista_encadeada(No *head) {
    No *atual = head;
    while (atual) {
        No *prox = atual->proximo;
        if (atual->palavra) free(atual->palavra);
        liberar_nos_linhas(atual->linhas_head);
        free(atual);
        atual = prox;
    }
}

void liberar_texto_memoria(TextoMemoria *t) {
    for (int i = 0; i < t->qtd_linhas; i++) {
        if (t->linhas[i]) free(t->linhas[i]);
    }
    if (t->linhas) free(t->linhas);
}

// ============================================================================
// IMPLEMENTAÇÃO: ÁRVORE BINÁRIA
// ============================================================================

int altura_arvore(No *raiz) {
    if (!raiz) return -1; // altura da arvore -1 se ela for vazia. Poderia ser 0 tamb'em
    int h_esq = altura_arvore(raiz->esq);
    int h_dir = altura_arvore(raiz->dir);
    return (h_esq > h_dir ? h_esq : h_dir) + 1;
}

int contar_nos_arvore(No *raiz) {
    if (!raiz) return 0;
    return 1 + contar_nos_arvore(raiz->esq) + contar_nos_arvore(raiz->dir);
}

No* busca_arvore_rec(No *no, char *p){
    if(no){
        if (modo_contagem == 1) comparacoes_busca++;
        else comparacoes_carga++;

        int cmp = strcmp(p, no->palavra);

        if(cmp == 0) return no;
        if(cmp < 0) return busca_arvore_rec(no->esq, p);
        return busca_arvore_rec(no->dir, p);
    }
    return NULL;
}

No* busca_arvore(No *raiz, char *p){
    return busca_arvore_rec(raiz, p);  
}

No* insere_arvore_rec(No *raiz, char *p, int linha){
    if(raiz){
        comparacoes_carga++; 
        int cmp = strcmp(p, raiz->palavra);

        if (cmp == 0) {
            adicionar_linha(raiz, linha);
            free(p); 
        }
        else if(cmp < 0) {
            raiz->esq = insere_arvore_rec(raiz->esq, p, linha);
        }
        else {
            raiz->dir = insere_arvore_rec(raiz->dir, p, linha);
        }
        return raiz;
    }
    return criar_no(p, linha);
}

// ======================================================
// IMPLEMENTAÇÃO: LISTA LIGADA
// ======================================================

int contar_nos_lista(No *head) {
    int c = 0;
    while(head) {
        c++;
        head = head->proximo;
    }
    return c;
}

No* busca_lista(No *head, char *p){
    No *ptr = head;
    while(ptr){
        if (modo_contagem == 1) comparacoes_busca++;
        else comparacoes_carga++;

        if (strcmp(ptr->palavra, p) == 0) return ptr;
        ptr = ptr->proximo;
    }
    return NULL;
}

No* insere_lista(No *head, char *p, int linha){
    // Verificar se já existe na lista
    No *existente = busca_lista(head, p);
    
    if (existente) {
        adicionar_linha(existente, linha);
        free(p); 
        return head;
    }

    No *novo = criar_no(p, linha);
    novo->proximo = head;
    return novo;
}

// ============================================================================
// MAIN
// ============================================================================

int main(int argc, char **argv) {
    if (argc != 3) {
        printf("Uso: %s <arquivo> <tipo_indice: lista|arvore>\n", argv[0]);
        return 1;
    }

    char *nome_arquivo = argv[1];
    char *tipo_indice = argv[2];
    int usar_arvore = 0;

    if (strcmp(tipo_indice, "arvore") == 0) usar_arvore = 1;
    else if (strcmp(tipo_indice, "lista") == 0) usar_arvore = 0;
    else {
        printf("Tipo de indice invalido! Use 'lista' ou 'arvore'.\n");
        return 1;
    }

    FILE *in = fopen(nome_arquivo, "r");
    if (!in) {
        printf("Erro ao abrir arquivo %s\n", nome_arquivo);
        return 1;
    }

    TextoMemoria texto;
    texto.capacidade = 100;
    texto.qtd_linhas = 0;
    texto.linhas = (char**) malloc(texto.capacidade * sizeof(char*));
    
    No *indice = NULL;
    char buffer[TAMANHO_LINHA];

    modo_contagem = 0;
    comparacoes_carga = 0;

    // Leitura do Arquivo e Construção do Índice
    while (fgets(buffer, TAMANHO_LINHA, in)) {
        size_t len = strlen(buffer);
        if (len > 0 && buffer[len-1] == '\n') buffer[len-1] = '\0';

        if (texto.qtd_linhas == texto.capacidade) {
            texto.capacidade *= 2;
            texto.linhas = (char**) realloc(texto.linhas, texto.capacidade * sizeof(char*));
        }

        texto.linhas[texto.qtd_linhas] = strdup(buffer);

        char *linha_trab = strdup(buffer);
        
        for(int i=0; linha_trab[i]; i++) {
            if (!isalnum(linha_trab[i])) {
                linha_trab[i] = ' '; 
            }
        }

        char *token = strtok(linha_trab, " ");
        while (token != NULL) {
            char *palavra_norm = normalizar_palavra(token);
            if (palavra_norm) {
                if (usar_arvore) {
                    indice = insere_arvore_rec(indice, palavra_norm, texto.qtd_linhas + 1); 
                } else {
                    indice = insere_lista(indice, palavra_norm, texto.qtd_linhas + 1);
                }
            }
            token = strtok(NULL, " ");
        }
        
        free(linha_trab);
        texto.qtd_linhas++;
    }
    fclose(in);

    int total_palavras = usar_arvore ? contar_nos_arvore(indice) : contar_nos_lista(indice);
    int altura = usar_arvore ? altura_arvore(indice) : 0;

    printf("Arquivo: '%s'\n", nome_arquivo);
    printf("Tipo de indice: '%s'\n", tipo_indice);
    printf("Numero de linhas no arquivo: %d\n", texto.qtd_linhas);
    printf("Total de palavras unicas indexadas: %d\n", total_palavras);
    if (usar_arvore) {
        printf("Altura da arvore: %d\n", altura);
    }
    printf("Numero de comparacoes realizadas para a construcao do indice: %lld\n", comparacoes_carga);

    char comando[50];
    char termo[100];
    
    while (1) {
        printf("> ");
        if (scanf("%s", comando) == EOF) break;

        if (strcmp(comando, "fim") == 0) {
            // Limpeza de memória antes de sair
            if (usar_arvore) liberar_arvore(indice);
            else liberar_lista_encadeada(indice);
            
            liberar_texto_memoria(&texto);
            break;
            
        } else if (strcmp(comando, "busca") == 0) {
            scanf("%s", termo);
            
            char *termo_norm = normalizar_palavra(termo);
            if (!termo_norm) {
                printf("Palavra '%s' nao encontrada.\n", termo);
                printf("Numero de comparacoes: 0\n");
                continue;
            }

            modo_contagem = 1; // Ativa contagem de comparacoes para busca
            comparacoes_busca = 0;
            No *resultado = NULL;

            if (usar_arvore) {
                resultado = busca_arvore(indice, termo_norm);
            } else {
                resultado = busca_lista(indice, termo_norm);
            }

            if (resultado) {
                printf("Existem %d ocorrencias da palavra '%s' na(s) seguinte(s) linha(s):\n", 
                       resultado->ocorrencias, termo_norm);
                
                NoLinha *l = resultado->linhas_head;
                while (l) {
                    printf("%05d: %s\n", l->numero, texto.linhas[l->numero - 1]);
                    l = l->prox;
                }
            } else {
                printf("Palavra '%s' nao encontrada.\n", termo_norm);
            }
            printf("Numero de comparacoes: %lld\n", comparacoes_busca);
            free(termo_norm);

        } else {
            printf("Opcao invalida!\n");
            int c; while ((c = getchar()) != '\n' && c != EOF);
        }
    }
    return 0;
}