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
docker logs -f launcher
```

Catatan:
- `launcher` akan menjalankan perintah: `mpiexec -hosts node1,node2,node3 -np 3 /home/mpiuser/p11 1000000`.
- Jika ingin menambah node, tambahkan service `node4` di `docker-compose.yml` dan ubah argumen `-hosts`/`-np` sesuai.

Debug:
- Jika mpiexec gagal karena SSH, periksa bahwa container `nodeX` menjalankan `sshd` dan authorized_keys tersedia.
