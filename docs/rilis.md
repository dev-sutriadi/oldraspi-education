## Legenda interaktif untuk 10 jenis unsur

- Di tabel periodik, klik nama atau warna pada legenda. Tekan J untuk melihat jenis unsur terpilih.
- Pilih Logam alkali, lalu bandingkan Li, Na dan K. Diagram menandai elektron terluar dengan titik merah yang lebih besar. Halaman ini juga menjelaskan mengapa hidrogen tergolong nonlogam.
- Pilih Lihat detail atau tekan Enter untuk membuka gambar unsur. Esc kembali ke kelompok tanpa mengubah jawaban kuis. Seluruh penjelasan tersedia luring.

## Tabel periodik interaktif

- Buka Sains → Unsur kimia → Tabel periodik (T). Klik salah satu dari 118 unsur untuk melihat gambar, sifat unsur dan diagram kulit elektron.
- Kartu galeri juga bisa diklik. Gunakan panah kiri dan kanan untuk berpindah unsur dan Esc untuk kembali. Kuis tetap tersimpan selama pengguna menjelajahi tabel.
- Data tersedia luring. Lihat docs/kimia.md untuk sumber, penjelasan bobot atom dan catatan tentang angka perkiraan.

## Galeri kimia dan kredit

- Sains → Unsur kimia → Galeri (M) menampilkan 118 kartu. Gunakan panah kiri dan kanan untuk mengganti halaman.
- Tekan 2 untuk melihat diagram air, karbon dioksida dan metana. Esc kembali ke kuis tanpa mengulang.
- F2 membuka kredit. Sebanyak 111 ilustrasi Kalzium karya Jarle Akselsen disertai sumber SVG dan GPL versi 2. Tujuh ilustrasi tambahan digambar langsung.
- Geografi memakai enam desain bendera OpenClipart melalui Kalzium. Lihat docs/NOTICE-Kalzium.txt dalam arsip untuk atribusi dan lisensi.

## Pemasangan

Launcher klasik dengan lima aplikasi dan 15 topik luring. Gunakan paket ARMv6 musl pada Alpine Linux armhf dengan desktop X11.

```sh
doas apk add libx11 cairo font-dejavu
mkdir -p "$HOME/ruztpi-education"
tar xzf ruztpi-education-armv6-musl.tar.gz -C "$HOME/ruztpi-education"
"$HOME/ruztpi-education/ruztpi-education"
```

Uji otomatis menggunakan emulasi ARM dan X11 virtual. Kinerja Raspberry Pi dengan RAM 256 MB masih perlu diukur di perangkat fisik.
