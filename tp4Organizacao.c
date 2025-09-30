#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <math.h>
#include <time.h>
#define REF 24

// Função para converter binários em texto
int converteBinarios(const char *bits, char *texto, int tamanho) {
    const char *delimitador = " ";
    char *palavra = strtok((char *)bits, delimitador);
    int pos = 0;

    while (palavra != NULL) { //enquanto leitura for valida vai continuar conversão em char
        int contador = 0;
        int potencia = 64;
        for (int i = 0; i < 7; i++) {
            if (palavra[i] == '1') {
                contador += potencia;
            }
            potencia /= 2;
        }

        if (isalpha(contador)) { //condição para manter valores dentro de A-Z
            if (contador < 'A') {
                contador = 'Z' - ('A' - contador) + 1;
            } else if (contador > 'Z') {
                contador = 'A' + (contador - 'Z') - 1;
            }
        } else { // Qualquer caractere não alfabético é convertido para espaço
            contador = ' ';
        }

        texto[pos] = contador;
        pos++;

        palavra = strtok(NULL, delimitador);
    }

    texto[pos] = '\0';
    return pos;
}

// Função que verifica cada janela deslizante para saber quantas vezes o quadrigrama aparece no texto
double *pontua(double *vetor, int tamFrase, char (*matriz)[4]) {
    for (int i = 0; i < tamFrase - 3; i++) {//for que vai analisar toda matriz
        for (int j = 0; j < tamFrase - 3; j++) {
            if (strcmp(matriz[i], matriz[j]) == 0) { //ele esta comparando todos espaços da matriz para tentar encontrar um padrão 
                vetor[i]++;//armazenando essa comparação em um vetor que vai armazenar todos que são iguais
            }
        }
    }
    return vetor;
}

// Função que calcula a probabilidade logarítmica de todos os quadrigramas do texto
double calculaLog(double *pontuacao, int tamFrase) {
    double probabilidade = 0;
    for (int i = 0; i < tamFrase - 3; i++) {
        probabilidade += log(pontuacao[i] / tamFrase);//calcula a probabilidade de cada espaço do vetor e soma 
    }
    return probabilidade;
}

void janelasDeslizante(char matriz[][4], char *frase) {
    int tam = strlen(frase) - 3;
    int z = 0;
    char janela[4];

    for (int i = 0; i < tam; i++) {
        for (int j = 0; j < 4; j++) {
            janela[j] = frase[i + j];//janela desliza na frase no tamanho 4
            matriz[z][j] = janela[j];//matriz armazena os caracteres,4 caracteres por espaço da matriz
        }
        z++;
    }
}

//função que vai contar as palavras que se repetem
int contadorPalavrasNoTexto(char *palavra, char *testechar) {
    int contador = 0;
    char *textoauxiliar = (char *)malloc(strlen(testechar) + 1);
    if (textoauxiliar == NULL) {
        perror("Erro na alocação de memória");
        exit(EXIT_FAILURE);
    }
    strcpy(textoauxiliar, testechar);

    char *palavraNoTexto = strtok(textoauxiliar, " ");
    while (palavraNoTexto != NULL) {
        if (strncasecmp(palavraNoTexto, palavra, strlen(palavra)) == 0) {
            contador++;
        }
        palavraNoTexto = strtok(NULL, " ");
    }

    free(textoauxiliar);
    return contador;
}

//função que confere se o texto tem palavras parecidas com as do quadro
int confereTexto(char *testechar) {
    //banco de palavras 
    char refIng[REF][10] = {"the", "and", "in", "is", "it", "to", "was", "for", "as", "you", "of", "that", "are", "with", "be", "from", "they", "by", "but", "how", "do", "if", "ion", "ing"};
    for (int i = 0; i < REF; i++) {
        int contadorPalavrasIng = contadorPalavrasNoTexto(refIng[i], testechar);
        if (contadorPalavrasIng >= 1) {
            return 1;
        }
    }
    return 0;
}

int main() {
    char *binarios = NULL;//vetor recebe binarios
    size_t bufferSize = 0;

    printf("Digite a sequência de bits: ");
    size_t tamanho = getline(&binarios, &bufferSize, stdin);//leitura e alocação binarios

    char *frase = (char *)malloc(tamanho / 8 * sizeof(char));//variavel que recebe caracteres
    if (frase == NULL) {
        perror("Erro na alocação de memória");
        exit(EXIT_FAILURE);
    }
    converteBinarios(binarios, frase, tamanho);

    printf("Frase convertida:\n%s\n", frase);

    int tamFrase = strlen(frase);
    char matriz[tamFrase - 3][4];

    janelasDeslizante(matriz, frase);

    double *pontuacao = (double *)malloc((tamFrase - 3) * sizeof(double));
    if (pontuacao == NULL) {
        perror("Erro na alocação de memória");
        exit(EXIT_FAILURE);
    }
    for (int i = 0; i < tamFrase - 3; i++) {
        pontuacao[i] = 0;
    }

    double probabilidade = calculaLog(pontuacao, tamFrase);

    int maximoDeTeste = 10000;//numero de testes
    srand(time(NULL));//semente que gra valores aleatorios

    while (maximoDeTeste > 0) {
        char *testechar = (char *)malloc(tamFrase * sizeof(char));
        if (testechar == NULL) {
            perror("Erro na alocação de memória");
            exit(EXIT_FAILURE);
        }
        for (int i = 0; i < tamFrase - 3; i++) {
            pontuacao[i] = 0;
        }
        probabilidade = 0;
        for (int i = 0; i < tamFrase - 3; i++) {
            for (int j = 0; j < 4; j++) {
                matriz[i][j] = 0;
            }
        }

        int geraNum = (rand() % 26) + 1;

        for (int i = 0; i < tamFrase; i++) {
            char caractereOriginal = frase[i];
            if (caractereOriginal != ' ') {
                char caractereGerado = caractereOriginal + geraNum;
                if (caractereGerado > 'Z') {
                    caractereGerado -= 26;
                }
                if (caractereGerado < 'A') {
                    caractereGerado += 26;
                }
                testechar[i] = caractereGerado;//aux recebe caracteres gerados
            } else {
                testechar[i] = ' ';
            }
        }

        int resultado = confereTexto(testechar);
        if (resultado >= 1) {//caso a comparação com as palavras ingles aconteça ele imprime a frase e retorna a 0
            printf("Texto gerado:\n%s\n", testechar);
            return 0;
        }

        printf("Texto gerado:\n%s\n", testechar);

        janelasDeslizante(matriz, testechar);
        pontuacao = pontua(pontuacao, tamFrase, matriz);
        probabilidade = calculaLog(pontuacao, tamFrase);

        maximoDeTeste--;
        free(testechar);
    }

    free(pontuacao);
    free(binarios);
    free(frase);

    return 0;
}