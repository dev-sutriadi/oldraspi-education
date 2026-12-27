Launcher klasik dengan lima aplikasi dan 15 topik luring. Gunakan paket ARMv6 musl pada Alpine Linux armhf dengan desktop X11.

```sh
doas apk add libx11 cairo font-dejavu
mkdir -p "$HOME/ruztpi-education"
tar xzf ruztpi-education-armv6-musl.tar.gz -C "$HOME/ruztpi-education"
"$HOME/ruztpi-education/ruztpi-education"
```

Uji otomatis menggunakan emulasi ARM dan X11 virtual. Kinerja Raspberry Pi dengan RAM 256 MB masih perlu diukur di perangkat fisik.
