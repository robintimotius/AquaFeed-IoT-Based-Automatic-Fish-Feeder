# AquaFeed — Pemberi Pakan Ikan Otomatis Berbasis IoT

AquaFeed adalah prototipe pemberi pakan ikan otomatis berbasis ESP32 yang mengintegrasikan kendali jarak jauh melalui Telegram, penjadwalan dengan RTC DS3231, serta dispenser putar hasil cetak 3D.

**Periode proyek:** Juni 2025 · **Tim:** 2 orang · **Platform:** ESP32 / Arduino

![Prototipe AquaFeed dengan kendali Telegram](assets/prototype.jpg)

## Gambaran Umum

Pemberian pakan ikan secara manual membutuhkan kehadiran pemilik secara rutin. AquaFeed dirancang untuk memudahkan pemberian pakan terjadwal dan memungkinkan pengguna memberi pakan dari jarak jauh saat berada di luar rumah.

Motor stepper memutar dispenser dengan kompartemen pakan yang telah disiapkan sehingga pelet jatuh ke dalam wadah dalam setiap operasi. ESP32 menerima perintah melalui Telegram dan membaca waktu RTC DS3231 untuk menjalankan jadwal.

Firmware mencatat hingga sembilan kali pemberian pakan dalam satu siklus pengisian ulang dan mengirimkan notifikasi ketika batas tersebut tercapai.

## Demonstrasi dan Hasil Pengujian

![Proses pemberian pakan secara manual pada prototipe](assets/manual-feeding.gif)

Pada demonstrasi perangkat fisik, perintah `/feed` melalui Telegram memicu dispenser untuk mengeluarkan pakan, menambah penghitung, dan mengirimkan konfirmasi.

| Skenario pengujian | Hasil pengamatan |
| --- | --- |
| Dua kali pemberian pakan manual, kemudian `/status` | Penghitung menampilkan 2 dari 9 |
| Permintaan pemberian pakan ke-9 dan ke-10 | Pemberian ke-9 berhasil, notifikasi stok habis muncul, dan permintaan ke-10 ditolak |
| Perintah `/reset` diikuti `/status` | Penghitung kembali menjadi 0 dari 9 |
| Penonaktifan dan pengaktifan jadwal | Bot mengonfirmasi kedua perubahan status jadwal |
| Pemberian pakan otomatis pukul 00.05 | Bot melaporkan jumlah pemberian pakan dan keberhasilan jadwal otomatis |

<p align="center">
  <img src="assets/telegram-feed-status.jpg" alt="Pesan Telegram untuk pemberian pakan manual dan status" width="23%">
  <img src="assets/telegram-stock-limit.jpg" alt="Batas stok setelah pemberian pakan ke-9" width="23%">
  <img src="assets/telegram-reset.jpg" alt="Demonstrasi pengaturan ulang penghitung" width="23%">
  <img src="assets/telegram-schedule.jpg" alt="Pemberian pakan otomatis pukul 00.05" width="23%">
</p>

[Foto demonstrasi lengkap](assets/demo.jpg) · [Tangkapan layar pengaturan jadwal](assets/telegram-schedule-toggle.jpg)

## Fitur Utama

- Pemberian pakan secara manual dari jarak jauh melalui Telegram menggunakan jaringan Wi-Fi.
- Tiga jadwal pemberian pakan harian menggunakan RTC DS3231.
- Pengaktifan dan penonaktifan jadwal otomatis melalui Telegram.
- Batas sembilan kali pemberian pakan, notifikasi pengisian ulang, dan pengaturan ulang penghitung.
- Validasi Chat ID untuk membatasi akses terhadap perintah kendali.
- Dispenser putar dan dudukan khusus hasil cetak 3D.

## Arsitektur Sistem

```mermaid
flowchart LR
    Phone[Pengguna Telegram] <-->|Perintah dan notifikasi| Bot[Telegram Bot API]
    Bot <-->|Wi-Fi| ESP[ESP32 DevKit V1]
    RTC[DS3231 RTC] -->|Data waktu melalui I2C| ESP
    ESP -->|Kendali GPIO| Driver[Driver ULN2003]
    Driver --> Motor[Motor stepper 28BYJ-48]
    Motor --> Wheel[Dispenser cetak 3D]
    Wheel --> Pellets[Pakan ikan]
```

## Komponen Perangkat Keras

| Komponen | Fungsi |
| --- | --- |
| DOIT ESP32 DEVKIT V1 | Mikrokontroler utama dan koneksi Wi-Fi |
| Modul RTC DS3231 | Menyediakan tanggal dan waktu untuk pemberian pakan otomatis |
| Motor stepper 28BYJ-48 | Memutar dispenser pakan |
| Driver ULN2003 | Mengendalikan empat input motor stepper |
| Dispenser dan dudukan cetak 3D | Menampung dan mengeluarkan pelet |
| PCB berlubang, kabel jumper, dan power bank USB | Perakitan dan sumber daya saat demonstrasi |

<table>
  <tr>
    <td width="50%"><img src="assets/3d-printed-dispenser.jpg" alt="Tampilan dekat dispenser putar hasil cetak 3D" width="100%"></td>
    <td width="50%"><img src="assets/electronics.jpg" alt="ESP32, RTC, dan driver motor stepper pada PCB berlubang" width="100%"></td>
  </tr>
  <tr>
    <td>Dispenser pakan hasil cetak 3D</td>
    <td>Mikrokontroler, RTC, dan driver motor</td>
  </tr>
</table>

Rincian koneksi GPIO, logika kerja, dan mekanisme alat tersedia dalam [dokumentasi teknis](docs/technical-details.md).

## Perintah Telegram

| Perintah | Fungsi |
| --- | --- |
| `/start` | Menampilkan daftar perintah yang tersedia |
| `/feed` | Mengeluarkan satu porsi pakan secara manual |
| `/status` | Menampilkan jumlah pemberian pakan dari batas sembilan kali |
| `/infojadwal` | Menampilkan jadwal pemberian pakan otomatis |
| `/matikanjadwal` | Menonaktifkan pemberian pakan otomatis |
| `/aktifkanjadwal` | Mengaktifkan pemberian pakan otomatis |
| `/reset` | Mengatur ulang penghitung menjadi nol setelah pengisian ulang |

Pada demonstrasi, jadwal yang digunakan adalah pukul 08.00, 14.00, dan 00.05. Jadwal dapat diubah melalui variabel `jadwalJam` dan `jadwalMenit` pada firmware.

## Instalasi dan Penggunaan

1. Instal Arduino IDE dan paket board ESP32, kemudian pilih **DOIT ESP32 DEVKIT V1**.
2. Instal library `UniversalTelegramBot`, `ArduinoJson`, `Stepper`, dan `RTClib` melalui Library Manager, termasuk dependensi Adafruit BusIO.
3. Rakit perangkat sesuai [pemetaan pin](docs/technical-details.md#pemetaan-gpio).
4. Buat bot Telegram menggunakan BotFather, lalu dapatkan token bot dan Chat ID pengguna yang diizinkan.
5. Salin [secrets.example.h](firmware/IWAKPEYEK/secrets.example.h) menjadi `secrets.h` pada folder yang sama. Masukkan SSID, kata sandi Wi-Fi, token bot, dan Chat ID milikmu.
6. Jika diperlukan, unggah [setting_rtc.ino](firmware/setting_rtc/setting_rtc.ino) sekali untuk mengatur waktu pada RTC. Periksa Serial Monitor dengan baud rate 115200.
7. Buka [IWAKPEYEK.ino](firmware/IWAKPEYEK/IWAKPEYEK.ino), lakukan verifikasi dan unggah ke ESP32. Setelah itu, buka percakapan pribadi dengan bot dan kirim `/start`.
8. Periksa posisi dispenser dengan kompartemen kosong, isi porsi pakan, lalu uji `/feed`, `/status`, dan jadwal yang telah ditetapkan.

## Keterbatasan Prototipe

Firmware menyimpan penghitung pemberian pakan dan status jadwal di RAM, memperkirakan stok berdasarkan jumlah operasi pemberian pakan, dan menggunakan `client.setInsecure()` pada koneksi Telegram. Rincian tersedia pada [dokumentasi teknis](docs/technical-details.md#perilaku-dan-keterbatasan-prototipe).

Prototipe fisik telah didemonstrasikan pada Juni 2025. Kode sumber firmware dalam repositori telah dikompilasi hingga tahap object file. Proses linking penuh, upload ulang, dan pengujian ulang pada perangkat fisik masih perlu diverifikasi.

## Struktur Repositori

```text
firmware/
  IWAKPEYEK/      Firmware utama dan konfigurasi contoh
  setting_rtc/    Utilitas pengaturan waktu RTC
assets/           Foto prototipe dan demonstrasi
docs/             Dokumentasi teknis
```

## Kredit

AquaFeed merupakan proyek mikrokontroler yang dikembangkan secara kolaboratif oleh dua anggota tim pada Juni 2025. Lingkup proyek mencakup integrasi perangkat keras, pemrograman ESP32 dan bot Telegram, mekanisme dispenser, serta demonstrasi sistem.
