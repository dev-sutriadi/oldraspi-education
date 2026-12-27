# Tabel periodik interaktif • v0.3.0

## Mencoba

1. Dari Semua aplikasi pilih Sains (4) → Unsur kimia. Pilih Tabel periodik (T).
2. Klik sekali pada Fe di periode 4, golongan 8. Gambar ragum, simbol, nama Besi, nomor atom 26, fakta tentang baja dan skema kulit elektron langsung tampil. Cara lain adalah memilih dengan panah lalu menekan Enter.
3. Panah kanan dan kiri berpindah menurut nomor atom. Panah atas dan bawah di tabel mengikuti kolom visual. Dua deret bawah memuat lantanida 57–71 dan aktinida 89–103. Nomor di atas tabel menunjukkan golongan pada bagian utama. Warna menunjukkan jenis unsur.
4. Esc dari detail kembali ke tabel atau halaman galeri tempat kartu dibuka. Esc berikutnya melanjutkan kuis tanpa mengganti soal. Tekan F2 untuk kredit.
5. Galeri (M) tetap memuat 10 halaman dan diagram molekul. Kartu unsur di galeri kini juga bisa diklik sekali.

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
