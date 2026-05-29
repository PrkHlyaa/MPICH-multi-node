#include <stdio.h>
#include <stdlib.h>
#include <mpi.h>   /* Header utama MPI */

int main(int argc, char *argv[]) {

    int rank;                   /* ID proses saat ini (0..size-1) */
    int size;                   /* Total jumlah proses */
    long long N;                /* Batas akhir penjumlahan */
    int expected_size;          /* Jumlah pemroses yang diminta dari CLI */
    long long local_sum = 0;    /* Akumulator lokal tiap proses */
    long long global_sum = 0;   /* Hasil akhir (rank 0) */

    double t_start, t_end;      /* Penanda waktu */

    /* LANGKAH 1: Inisialisasi MPI */
    MPI_Init(&argc, &argv);

    /* LANGKAH 2: Ambil rank dan size */
    MPI_Comm_rank(MPI_COMM_WORLD, &rank);
    MPI_Comm_size(MPI_COMM_WORLD, &size);

    printf("Rank = %d | Size = %d\n", rank, size);

    /* LANGKAH 3: Tentukan nilai N dan jumlah pemroses dari CLI */
    if (argc > 1) {
        N = atoll(argv[1]);
    } else {
        N = 1000000;
    }

    if (argc > 2) {
        expected_size = atoi(argv[2]);
    } else {
        expected_size = size;
    }

    if (expected_size != size) {
        if (rank == 0) {
            fprintf(
                stderr,
                "Error: jumlah pemroses CLI (%d) tidak sama dengan MPI size (%d)\n",
                expected_size,
                size
            );
        }
        MPI_Finalize();
        return 1;
    }

    /* LANGKAH 4: Sinkronisasi awal */
    MPI_Barrier(MPI_COMM_WORLD);

    /* LANGKAH 5: Mulai hitung waktu */
    t_start = MPI_Wtime();

    /* LANGKAH 6: Pembagian range kerja */
    long long chunk = N / size;
    long long leftover = N % size;

    long long start, end;

    if ((long long) rank < leftover) {
        start = (long long) rank * (chunk + 1) + 1;
        end = start + chunk;
    } else {
        start = (long long) rank * chunk + leftover + 1;
        end = start + chunk - 1;
    }

    /* LANGKAH 7: Penjumlahan lokal */
    for (long long i = start; i <= end; i++) {
        local_sum += i;
    }

    /* LANGKAH 8: Output proses lokal */
    for (int r = 0; r < size; r++) {

        if (rank == r) {
            printf(
                "[Proses %d] Rentang: %lld s/d %lld | Lokal sum: %lld\n",
                rank,
                start,
                end,
                local_sum
            );
        }

        MPI_Barrier(MPI_COMM_WORLD);
    }

    /*
     * LANGKAH 9: MPI_Reduce
     * Mengumpulkan semua local_sum ke rank 0
     * MPI_SUM digunakan untuk menjumlahkan semua nilai
     */
    MPI_Reduce(
        &local_sum,
        &global_sum,
        1,
        MPI_LONG_LONG,
        MPI_SUM,
        0,
        MPI_COMM_WORLD
    );

    /* LANGKAH 10: Selesai hitung waktu */
    t_end = MPI_Wtime();

    /* LANGKAH 11: Hasil akhir + verifikasi (hanya rank 0) */
    if (rank == 0) {

        long long expected = N * (N + 1) / 2;

        printf("\n=== HASIL AKHIR ===\n");
        printf("Jumlah pemroses CLI  : %d\n", expected_size);
        printf("Jumlah pemroses MPI  : %d\n", size);
        printf("Hasil MPI Reduce      : %lld\n", global_sum);
        printf("Verifikasi N(N+1)/2   : %lld\n", expected);
        printf(
            "Status                 : %s\n",
            (global_sum == expected) ? "BENAR" : "SALAH"
        );

        printf("Waktu eksekusi         : %.6f detik\n",
               t_end - t_start);
    }

    /* LANGKAH 12: Finalisasi MPI */
    MPI_Finalize();

    return 0;
}