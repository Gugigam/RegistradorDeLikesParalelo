#include <stdio.h>
#include <stdlib.h>
#include <mpi.h>

unsigned long long chance(unsigned long long id) {
    id += 0x9e3779b97f4a7c15ULL;
    id = (id ^ (id >> 30)) * 0xbf58476d1ce4e5b9ULL;
    id = (id ^ (id >> 27)) * 0x94d049bb133111ebULL;
    return (id ^ (id >> 31)) % 100;
}

int main(int argc, char *argv[]) {

    MPI_Init(&argc, &argv);

    int rank, processos;

    MPI_Comm_rank(MPI_COMM_WORLD, &rank);
    MPI_Comm_size(MPI_COMM_WORLD, &processos);

    if (argc != 4) {
        if (rank == 0)
            printf("Informe X, Y e P.\n");

        MPI_Finalize();
        return 1;
    }

    int X = atoi(argv[1]); // Seguidores
    int Y = atoi(argv[2]); // Criadores
    int P = atoi(argv[3]); // Postagens por criador

    long long postagens = (long long) Y * P;
    long long likes_locais = 0;
    long long total_likes = 0;

    // Divide as postagens entre os processos
    long long primeiro = postagens * rank / processos;
    long long ultimo = postagens * (rank + 1) / processos;

    MPI_Barrier(MPI_COMM_WORLD);

    double inicio = MPI_Wtime();

    // Cada processo executa sua parte
    for (long long p = primeiro; p < ultimo; p++) {

        int novos_likes = 0;

        for (int x = 0; x < X; x++) {

            long long id = p * X + x;

            if (chance(id + 12345) < 30) {
                novos_likes++;
            }
        }

        likes_locais += novos_likes;
    }

    // Soma os likes de todos os processos
    MPI_Reduce(&likes_locais, &total_likes, 1,
               MPI_LONG_LONG_INT, MPI_SUM, 0,
               MPI_COMM_WORLD);

    double tempo_local = MPI_Wtime() - inicio;
    double tempo = 0;

    // Considera o tempo do processo mais lento
    MPI_Reduce(&tempo_local, &tempo, 1,
               MPI_DOUBLE, MPI_MAX, 0,
               MPI_COMM_WORLD);

    if (rank == 0) {
        printf("Seguidores: %d\n", X);
        printf("Criadores: %d\n", Y);
        printf("Postagens: %lld\n", postagens);
        printf("Processos: %d\n", processos);
        printf("Interacoes: %lld\n", postagens * X);
        printf("Novos likes: %lld\n", total_likes);
        printf("Tempo: %.6f segundos\n", tempo);
    }

    MPI_Finalize();

    return 0;
}