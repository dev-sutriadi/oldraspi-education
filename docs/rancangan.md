# Ruztpi Education

Catatan awal untuk proyek mandiri di [oldraspi-education](https://github.com/dev-sutriadi/oldraspi-education). Nama aplikasi dan perintah peluncur adalah `ruztpi-education`. Permainan di oldraspi-edutainment tetap terpisah.

## Arah rancangan

Satu peluncur klasik berbahasa Indonesia menampilkan seluruh aplikasi. Pilih satu aplikasi lalu pindah topik di dalam jendelanya. Satu proses, satu permukaan gambar kerja RGB565, ikon dari bentuk geometris, tanpa OpenGL atau layanan latar. Target awal Raspberry Pi ARMv6 dengan RAM 256 MB, Alpine Linux armhf dan X11. Ukur kembali pada perangkat fisik sebelum menyatakan batas RAM terpenuhi.

## Pengelompokan awal

Terinspirasi [KDE Education Project](https://en.wikipedia.org/wiki/KDE_Education_Project) dan [katalog pendidikan KDE](https://apps.kde.org/categories/education/). Nama KDE di bawah menunjukkan kemiripan tujuan belajar. Implementasi dan ikon peluncur dibuat tersendiri. Sejak 0.2.0, [aset pelajaran dari Kalzium](aset-kde.md) ditinjau per berkas. Cakupan awal hanya topik di kolom terakhir.

| Aplikasi | Acuan fungsi | Topik tahap pertama |
| --- | --- | --- |
| Matematika | KBruch, KAlgebra | Operasi dasar, pecahan senilai, persen |
| Bahasa | KWordQuiz, Parley, Kanagram, KHangMan | Kosakata dua arah dan susun kata |
| Geografi | KGeography, Marble | Bendera, ibu kota, negara |
| Sains | Kalzium, KStars, Step | Unsur, tata surya, satuan fisika |
| Logika | KTurtle | Menyusun perintah robot pada tiga lintasan |

## Urutan pengembangan

1. Buat katalog bersama, navigasi tetikus dan papan ketik, favorit, riwayat dan skor lokal.
2. Uji latihan dari kelima aplikasi, lalu ukur waktu buka, respons tombol, CPU saat diam dan RSS di Raspberry Pi.
3. Tambah bank soal yang dapat disunting guru. Pertahankan mesin latihan bersama untuk materi sejenis.
4. Evaluasi geometri dan grafik di Matematika, peta luring di Geografi serta simulasi sederhana di Sains. Ukur biaya memori tiap penambahan sebelum memperluas paket bawaan.
