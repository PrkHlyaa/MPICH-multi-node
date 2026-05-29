Panduan singkat menjalankan Praktikum MPICH multi-node (Docker)

Prasyarat:
- Docker & Docker Compose terpasang pada mesin.

Langkah cepat:

1. Buka terminal pada folder proyek (tempat file `Dockerfile` dan `docker-compose.yml`).

2. Build dan jalankan semua service:

```bash
./run.sh
```

3. Tampilkan output hasil MPI (launcher menjalankan mpiexec otomatis):

```bash
docker logs -f launcher3
docker logs -f launcher5
```

Catatan:
- `launcher3` menjalankan demo awal 3 node: `mpiexec -hosts node1,node2,node3 -np 3 /home/mpiuser/p12 1000000 3`.
- `launcher5` menjalankan demo bertahap 5 node: `mpiexec -hosts node1,node2,node3,node4,node5 -np 5 /home/mpiuser/p12 1000000 5`.
- Argumen CLI program sekarang memakai format: `./p12 N jumlah_proses` dan jumlah proses harus sama dengan `-np`.

Debug:
- Jika mpiexec gagal karena SSH, periksa bahwa container `nodeX` menjalankan `sshd` dan authorized_keys tersedia.
