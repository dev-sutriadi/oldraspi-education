# Aset KDE di Ruztpi Education 0.2.0

## Galeri kimia

Sumber yang diperiksa pada 27 Desember 2026 adalah [Kalzium, revisi c88e47e](https://invent.kde.org/education/kalzium/-/tree/c88e47e0b9aa0cde35f95bdd14774d2f81e6051d/data). Lihat [kredit dan syarat distribusi](NOTICE-Kalzium.txt) serta [GPL versi 2](GPL-2.0.txt). F2 menampilkan kredit luring di aplikasi.

[Koleksi school](https://invent.kde.org/education/kalzium/-/tree/c88e47e0b9aa0cde35f95bdd14774d2f81e6051d/data/iconsets/school) berisi 118 SVG bernomor atom. Gambar menunjukkan contoh penggunaan atau ciri unsur. Misalnya, Na digambarkan dengan garam yang mengandung natrium dalam bentuk senyawa. Sebanyak 37 kartu (43, 61 dan 84–118) memakai tanda radioaktif dengan lambang unsur yang berbeda. Foto di data/toolpics menggambarkan peralatan laboratorium dan tidak disertakan.

| Nomor atom | Hasil pemeriksaan | Pemakaian |
| --- | --- | --- |
| 111 lainnya | Metadata dc:creator Jarle Akselsen dan cc:license GPL/2.0, cocok dengan catatan yang tersedia | SVG asli dalam school.tar.gz dan salinan RGB565 di bawah GPL-2.0-only |
| 2, 3, 74 | Nama pada SVG berbeda dari [COPYRIGHT](https://invent.kde.org/education/kalzium/-/blob/c88e47e0b9aa0cde35f95bdd14774d2f81e6051d/data/iconsets/school/COPYRIGHT) | Balon helium, baterai litium, lampu wolfram digambar sendiri |
| 9, 54, 60, 83 | Metadata pembuat dan lisensi tidak ditemukan | Gambar sendiri untuk pasta gigi berfluorida, lampu kilat xenon, magnet neodimium dan kristal bismut |

Aplikasi membuka paket saat menampilkan halaman galeri. Satu slot 96 × 96 × 2 = 18.432 byte. Sebanyak 12 kartu per halaman dibaca satu per satu. Paket gambar berukuran 2.174.976 byte di disk, termasuk tujuh slot nol. Jika paket tidak ada, nama dan simbol tetap tampil. Ikon peluncur tetap digambar langsung. Tidak ada pemuatan SVG atau koneksi internet saat digunakan.

## Data lainnya

[Pemetaan lisensi Kalzium](https://invent.kde.org/education/kalzium/-/blob/c88e47e0b9aa0cde35f95bdd14774d2f81e6051d/.reuse/dep5) mencatat dua kelompok data.

- Tiga diagram ikatan disederhanakan dari data/molecules karya Jerome Pansanel (2006), BSD-3-Clause. Diagram bukan model ruang. Metana berbentuk tetrahedral.
- Enam bendera digambar ulang dengan acuan warna dan proporsi data/maps dari OpenClipart (CC0-1.0). Prancis, Italia, Jerman, Swedia, Finlandia dan Denmark tidak membutuhkan berkas PNG saat dijalankan.

## Regenerasi untuk pengembang

Dari akar proyek atau /usr/share/ruztpi-education yang disalin ke direktori kerja, gunakan Python 3, kompiler C, pkg-config, Cairo dan librsvg 2.46 atau lebih baru. Untuk mengedit SVG, ekstrak school.tar.gz. Versi librsvg yang berbeda dapat menghasilkan tepi gambar yang sedikit berbeda.

```sh
cc tools/render.c -o render $(pkg-config --cflags --libs librsvg-2.0)
python3 tools/school.py render ./render
gzip -dc assets/kalzium/school.rgb565.gz > assets/kalzium/school.rgb565
```

Untuk mengaudit ulang, gunakan salinan lokal Kalzium pada revisi yang disebut di atas. Verifikasi sebelum mengganti data. Berkas kalzium.sha256 juga mencatat tujuh SVG yang dikecualikan agar keputusan bisa ditinjau. Di repositori Ruztpi Education jalankan langkah berikut, lalu ulangi konversi di atas.

```sh
KDE=/path/to/kalzium
manifest="$PWD/docs/kalzium.sha256"
(cd "$KDE" && sha256sum -c "$manifest")
python3 tools/school.py audit "$KDE"
python3 tools/import_molecules.py "$KDE" > modules/molecules.h
```

## Pedoman untuk modul berikutnya

Periksa repositori masing-masing aplikasi di [KDE Education](https://invent.kde.org/education), termasuk metadata gambar, COPYRIGHT, REUSE dan keterangan pembuat. Pisahkan lisensi kode, data dan gambar. Catat revisi, nama berkas, checksum, perubahan dan kredit yang wajib tampil. Tunda aset dengan izin yang belum jelas. Periksa hasil akhir di arsip rilis dan APK.

Contoh pemeriksaan berikutnya adalah [Marble](https://invent.kde.org/education/marble/-/blob/master/REUSE.toml) untuk peta dan [KStars](https://invent.kde.org/education/kstars/-/blob/master/README.images) untuk astronomi. Beberapa gambar KStars memiliki batasan penggunaan. Tinjau per gambar sebelum mendistribusikan. Lisensi yang dicatat di sini berlaku untuk aset yang disebutkan. Kode aplikasi Ruztpi Education belum memiliki deklarasi lisensi tersendiri.
