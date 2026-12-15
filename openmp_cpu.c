#include <stdio.h>
#include <stdlib.h>
#include <omp.h>

unsigned long long chance(unsigned long long id) {
    id += 0x9e3779b97f4a7c15ULL;
    id = (id ^ (id >> 30)) * 0xbf58476d1ce4e5b9ULL;
    id = (id ^ (id >> 27)) * 0x94d049bb133111ebULL;
    return (id ^ (id >> 31)) % 100;
}

int main(int argc, char *argv[]) {

    if (argc != 5) {
        printf("Informe X, Y, P e T.\n");
        return 1;
    }

    int X = atoi(argv[1]); // Seguidores
    int Y = atoi(argv[2]); // Criadores
    int P = atoi(argv[3]); // Postagens
    int T = atoi(argv[4]); // Threads

    long long total_likes = 0;
    long long interacoes = (long long) X * Y * P;

    omp_set_dynamic(0);
    omp_set_num_threads(T);

    double inicio = omp_get_wtime();

    #pragma omp parallel for collapse(2) reduction(+:total_likes) schedule(static)
    for (int y = 0; y < Y; y++) {
        for (int p = 0; p < P; p++) {

            int novos_likes = 0;

            for (int x = 0; x < X; x++) {

                long long id = ((long long)y * P + p) * X + x;

                if (chance(id + 12345) < 30) {
                    novos_likes++;
                }
            }

            total_likes += novos_likes;
        }
    }

    double tempo = omp_get_wtime() - inicio;

    printf("Seguidores: %d\n", X);
    printf("Criadores: %d\n", Y);
    printf("Postagens: %lld\n", (long long) Y * P);
    printf("Threads solicitadas: %d\n", T);
    printf("Interacoes: %lld\n", interacoes);
    printf("Novos likes: %lld\n", total_likes);
    printf("Tempo: %.6f segundos\n", tempo);

    return 0;
}