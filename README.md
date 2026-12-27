# Ruztpi Education

Pusat belajar klasik untuk Raspberry Pi ARMv6 dan Linux X11. Satu peluncur menampilkan lima aplikasi, masing-masing berisi tiga topik. Semua latihan dapat dipakai luring. Lihat [rancangan dan pengelompokan](docs/rancangan.md).

| Nomor | Aplikasi | Topik |
| --- | --- | --- |
| 1 | Matematika | Operasi hitung, pecahan senilai, persen |
| 2 | Bahasa | Inggris–Indonesia, Indonesia–Inggris, susun kata |
| 3 | Geografi | Bendera, ibu kota, negara |
| 4 | Sains | Unsur kimia, tata surya, satuan fisika |
| 5 | Logika | Tiga lintasan robot dengan rintangan |

## Menjalankan di Alpine armhf

Unduh `ruztpi-education-armv6-musl.tar.gz` dari [GitHub Releases](https://github.com/dev-sutriadi/oldraspi-education/releases) bila tersedia. Dari terminal di desktop X11 jalankan perintah berikut di folder unduhan. Gunakan hak administrator hanya untuk memasang paket.

```sh
doas apk add libx11 cairo font-dejavu
mkdir -p "$HOME/ruztpi-education"
tar xzf ruztpi-education-armv6-musl.tar.gz -C "$HOME/ruztpi-education"
"$HOME/ruztpi-education/ruztpi-education"
```

Untuk memeriksa integritas unduhan, simpan juga SHA256SUMS dan ruztpi-education.png di folder yang sama dan jalankan `sha256sum -c SHA256SUMS`.

## Kompilasi dari sumber

```sh
doas apk add git build-base pkgconf libx11-dev cairo-dev font-dejavu
git clone https://github.com/dev-sutriadi/oldraspi-education.git
cd oldraspi-education
make
./ruztpi-education
```

Pada Debian gunakan `build-essential pkg-config libx11-dev libcairo2-dev fonts-dejavu-core`. Kompilasi lokal mengikuti arsitektur sistem. Jalankan `make test` untuk menguji mesin latihan, navigasi, simpan dan muat riwayat serta gambar pratinjau tanpa X server. Uji interaksi X11 di komputer pengembang dengan Xvfb dan xdotool menggunakan `timeout 30s xvfb-run -a -s "-screen 0 800x600x16" sh tests/x11.sh`.

## Menggunakan launcher

- Klik dua kali atau pilih dengan panah lalu tekan Enter. Angka membuka aplikasi berdasarkan urutan daftar yang terlihat.
- Tab berpindah filter atau topik. F menandai favorit. Esc kembali, F1 bantuan, F5 mengulang latihan dan Ctrl+Q keluar.
- Kuis berisi 10 soal. Pilih jawaban dengan angka 1–4 lalu Enter untuk melanjutkan. Setiap jawaban benar bernilai 10 poin.
- Pada Logika, susun maksimal 40 langkah dengan panah. Backspace menghapus langkah terakhir. Enter menjalankan urutan dari awal. Berhenti tepat di bintang untuk meraih 100 poin.
- Pindah topik atau kembali ke daftar mengakhiri sesi aktif. Skor terbaik, favorit dan urutan terakhir dibuka disimpan di `$XDG_CONFIG_HOME/ruztpi-education/riwayat`, biasanya `~/.config/ruztpi-education/riwayat`. Jika direktori tidak dapat ditulis, aplikasi tetap bekerja dalam sesi tersebut.

```sh
./ruztpi-education --list
./ruztpi-education --app logika
./ruztpi-education --preview contoh.png bumi
```

## Batas dan pengujian perangkat

Antarmuka C11, Xlib dan Cairo memakai satu jendela tetap 760 × 510 untuk layar 800 × 600 atau lebih besar. Buffer kerja 16-bit RGB565 berukuran 775.200 byte. RAM proses juga mencakup kode, pustaka, font dan memori lain. Ikon dan diagram bendera digambar langsung. PNG hanya dipakai sebagai ekspor pratinjau. Program menunggu peristiwa X11 saat diam. Target RAM perangkat 256 MB masih memerlukan pengukuran di Raspberry Pi asli.

Jalankan `pidof ruztpi-education` lalu `grep -E 'VmRSS|VmHWM' /proc/PID/status` dengan PID yang diperoleh. Catat RSS awal, puncak setelah membuka semua aplikasi, CPU saat diam dengan `top`, dan respons saat memberi 40 perintah robot.

## Pengembangan dan rilis

Katalog di `core.c` mengatur nama, kategori dan topik. Kuis berbagi mesin di `modules/quiz.c`. Lintasan di `modules/logic.c`. Antarmuka dan area klik berada di `draw.c`. Dengan setiap penambahan fitur, naikkan VERSION dan perbarui docs/rilis.md. Workflow di main menguji X11 lalu mengompilasi Alpine ARMv6 di bawah QEMU untuk versi baru. Paket, pratinjau dan checksum dipasang langsung di GitHub Releases dan diunduh ulang untuk verifikasi. Workflow tidak mengunggah artefak Actions.
