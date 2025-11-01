#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_SUSPEITOS 100
#define MAX_EVIDENCIAS 50
#define MAX_NOME 100
#define MAX_DESCRICAO 200

typedef struct {
    int id;
    char nome[MAX_NOME];
    char descricao[MAX_DESCRICAO];
    char local[MAX_NOME];
    int relevancia;
} Evidencia;

typedef struct NoEvidencia {
    Evidencia evidencia;
    struct NoEvidencia* proximo;
} NoEvidencia;

typedef struct {
    int id;
    char nome[MAX_NOME];
    char telefone[20];
    char endereco[MAX_NOME];
    int idade;
    char historico[MAX_DESCRICAO];
    int suspeita;
} Suspeito;

typedef struct {
    Suspeito suspeitos[MAX_SUSPEITOS];
    int total_suspeitos;
    NoEvidencia* lista_evidencias;
    int total_evidencias;
} SistemaInvestigacao;


void inicializarSistema(SistemaInvestigacao* sistema);
void menuPrincipal(SistemaInvestigacao* sistema);
void cadastrarSuspeito(SistemaInvestigacao* sistema);
void listarSuspeitos(SistemaInvestigacao* sistema);
void buscarSuspeito(SistemaInvestigacao* sistema);
void cadastrarEvidencia(SistemaInvestigacao* sistema);
void listarEvidencias(SistemaInvestigacao* sistema);
void associarEvidenciaSuspeito(SistemaInvestigacao* sistema);
void analisarCaso(SistemaInvestigacao* sistema);
void liberarMemoria(SistemaInvestigacao* sistema);

int main() {
    SistemaInvestigacao sistema;
    inicializarSistema(&sistema);
    menuPrincipal(&sistema);
    liberarMemoria(&sistema);
    return 0;
}

void inicializarSistema(SistemaInvestigacao* sistema) {
    sistema->total_suspeitos = 0;
    sistema->lista_evidencias = NULL;
    sistema->total_evidencias = 0;
    printf("Sistema de Investigacao Criminal Inicializado!\n");
}

void menuPrincipal(SistemaInvestigacao* sistema) {
    int opcao;
    
    do {
        printf("\n=== DETECTIVE QUEST - SISTEMA DE INVESTIGACAO ===\n");
        printf("1. Cadastrar Suspeito\n");
        printf("2. Listar Suspeitos\n");
        printf("3. Buscar Suspeito\n");
        printf("4. Cadastrar Evidencia\n");
        printf("5. Listar Evidencias\n");
        printf("6. Associar Evidencia a Suspeito\n");
        printf("7. Analisar Caso\n");
        printf("8. Sair\n");
        printf("Escolha uma opcao: ");
        scanf("%d", &opcao);
        getchar();
        
        switch(opcao) {
            case 1: cadastrarSuspeito(sistema); break;
            case 2: listarSuspeitos(sistema); break;
            case 3: buscarSuspeito(sistema); break;
            case 4: cadastrarEvidencia(sistema); break;
            case 5: listarEvidencias(sistema); break;
            case 6: associarEvidenciaSuspeito(sistema); break;
            case 7: analisarCaso(sistema); break;
            case 8: printf("Saindo do sistema...\n"); break;
            default: printf("Opcao invalida!\n");
        }
    } while(opcao != 8);
}

void cadastrarSuspeito(SistemaInvestigacao* sistema) {
    if(sistema->total_suspeitos >= MAX_SUSPEITOS) {
        printf("Limite de suspeitos atingido!\n");
        return;
    }
    
    Suspeito* novo = &sistema->suspeitos[sistema->total_suspeitos];
    novo->id = sistema->total_suspeitos + 1;
    
    printf("\n--- CADASTRO DE SUSPEITO ---\n");
    printf("Nome: ");
    fgets(novo->nome, MAX_NOME, stdin);
    novo->nome[strcspn(novo->nome, "\n")] = 0;
    
    printf("Telefone: ");
    fgets(novo->telefone, 20, stdin);
    novo->telefone[strcspn(novo->telefone, "\n")] = 0;
    
    printf("Endereco: ");
    fgets(novo->endereco, MAX_NOME, stdin);
    novo->endereco[strcspn(novo->endereco, "\n")] = 0;
    
    printf("Idade: ");
    scanf("%d", &novo->idade);
    getchar();
    
    printf("Historico: ");
    fgets(novo->historico, MAX_DESCRICAO, stdin);
    novo->historico[strcspn(novo->historico, "\n")] = 0;
    
    printf("Nivel de suspeita (0-100): ");
    scanf("%d", &novo->suspeita);
    getchar();
    
    sistema->total_suspeitos++;
    printf("Suspeito cadastrado com sucesso! ID: %d\n", novo->id);
}

void listarSuspeitos(SistemaInvestigacao* sistema) {
    printf("\n--- LISTA DE SUSPEITOS ---\n");
    
    if(sistema->total_suspeitos == 0) {
        printf("Nenhum suspeito cadastrado.\n");
        return;
    }
    
    for(int i = 0; i < sistema->total_suspeitos; i++) {
        Suspeito* s = &sistema->suspeitos[i];
        printf("\nID: %d\n", s->id);
        printf("Nome: %s\n", s->nome);
        printf("Idade: %d\n", s->idade);
        printf("Telefone: %s\n", s->telefone);
        printf("Endereco: %s\n", s->endereco);
        printf("Historico: %s\n", s->historico);
        printf("Nivel de Suspeita: %d/100\n", s->suspeita);
        printf("------------------------\n");
    }
}

void buscarSuspeito(SistemaInvestigacao* sistema) {
    char nomeBusca[MAX_NOME];
    int encontrados = 0;
    
    printf("\n--- BUSCAR SUSPEITO ---\n");
    printf("Digite o nome (ou parte dele): ");
    fgets(nomeBusca, MAX_NOME, stdin);
    nomeBusca[strcspn(nomeBusca, "\n")] = 0;
    

    for(int i = 0; nomeBusca[i]; i++) {
        nomeBusca[i] = tolower(nomeBusca[i]);
    }
    
    for(int i = 0; i < sistema->total_suspeitos; i++) {
        Suspeito* s = &sistema->suspeitos[i];
        char nomeTemp[MAX_NOME];
        strcpy(nomeTemp, s->nome);

        for(int j = 0; nomeTemp[j]; j++) {
            nomeTemp[j] = tolower(nomeTemp[j]);
        }
        
        if(strstr(nomeTemp, nomeBusca) != NULL) {
            printf("\n>>> SUSPEITO ENCONTRADO <<<\n");
            printf("ID: %d\n", s->id);
            printf("Nome: %s\n", s->nome);
            printf("Idade: %d\n", s->idade);
            printf("Telefone: %s\n", s->telefone);
            printf("Nivel de Suspeita: %d/100\n", s->suspeita);
            encontrados++;
        }
    }
    
    if(encontrados == 0) {
        printf("Nenhum suspeito encontrado com esse nome.\n");
    }
}

void cadastrarEvidencia(SistemaInvestigacao* sistema) {
    NoEvidencia* novo = (NoEvidencia*)malloc(sizeof(NoEvidencia));
    
    if(novo == NULL) {
        printf("Erro de alocacao de memoria!\n");
        return;
    }
    
    novo->evidencia.id = sistema->total_evidencias + 1;
    
    printf("\n--- CADASTRO DE EVIDENCIA ---\n");
    printf("Descricao: ");
    fgets(novo->evidencia.descricao, MAX_DESCRICAO, stdin);
    novo->evidencia.descricao[strcspn(novo->evidencia.descricao, "\n")] = 0;
    
    printf("Local do achado: ");
    fgets(novo->evidencia.local, MAX_NOME, stdin);
    novo->evidencia.local[strcspn(novo->evidencia.local, "\n")] = 0;
    
    printf("Relevancia (1-5): ");
    scanf("%d", &novo->evidencia.relevancia);
    getchar();

    novo->proximo = sistema->lista_evidencias;
    sistema->lista_evidencias = novo;
    sistema->total_evidencias++;
    
    printf("Evidencia cadastrada com sucesso! ID: %d\n", novo->evidencia.id);
}

void listarEvidencias(SistemaInvestigacao* sistema) {
    printf("\n--- LISTA DE EVIDENCIAS ---\n");
    
    if(sistema->lista_evidencias == NULL) {
        printf("Nenhuma evidencia cadastrada.\n");
        return;
    }
    
    NoEvidencia* atual = sistema->lista_evidencias;
    while(atual != NULL) {
        printf("\nID: %d\n", atual->evidencia.id);
        printf("Descricao: %s\n", atual->evidencia.descricao);
        printf("Local: %s\n", atual->evidencia.local);
        printf("Relevancia: %d/5\n", atual->evidencia.relevancia);
        printf("------------------------\n");
        atual = atual->proximo;
    }
}

void associarEvidenciaSuspeito(SistemaInvestigacao* sistema) {
    int idSuspeito, idEvidencia;
    
    printf("\n--- ASSOCIAR EVIDENCIA A SUSPEITO ---\n");
    
    if(sistema->total_suspeitos == 0) {
        printf("Nenhum suspeito cadastrado.\n");
        return;
    }
    
    if(sistema->lista_evidencias == NULL) {
        printf("Nenhuma evidencia cadastrada.\n");
        return;
    }
    
    printf("ID do Suspeito: ");
    scanf("%d", &idSuspeito);
    printf("ID da Evidencia: ");
    scanf("%d", &idEvidencia);
    getchar();

    if(idSuspeito < 1 || idSuspeito > sistema->total_suspeitos) {
        printf("Suspeito nao encontrado!\n");
        return;
    }

    NoEvidencia* atual = sistema->lista_evidencias;
    int evidenciaEncontrada = 0;
    
    while(atual != NULL) {
        if(atual->evidencia.id == idEvidencia) {
            evidenciaEncontrada = 1;
            break;
        }
        atual = atual->proximo;
    }
    
    if(!evidenciaEncontrada) {
        printf("Evidencia nao encontrada!\n");
        return;
    }
    
    printf("Associacao realizada com sucesso!\n");
    printf("Suspeito: %s\n", sistema->suspeitos[idSuspeito-1].nome);
    printf("Evidencia: %s\n", atual->evidencia.descricao);
}

void analisarCaso(SistemaInvestigacao* sistema) {
    printf("\n=== ANALISE DO CASO ===\n");
    
    if(sistema->total_suspeitos == 0) {
        printf("Nenhum suspeito para analisar.\n");
        return;
    }

    int maxSuspeita = -1;
    int indicePrincipal = -1;
    
    for(int i = 0; i < sistema->total_suspeitos; i++) {
        if(sistema->suspeitos[i].suspeita > maxSuspeita) {
            maxSuspeita = sistema->suspeitos[i].suspeita;
            indicePrincipal = i;
        }
    }
    
    if(indicePrincipal != -1) {
        Suspeito* principal = &sistema->suspeitos[indicePrincipal];
        printf("\n>>> PRINCIPAL SUSPEITO <<<\n");
        printf("Nome: %s\n", principal->nome);
        printf("Nivel de Suspeita: %d/100\n", principal->suspeita);
        printf("Idade: %d\n", principal->idade);
        printf("Historico: %s\n", principal->historico);
        
        if(principal->suspeita >= 80) {
            printf("\n🔴 ALTA PROBABILIDADE DE ENVOLVIMENTO\n");
        } else if(principal->suspeita >= 60) {
            printf("\n🟡 PROVAVEL ENVOLVIMENTO\n");
        } else {
            printf("\n🟢 BAIXA PROBABILIDADE\n");
        }
    }
    
    printf("\nTotal de Suspeitos: %d\n", sistema->total_suspeitos);
    printf("Total de Evidencias: %d\n", sistema->total_evidencias);
}

void liberarMemoria(SistemaInvestigacao* sistema) {
    NoEvidencia* atual = sistema->lista_evidencias;
    while(atual != NULL) {
        NoEvidencia* temp = atual;
        atual = atual->proximo;
        free(temp);
    }
    printf("Memoria liberada com sucesso!\n");
}