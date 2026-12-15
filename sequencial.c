#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Gera a chance de like de forma reproduzivel
unsigned long long chance(unsigned long long id) {
    id += 0x9e3779b97f4a7c15ULL;
    id = (id ^ (id >> 30)) * 0xbf58476d1ce4e5b9ULL;
    id = (id ^ (id >> 27)) * 0x94d049bb133111ebULL;
    return (id ^ (id >> 31)) % 100;
}

int main(int argc, char *argv[]) {

    if (argc != 4) {
        printf("Informe X, Y e P.\n");
        return 1;
    }

    int X = atoi(argv[1]); // Seguidores
    int Y = atoi(argv[2]); // Criadores
    int P = atoi(argv[3]); // Postagens por criador

    long long total_likes = 0;
    long long interacoes = 0;

    clock_t inicio = clock();

    // Percorrer criadores
    for (int y = 0; y < Y; y++) {

        // Percorrer postagens
        for (int p = 0; p < P; p++) {

            int novos_likes = 0;

            // Percorrer seguidores
            for (int x = 0; x < X; x++) {

                if (chance(interacoes + 12345) < 30) {
                    novos_likes++;
                }

                interacoes++;
            }

            total_likes += novos_likes;
        }
    }

    clock_t fim = clock();

    double tempo = (double)(fim - inicio) / CLOCKS_PER_SEC;

    printf("Seguidores: %d\n", X);
    printf("Criadores: %d\n", Y);
    printf("Postagens: %lld\n", (long long) Y * P);
    printf("Interacoes: %lld\n", interacoes);
    printf("Novos likes: %lld\n", total_likes);
    printf("Tempo: %.6f segundos\n", tempo);

    return 0;
}