# Ruztpi Education

Pusat belajar klasik untuk Raspberry Pi ARMv6 dan Linux X11. Satu peluncur menampilkan lima aplikasi, masing-masing berisi tiga topik. Semua latihan dapat dipakai luring. Lihat [rancangan dan pengelompokan](docs/rancangan.md).

| Nomor | Aplikasi | Topik |
| --- | --- | --- |
| 1 | Matematika | Operasi hitung, pecahan senilai, persen |
| 2 | Bahasa | Inggris–Indonesia, Indonesia–Inggris, susun kata |
| 3 | Geografi | Bendera, ibu kota, negara |
| 4 | Sains | Unsur kimia, tata surya, satuan fisika |
| 5 | Logika | Tiga lintasan robot dengan rintangan |

## Tabel periodik, galeri dan kredit

Di **Sains → Unsur kimia**, pilih **Tabel periodik (T)**. Klik sekali pada salah satu dari 118 unsur atau pilih dengan panah dan tekan Enter. Halaman detail menampilkan ilustrasi, sifat unsur, skema kulit elektron dan fakta singkat. Klik kartu di galeri untuk membuka detail yang sama. Esc mengembalikan tampilan asal. Lihat [panduan dan sumber data](docs/kimia.md).

Buka **Sains → Unsur kimia → Galeri (M)**. Gunakan ← dan → untuk melihat 118 unsur pada 10 halaman. Tekan 2 untuk tiga diagram molekul atau 1 untuk unsur. Esc melanjutkan kuis yang sama. F2 menampilkan kredit.

Klik kotak warna atau nama pada **legenda** untuk melihat alasan pengelompokan. Pilih simbol anggota untuk membandingkan diagram atom dan elektron terluar. Tekan **J** dari tabel atau detail unsur untuk membuka kelompok yang sedang dipilih. [Contoh latihan logam alkali](docs/kimia.md#legenda-interaktif).

Sebanyak 111 ilustrasi berasal dari Kalzium. Tujuh lainnya digambar langsung. Lihat [sumber dan cara memeriksa aset](docs/aset-kde.md). Simpan direktori assets di sebelah program jika memakai arsip rilis. Paket apk memasangnya otomatis.

## Memasang dari apkrepo

Di Alpine Linux 3.25 armhf dengan [repositori Ruztpi](https://github.com/dev-sutriadi/apkrepo#memakai-repo-ini-di-raspberry-pi) dan kunci publik yang sudah terpasang, jalankan perintah berikut. Buka Ruztpi Education dari menu Pendidikan atau jalankan perintah terakhir dari terminal X11.

```sh
sudo apk update
sudo apk add ruztpi-education
ruztpi-education
```

Paket memasang satu program di `/usr/bin/ruztpi-education`, satu entri desktop dan ikon untuk rdesk serta X11. Latihan mengetik tetap tersedia terpisah di [rtype](https://github.com/dev-sutriadi/oldraspi-rtype).

## Menjalankan arsip rilis di Alpine armhf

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

### Urutan penerbitan

1. Terbitkan tag dan GitHub Release melalui Actions. Pastikan unduhan lulus verifikasi SHA256.
2. Setelah rilis berhasil, perbarui [APKBUILD di branch repo](https://github.com/dev-sutriadi/apkrepo/tree/repo/main/ruztpi-education) dengan versi, commit tepat dari tag dan SHA512 sumber. Gunakan pkgrel 0 untuk versi baru. Naikkan pkgrel untuk revisi pengemasan versi yang sama.
3. Push resep ke branch repo di apkrepo agar workflow membangun ulang untuk Alpine 3.25 armhf, menandatangani dan menerbitkan ke Pages. Kunci privat tetap di apkrepo.
4. Unduh indeks dan APK dari situs publik. Periksa tanda tangan keduanya, kecocokan versi dan arsitektur serta isi paket. Catat hasilnya di inventaris desktop. Uji fisik Raspberry Pi dilakukan terpisah.
