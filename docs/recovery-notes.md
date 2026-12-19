# Catatan pemulihan proyek AquaFeed

Proyek ini dikerjakan oleh dua anggota tim pada Juni 2025 dengan nama sketch IWAKPEYEK. AquaFeed adalah nama proyek untuk publikasi portofolio. Folder sumber menyimpan 12 video dan enam berkas audio. Dokumentasi serta firmware dipulihkan melalui pembacaan rekaman layar, pengamatan demonstrasi fisik, dan pemeriksaan cache Arduino yang ditemukan di perangkat.

## Kode yang ditemukan

| Berkas | Asal | Status |
| --- | --- | --- |
| `firmware/IWAKPEYEK/IWAKPEYEK.ino` | Rekaman Arduino IDE, baris 1–164 | Seluruh logika program utama terbaca dan cocok dengan cache kompilasi |
| `firmware/IWAKPEYEK_cached/IWAKPEYEK_cached.ino` | `IWAKPEYEK.ino.cpp` dari cache build Arduino | Versi sumber kompilasi yang masih tersimpan di komputer |
| `firmware/setting_rtc/setting_rtc.ino` | Cache build `setting_rtc.ino.cpp` | Sketch pengaturan waktu RTC yang dipulihkan dan disesuaikan agar dapat digunakan ulang |
| `docs/archive/setting_rtc.ino` | File asli `D:\Download\setting_rtc\setting_rtc.ino` | Salinan arsip utilitas RTC dari 11 Juni 2025, menggunakan waktu lama |
| `secrets.example.h` | Konfigurasi contoh baru | Isi dengan kredensial pribadi sebelum kompilasi |

Rekaman memperlihatkan program dari awal sampai penutup fungsi `beriMakanOtomatis`. Versi cache memiliki lima perintah `Serial.print`/`Serial.println` tambahan pada awal `loop()` untuk menampilkan jam, menit, dan detik, termasuk kedua pemisah titik dua. Komentar lama pada cache menyebut 400 langkah, tetapi instruksi aktual kedua versi memanggil `myStepper.step(220)`.

Lokasi sketch yang disebut cache adalah `D:\Download\IWAKPEYEK\IWAKPEYEK.ino`. File tersebut masih ada tetapi diperbarui pada 24 November 2025 dan sekarang berisi contoh PWM untuk servo dengan dua definisi `setup()` dan `loop()`. Folder tersebut juga berisi peta RoboMind dari Agustus 2025. Keduanya berbeda dari sistem feeder ESP32 pada rekaman Juni 2025, sehingga firmware feeder diperoleh dari rekaman dan cache kompilasi. Sumber RTC asli di `D:\Download\setting_rtc\setting_rtc.ino` masih cocok dengan cache tanggal proyek.

Sketch RTC lama menggunakan waktu tetap 2025-06-11 23:53:20. Untuk penggunaan kembali, versi di repository mengatur waktu berdasarkan tanggal dan waktu kompilasi serta memeriksa apakah modul RTC terdeteksi. Pastikan jam komputer sesuai waktu lokal. Upload sketch pengaturan RTC sekali, lalu upload program utama.

Kredensial Wi-Fi, bot token dan chat ID yang terlihat dalam rekaman sengaja diganti dengan konfigurasi contoh. Ganti/revoke token bot lama apabila masih aktif dan gunakan `secrets.h` yang hanya tersimpan lokal. Rekaman layar kode asli mengandung informasi pribadi dan sebaiknya disimpan sebagai arsip pribadi.

## Bukti dari video

Waktu berikut merupakan posisi perkiraan dalam video dan bukan jam pada RTC.

| Sumber asli | Durasi | Informasi yang diperoleh |
| --- | --- | --- |
| `IWAKPEYEK _ Arduino IDE 2.3.6 2025-06-12 11-19-15.mp4` | 02:32 | 00:00–00:40 library, board, pin, jadwal dan limit; 00:48–01:20 setup dan loop; 01:28–01:48 handler command; 01:48–02:31 fungsi motor dan jadwal otomatis |
| `IMG_1386.MOV` | 00:42 | Prototipe berisi pakan, pemberian pakan manual dengan Telegram dan status; sekitar 00:16 terlihat pellet jatuh |
| `IMG_1387.MOV` | 00:23 | Demonstrasi porsi-porsi terakhir, isi kompartemen berkurang |
| `IMG_1388.MOV` | 00:11 | Kompartemen kosong dan pesan stok habis |
| `IMG_1392.MOV` | 00:34 | Prototipe bersama layar Telegram yang menampilkan jadwal makan |
| `IMG_1394.MOV` | 00:21 | Detail ESP32, modul RTC, driver ULN2003, perfboard, print 3D dan dispenser |
| `Sr hp/Feed+status.mp4` | 00:42 | `/start`, dua `/feed`, `/status` menghasilkan 2 dari 9 |
| `Sr hp/Feed ke 9&10.mp4` | 01:04 | Pakan ke-9, peringatan isi ulang, permintaan ke-10 ditolak |
| `Sr hp/Reset.mp4` | 00:29 | `/reset` mengembalikan counter menjadi 0 dari 9 |
| `Sr hp/Aktif mati jadwal.mp4` | 00:21 | Konfirmasi jadwal otomatis dinonaktifkan dan diaktifkan kembali |
| `Sr hp/Jadwal.mp4` | 01:48 | Daftar jam 8:00, 14:00 dan 0:05. Pada 01:47 terlihat "Makan ke-1" dan pemberian pakan otomatis jam 0:5 berhasil |
| `video demo mikon.mp4` | 02:10 | Video kompilasi demonstrasi antara tampilan Telegram dan perangkat fisik |

Rekaman ponsel menampilkan beberapa notifikasi stok habis yang berulang setelah pakan ke-9 dan dua balasan status setelah reset. Kode yang dipulihkan memanggil satu notifikasi stok habis saat batas tercapai dan satu ketika permintaan berikutnya ditolak. Penyebab pengulangan pesan dalam demo belum terverifikasi.

## Informasi dari narasi audio

Lima file narasi AAC juga diproses dengan Whisper multibahasa secara lokal. Berikut ringkasan informasi yang dapat dicocokkan dengan kode dan video. Hasil pengenalan ucapan otomatis memiliki beberapa kesalahan kata, sehingga ringkasan menggunakan konteks yang terverifikasi.

| Sumber audio | Isi pokok |
| --- | --- |
| `voice program.aac` | ESP32 terhubung ke jaringan dan Telegram, RTC membaca waktu, jadwal diatur sebagai contoh, batas sembilan kali untuk membatasi pemberian pakan, `setup()` menginisialisasi koneksi dan perangkat, `loop()` membaca waktu dan pesan Telegram, `kasihMakan()` memutar motor 220 langkah dan mengirim notifikasi, serta `beriMakanOtomatis()` memeriksa limit sebelum bekerja. |
| `feed status.aac` | `/start` menampilkan seluruh perintah, `/feed` memberi pakan manual, `/status` mengecek jumlah pemberian pakan. |
| `feed 9 sampai reset.aac` | Setelah sembilan kali, bot memperingatkan bahwa makanan perlu diisi ulang. Perintah feed selanjutnya tidak menggerakkan alat, dan `/reset` digunakan untuk mengatur ulang counter. |
| `aktif mati jadwal.aac` | Jadwal aktif secara default dan bisa dinonaktifkan atau diaktifkan kembali melalui perintah Telegram. |
| `jadwal otomatis.aac` | Bot menampilkan jadwal yang sudah diatur, dan pakan diberikan otomatis sesuai waktu. |

File `FRAD - First Date.mp3` merupakan berkas musik pendamping dalam folder audio.

## Sumber gambar

| Asset | Sumber | Posisi |
| --- | --- | --- |
| `prototype.jpg` | `IMG_1386.MOV` | 00:07 |
| `manual-feeding.gif` | `IMG_1386.MOV` | 00:11–00:20 |
| `electronics.jpg` | `IMG_1394.MOV` | 00:03 |
| `3d-printed-dispenser.jpg` | `IMG_1394.MOV` | 00:15 |
| `demo.jpg` | `video demo mikon.mp4` | 00:40 |
| `telegram-feed-status.jpg` | `Sr hp/Feed+status.mp4` | 00:39 |
| `telegram-stock-limit.jpg` | `Sr hp/Feed ke 9&10.mp4` | 01:00 |
| `telegram-reset.jpg` | `Sr hp/Reset.mp4` | 00:27 |
| `telegram-schedule-toggle.jpg` | `Sr hp/Aktif mati jadwal.mp4` | 00:20 |
| `telegram-schedule.jpg` | `Sr hp/Jadwal.mp4` | 01:47 |

Foto asli diputar, dipotong dan sedikit disesuaikan pencahayaannya agar mudah dilihat di README. GIF berasal dari rekaman gerakan dispenser saat pengujian.

## Informasi yang belum dapat dikonfirmasi

- Nama dan pembagian pekerjaan masing-masing anggota tim.
- Ukuran mekanisme, material filamen, pengaturan cetak 3D, file CAD/STL serta skematik rangkaian asli.
- Rating tegangan komponen dan jalur catu daya secara terperinci.
- Transkrip verbatim narasi. Pengenalan ucapan otomatis lokal menghasilkan sejumlah kata yang keliru, tetapi isi teknis utama dapat dicocokkan dengan kode dan rekaman demo, sebagaimana dirangkum di atas.
- Pengujian ulang firmware pada perangkat fisik dan proses linking/upload penuh. Cache lama menyimpan hasil build ESP32 termasuk ELF/BIN. Ketiga sketch yang dipulihkan berhasil dikompilasi menjadi object file dengan compiler Xtensa ESP32 14.2.0, ESP32 core 3.2.0, library yang tersedia, dan konfigurasi contoh. Hasil uji ini memverifikasi kompilasi sumber, sedangkan linking firmware lengkap dan pengujian perangkat belum dilakukan.

## Publikasi GitHub

Nama repository `AquaFeed-IoT-Based-Automatic-Fish-Feeder`.

Deskripsi singkat untuk portofolio:

> Sistem pemberi pakan ikan otomatis berbasis ESP32 dan IoT dengan kendali jarak jauh melalui Telegram, penjadwalan RTC DS3231, dispenser cetak 3D yang digerakkan motor stepper, serta pemantauan jumlah pemberian pakan.

Topik repository yang relevan: `esp32`, `arduino`, `iot`, `telegram-bot`, `fish-feeder`, `ds3231`, `stepper-motor`, `3d-printing`.

Tambahkan nama kedua anggota tim ke bagian Kredit dan tentukan lisensi bersama sebelum mempublikasikan proyek. Isi folder `IWAKPEYEK-portfolio` telah disusun untuk menjadi root repository GitHub.
