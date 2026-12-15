#include <stdio.h>
#include <stdlib.h>
#include <cuda_runtime.h>
#include <chrono>

// Mesma chance de like das outras versoes
__device__ unsigned long long chance(unsigned long long id) {
    id += 0x9e3779b97f4a7c15ULL;
    id = (id ^ (id >> 30)) * 0xbf58476d1ce4e5b9ULL;
    id = (id ^ (id >> 27)) * 0x94d049bb133111ebULL;
    return (id ^ (id >> 31)) % 100;
}

// Funcao executada na GPU
__global__ void calcular_likes(
    long long interacoes,
    unsigned long long *total_likes
) {
    int thread = threadIdx.x;

    long long id = blockIdx.x * blockDim.x + thread;
    long long salto = gridDim.x * blockDim.x;

    unsigned long long novos_likes = 0;

    // Cada thread processa suas interacoes
    for (long long i = id; i < interacoes; i += salto) {
        if (chance(i + 12345) < 30) {
            novos_likes++;
        }
    }

    // Memoria compartilhada dentro do bloco
    __shared__ unsigned long long likes[128];

    likes[thread] = novos_likes;

    __syncthreads();

    // Soma os likes das threads do bloco
    for (int s = blockDim.x / 2; s > 0; s /= 2) {
        if (thread < s) {
            likes[thread] += likes[thread + s];
        }

        __syncthreads();
    }

    // Soma os likes do bloco ao resultado global
    if (thread == 0) {
        atomicAdd(total_likes, likes[0]);
    }
}

// Verifica erros do CUDA
void verificar(cudaError_t erro) {
    if (erro != cudaSuccess) {
        printf("Erro CUDA: %s\n", cudaGetErrorString(erro));
        exit(1);
    }
}

int main(int argc, char *argv[]) {

    if (argc != 5) {
        printf("Informe X, Y, P e B.\n");
        return 1;
    }

    int X = atoi(argv[1]); // Seguidores
    int Y = atoi(argv[2]); // Criadores
    int P = atoi(argv[3]); // Postagens por criador
    int B = atoi(argv[4]); // Blocos

    int T = 128; // Threads por bloco

    long long interacoes = (long long) X * Y * P;

    unsigned long long total_likes = 0;
    unsigned long long *gpu_likes;

    // Aloca memoria na GPU
    verificar(cudaMalloc(&gpu_likes, sizeof(total_likes)));
    verificar(cudaMemset(gpu_likes, 0, sizeof(total_likes)));
    verificar(cudaDeviceSynchronize());

    auto inicio = std::chrono::steady_clock::now();

    // Executa o processamento na GPU
    calcular_likes<<<B, T>>>(interacoes, gpu_likes);

    verificar(cudaGetLastError());
    verificar(cudaDeviceSynchronize());

    // Transfere o resultado da GPU para a CPU
    verificar(cudaMemcpy(&total_likes, gpu_likes,
        sizeof(total_likes), cudaMemcpyDeviceToHost));

    auto fim = std::chrono::steady_clock::now();

    double tempo =
        std::chrono::duration<double>(fim - inicio).count();

    printf("Dispositivo: GPU CUDA\n");
    printf("Seguidores: %d\n", X);
    printf("Criadores: %d\n", Y);
    printf("Postagens: %lld\n", (long long) Y * P);
    printf("Blocos: %d\n", B);
    printf("Threads por bloco: %d\n", T);
    printf("Interacoes: %lld\n", interacoes);
    printf("Novos likes: %llu\n", total_likes);
    printf("Tempo: %.6f segundos\n", tempo);

    cudaFree(gpu_likes);

    return 0;
}