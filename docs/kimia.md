# Tabel periodik interaktif • v0.4.0

## Mencoba

1. Dari Semua aplikasi pilih Sains (4) → Unsur kimia. Pilih Tabel periodik (T).
2. Klik sekali pada Fe di periode 4, golongan 8. Gambar ragum, simbol, nama Besi, nomor atom 26, fakta tentang baja dan skema kulit elektron langsung tampil. Cara lain adalah memilih dengan panah lalu menekan Enter.
3. Panah kanan dan kiri berpindah menurut nomor atom. Panah atas dan bawah di tabel mengikuti kolom visual. Dua deret bawah memuat lantanida 57–71 dan aktinida 89–103. Nomor di atas tabel menunjukkan golongan pada bagian utama. Warna menunjukkan jenis unsur.
4. Esc dari detail kembali ke tabel atau halaman galeri tempat kartu dibuka. Esc berikutnya melanjutkan kuis tanpa mengganti soal. Tekan F2 untuk kredit.
5. Galeri (M) tetap memuat 10 halaman dan diagram molekul. Kartu unsur di galeri kini juga bisa diklik sekali.

## Legenda interaktif

Klik kotak warna atau nama jenis pada legenda. Dari detail unsur, klik label jenis bertanda tanya. Tombol **J** membuka jenis unsur yang sedang dipilih. Penjelasan tersedia luring dan daftar anggota mengikuti data unsur di aplikasi.

Contoh latihan untuk **Logam alkali** adalah memilih Li, Na, lalu K. Susunan elektronnya berbeda (2·1, 2·8·1 dan 2·8·8·1), tetapi masing-masing mempunyai satu elektron di kulit terluar. Saat atom netral melepaskan satu elektron, jumlah proton tetap dan terbentuk ion bermuatan +1. Bandingkan dengan H pada kategori Nonlogam. H juga punya satu elektron, tetapi sifatnya berbeda dari logam alkali.

- Klik lambang untuk memperbarui diagram, jumlah elektron dan penjelasan. Panah kiri dan kanan berpindah antaranggota. Titik merah yang lebih besar menunjukkan elektron di kulit terluar yang terisi. Angkanya juga ditulis. Pada logam transisi, jumlah ini saja tidak cukup untuk menyimpulkan valensi.
- Panah atas dan bawah atau tombol Jenis sebelumnya dan Jenis berikutnya mengganti kelompok. Tab maju satu jenis.
- Enter atau Lihat detail membuka ilustrasi dan data lengkap. Di sini panah kiri dan kanan tetap dalam jenis yang sama. Esc kembali ke penjelasan, lalu ke tampilan asal tanpa mengulang kuis.

### Mengapa warnanya begitu?

Warna mengikuti kategori GroupBlock di [PubChem](https://pubchem.ncbi.nlm.nih.gov/docs/elements). Angka golongan mengikuti kolom tabel utama. Sebagian kategori merujuk pada kesamaan sifat, sebagian berdasarkan posisi, dan lantanida serta aktinida adalah deret. Warna tunggal menyederhanakan konsep yang kadang bertumpang tindih.

- [OpenStax tentang tabel periodik](https://openstax.org/books/chemistry-2e/pages/2-5-the-periodic-table), [konfigurasi elektron](https://openstax.org/books/chemistry-atoms-first-2e/pages/3-4-electronic-structure-of-atoms-electron-configurations) dan [ikatan ion](https://openstax.org/books/chemistry/pages/7-1-ionic-bonding) menjelaskan hubungan antara posisi, susunan elektron dan sifat unsur.
- [Definisi IUPAC](https://goldbook.iupac.org/terms/view/T06456) untuk unsur transisi meninjau keterisian subkulit d pada atom atau kationnya. [PubChem memasukkan seng](https://pubchem.ncbi.nlm.nih.gov/element/Zn) dalam kategori transisi meskipun Zn dan Zn²⁺ memiliki subkulit 3d penuh. [Polonium](https://pubchem.ncbi.nlm.nih.gov/element/Po) mengikuti kategori metaloid dari sumber yang sama.
- [Deret lantanida dan aktinida](https://chem.libretexts.org/Bookshelves/Introductory_Chemistry/Introductory_Chemistry_%28CK-12%29/06%3A_The_Periodic_Table/6.14%3A_Lanthanides_and_Actinides) berada pada periode 6 dan 7. Pada unsur superberat, posisi dan konfigurasi teoretis menjadi petunjuk ketika sifat belum terukur, misalnya [oganeson](https://periodic-table.rsc.org/element/118/Oganesson).

Penjelasan ada di modules/families.h. Uji otomatis memeriksa sepuluh entri legenda, seluruh 118 anggota, kembalinya pengguna ke tampilan asal, dan keutuhan jawaban kuis.

## Asal dan arti data

- Pola navigasi sebelumnya dan berikutnya mengacu pada [Kalzium](https://invent.kde.org/education/kalzium/-/blob/c88e47e0b9aa0cde35f95bdd14774d2f81e6051d/src/detailinfodlg.cpp). Implementasi C11 mandiri di Ruztpi menggunakan Xlib dan Cairo. [Asal ilustrasi, kredit dan lisensi](aset-kde.md) tetap berlaku.
- Bobot atom standar relatif tanpa satuan diambil dari [CIAAW, Abridged Standard Atomic Weights 2024](https://ciaaw.org/abridged-atomic-weights.htm). Angka ringkas tanpa ketidakpastian ditampilkan untuk pembelajaran. Tanda — pada kolom ini berarti tidak ada bobot atom standar.
- Data konfigurasi elektron, keluarga unsur, suhu dalam kelvin dan tahun pengenalan mengacu pada [PubChem](https://pubchem.ncbi.nlm.nih.gov/docs/elements). Sejumlah angka merupakan taksiran. Tahun bersifat ringkas dan bisa berbeda dari tahun isolasi, penamaan atau pengakuan resmi. Lihat [IUPAC](https://iupac.org/what-we-do/periodic-table-of-elements/) untuk tabel periodik dan [Royal Society of Chemistry](https://periodic-table.rsc.org/) untuk penjelasan unsur.
- Kolom suhu menampilkan titik leleh lalu didih. Suhu bergantung pada tekanan dan bentuk zat. Tanda — berarti angka tidak tersedia atau dihilangkan karena memerlukan konteks tambahan. Helium membutuhkan tekanan tinggi untuk memadat. Karbon dan arsen menyublim pada tekanan atmosfer.
- Untuk Lr digunakan konfigurasi [NIST](https://physics.nist.gov/cgi-bin/Elements/elInfo.pl?element=103). Konfigurasi unsur sangat berat dapat berupa prediksi. Skema kulit menghitung elektron per bilangan kuantum utama untuk atom netral. Lingkaran hanya membantu menghitung elektron, bukan lintasan fisik berskala.
- Gambar menunjukkan pemanfaatan, senyawa, atau ciri unsur. Contohnya, gambar untuk natrium adalah garam dapur. Ilustrasi unsur radioaktif tertentu menggunakan lambang radiasi.

## Meninjau dan memperbarui

Data tersedia luring. Python dan akses jaringan hanya dipakai pengembang ketika memperbarui data. Untuk memeriksa ulang dari akar repositori gunakan berkas referensi yang sama.

```sh
curl -fsSL https://pubchem.ncbi.nlm.nih.gov/rest/pug/periodictable/CSV -o pubchem.csv
curl -fsSL https://ciaaw.org/abridged-atomic-weights.htm -o weights.html
python3 tools/elements.py pubchem.csv weights.html > /tmp/ruztpi-elements.inc
diff -u modules/data.inc /tmp/ruztpi-elements.inc
```

Jika checksum berubah, tinjau isi sumber dan perbarui checksum di tools/elements.py sebelum membuat ulang modules/data.inc. Periksa urutan simbol terhadap modules/atlas.h. Keterangan tiap unsur disimpan di modules/chemistry.c. Jalankan make test untuk menguji klik semua unsur, jumlah elektron, navigasi dan pemulihan kuis.

Pada Raspberry Pi, bandingkan VmRSS dan VmHWM di /proc/PID/status sebelum membuka tabel, setelah melihat beberapa unsur, serta saat kembali ke kuis. Uji juga beban CPU saat diam. Detail mengambil satu gambar RGB565 dengan posisi langsung di berkas. Ukuran piksel sumber 18 KiB per gambar tidak mencakup seluruh alokasi proses.
