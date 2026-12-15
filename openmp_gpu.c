#include <stdio.h>
#include <stdlib.h>
#include <omp.h>

#pragma omp declare target

unsigned long long chance(unsigned long long id) {
    id += 0x9e3779b97f4a7c15ULL;
    id = (id ^ (id >> 30)) * 0xbf58476d1ce4e5b9ULL;
    id = (id ^ (id >> 27)) * 0x94d049bb133111ebULL;
    return (id ^ (id >> 31)) % 100;
}

#pragma omp end declare target

int main(int argc, char *argv[]) {

    if (argc != 5) {
        printf("Informe X, Y, P e B.\n");
        return 1;
    }

    int X = atoi(argv[1]); // Seguidores
    int Y = atoi(argv[2]); // Criadores
    int P = atoi(argv[3]); // Postagens por criador
    int B = atoi(argv[4]); // Equipes da GPU

    long long interacoes = (long long) X * Y * P;
    long long total_likes = 0;

    // Inicializa e verifica a GPU
    int usando_cpu = 1;

    #pragma omp target map(from:usando_cpu)
    {
        usando_cpu = omp_is_initial_device();
    }

    if (usando_cpu) {
        printf("Erro: GPU nao utilizada.\n");
        return 1;
    }

    double inicio = omp_get_wtime();

    // Distribui as interacoes entre equipes e threads
    #pragma omp target teams distribute parallel for \
        num_teams(B) thread_limit(128) \
        map(tofrom:total_likes) reduction(+:total_likes)
    for (long long id = 0; id < interacoes; id++) {

        if (chance(id + 12345) < 30) {
            total_likes++;
        }
    }

    double tempo = omp_get_wtime() - inicio;

    printf("Dispositivo: GPU\n");
    printf("Seguidores: %d\n", X);
    printf("Criadores: %d\n", Y);
    printf("Postagens: %lld\n", (long long) Y * P);
    printf("Equipes solicitadas: %d\n", B);
    printf("Interacoes: %lld\n", interacoes);
    printf("Novos likes: %lld\n", total_likes);
    printf("Tempo: %.6f segundos\n", tempo);

    return 0;
}