Lesson Learned - Praktikum P12 (MPICH Multi-Node dengan Docker)

Ringkasan:
- Tujuan: Mengubah implementasi MPI dari single-node menjadi multi-node menggunakan Docker.
- Pendekatan: Membangun image berbasis Ubuntu yang berisi MPICH dan OpenSSH, lalu menjalankan beberapa container sebagai "node".

Poin-poin penting:
- MPICH (hydra) memerlukan mekanisme remote launch (biasanya ssh). Oleh karena itu container-node harus menjalankan `sshd` dan menerima koneksi SSH dari launcher.
- Untuk lab sederhana, kunci SSH statis di-bake ke image agar semua container berbagi kunci yang sama; ini mempermudah autentikasi, tetapi jangan dilakukan pada lingkungan produksi.
- `mpiexec -hosts node1,node2,node3 -np 3` menjalankan satu proses pada tiap host yang tercantum. Anda dapat menyesuaikan jumlah proses per host dengan format `node:slots`.
- Argumen CLI kedua sekarang dipakai untuk memvalidasi jumlah pemroses yang diminta pengguna, sehingga program tidak hanya bergantung pada `-np` di `mpiexec`.
- Demo bertahap lebih meyakinkan jika ditunjukkan dalam dua tahap: 3 node sebagai baseline, lalu 5 node untuk memperlihatkan skalabilitas konfigurasi compose.

Masalah yang mungkin ditemui & solusi:
- Error koneksi SSH: Pastikan `sshd` berjalan dan `authorized_keys` berisi public key yang cocok.
- Nama host tidak ditemukan: pastikan service didefinisikan di `docker-compose.yml` dan menggunakan network yang sama (compose membuat DNS internal otomatis).
- Performa: Docker container pada satu mesin fisik tetap berbagi sumber daya host; untuk eksperimen multi-node sejati gunakan beberapa VM/mesin fisik atau swarm/kubernetes.

Perbaikan potensial:
- Buat mekanisme pembuatan kunci SSH saat runtime dan distribusi kunci yang lebih aman (misalnya melalui volume atau orchestrator secrets).
- Tambahkan healthcheck pada tiap node untuk menunggu `sshd` siap sebelum launcher menjalankan `mpiexec`.
- Otomatisasi pengukuran waktu dan kumpulkan hasil ke file log.

Kesimpulan:
- Menggunakan Docker memungkinkan eksperimen multi-node MPI pada satu host fisik dengan konfigurasi jaringan internal.
- Tantangan utama adalah autentikasi/penyediaan mekanisme start-up (SSH) untuk proses remote launch.
