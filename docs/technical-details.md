# Dokumentasi Teknis AquaFeed

## Konfigurasi Firmware

| Parameter | Nilai yang dipulihkan | Keterangan |
| --- | --- | --- |
| Board mikrokontroler | DOIT ESP32 DEVKIT V1 | Board yang terlihat pada Arduino IDE 2.3.6 |
| Baud rate serial | 115200 | Keluaran informasi diagnostik |
| `stepsPerRevolution` | 2048 | Konfigurasi motor stepper |
| `myStepper.setSpeed()` | 15 rpm | Kecepatan motor yang dikonfigurasi |
| `myStepper.step()` | 220 | Langkah motor per pemberian pakan (sekitar 38,7° secara nominal berdasarkan 2048 langkah per putaran) |
| `maksimalMakan` | 9 | Batas jumlah pemberian pakan per siklus pengisian ulang |
| `jadwalJam` | `{8, 14, 0}` | Jam yang dijadwalkan |
| `jadwalMenit` | `{0, 0, 5}` | Menit yang dijadwalkan |
| `aktifJadwalOtomatis` | `true` | Jadwal aktif saat perangkat dinyalakan |
| Polling Telegram | `millis() - lastCheck > 1000` | Interval pengecekan pesan dalam milidetik |

## Pemetaan GPIO

Pemetaan sinyal berikut diambil langsung dari sketch, termasuk konfigurasi khusus pin I2C.

| ESP32 | Tujuan koneksi | Referensi dalam firmware |
| --- | --- | --- |
| GPIO 12 | ULN2003 IN1 | `#define IN1 12` |
| GPIO 14 | ULN2003 IN2 | `#define IN2 14` |
| GPIO 27 | ULN2003 IN3 | `#define IN3 27` |
| GPIO 26 | ULN2003 IN4 | `#define IN4 26` |
| GPIO 22 | DS3231 SDA | Parameter pertama `Wire.begin(22, 21)` |
| GPIO 21 | DS3231 SCL | Parameter kedua `Wire.begin(22, 21)` |

Konstruktor Stepper menggunakan urutan IN1, IN3, IN2, IN4. Motor 28BYJ-48 dihubungkan ke konektor motor pada driver ULN2003. Rekaman memperlihatkan power bank USB, kabel USB, dan modul yang dirakit menggunakan PCB berlubang. Jalur catu daya dan spesifikasi tegangan perlu diperiksa pada modul fisik sebelum merakit ulang perangkat. Seluruh modul yang terhubung memerlukan catu daya yang sesuai dan referensi ground yang sama.

## Alur Kerja Sistem

```mermaid
flowchart TD
    Start[Inisialisasi Serial, motor stepper, Wi-Fi dan RTC] --> Time[Baca RTC]
    Time --> Schedule{Jadwal aktif dan waktu sesuai?}
    Schedule -->|Ya, jadwal belum diproses| Auto[Pemberian pakan otomatis]
    Schedule -->|Kondisi lainnya| Poll[Periksa pesan Telegram sekitar setiap detik]
    Auto --> Stock{Penghitung di bawah 9?}
    Stock -->|Ya| Motor[Putar motor stepper 220 langkah]
    Stock -->|Tidak| Empty[Kirim notifikasi batas stok]
    Motor --> Count[Tambah penghitung dan kirim notifikasi]
    Count --> Poll
    Empty --> Poll
    Poll --> Auth{Chat ID pengguna diizinkan?}
    Auth -->|Ya| Command[Proses perintah pakan, status, jadwal atau reset]
    Auth -->|Tidak| Deny[Tolak pesan dari pengguna tanpa izin]
    Command --> Time
    Deny --> Time
```

Perintah manual dan otomatis menggunakan fungsi pemberian pakan yang sama. Fungsi tersebut mengirimkan jumlah pemberian pakan setelah motor berputar serta notifikasi tambahan saat penghitung mencapai sembilan. Mode otomatis memeriksa apakah jadwal sudah diproses selama menit RTC masih sesuai dengan jadwal tersebut.

## Desain Mekanik

- Roda berbentuk lingkaran berwarna putih menampung porsi pelet dalam kompartemen yang tersusun secara melingkar.
- Poros di bagian tengah menghubungkan roda dengan motor stepper. Saat roda berputar, kompartemen mencapai bukaan pada dispenser sehingga pelet jatuh ke dalam wadah hijau di bawahnya.
- Rumah berbentuk persegi panjang dan dudukan bersudut hasil cetak 3D menopang dispenser pada tepi wadah.
- Prototipe didemonstrasikan menggunakan dua pelet pada banyak kompartemen dan penghitung dengan batas sembilan kali pemberian pakan per siklus pengisian ulang.

![Detail dispenser pakan hasil cetak 3D](../assets/3d-printed-dispenser.jpg)

Foto tersebut memperlihatkan geometri asli alat. Dimensi, jenis filamen, pengaturan pencetakan, serta berkas CAD dan STL asli belum dapat dipulihkan dari dokumentasi yang tersisa.

## Dependensi Perangkat Lunak

Cache kompilasi yang ditemukan mencatat ESP32 Arduino core versi **3.2.0** dan FQBN board `esp32:esp32:esp32doit-devkit-v1`.

| Library | Versi terpasang saat proses pemulihan |
| --- | --- |
| UniversalTelegramBot | 1.3.0 |
| ArduinoJson | 7.4.1 |
| RTClib | 2.1.4 |
| Stepper | 1.1.3 |
| Adafruit BusIO | 1.17.4 |

Library WiFi, WiFiClientSecure, dan Wire tersedia pada paket board ESP32. Versi library dalam tabel bersumber dari instalasi lokal saat proyek dipulihkan. Versi persis pada tanggal demonstrasi asli belum dapat dikonfirmasi.

## Perilaku dan Keterbatasan Prototipe

- Indikator stok didasarkan pada jumlah operasi pemberian pakan. Program yang dipulihkan tidak memuat sensor level pelet maupun sensor kemacetan dispenser.
- Penghitung dan status jadwal disimpan dalam RAM sehingga nilainya kembali ke kondisi awal ketika perangkat dinyalakan ulang. Perintah `/reset` mengatur penghitung menjadi nol, sedangkan posisi motor dan isi kompartemen fisik perlu diperiksa secara manual.
- Perangkat menunggu sambungan Wi-Fi saat pertama kali dijalankan. Kegagalan inisialisasi RTC menghentikan program dan dilaporkan melalui Serial Monitor.
- Sketch asli mengasumsikan RTC sudah diatur waktunya. Utilitas `setting_rtc` yang dipulihkan digunakan untuk inisialisasi waktu secara terpisah, kemudian program firmware utama perlu segera diunggah.
- Sketch menggunakan `client.setInsecure()` pada koneksi Telegram. Validasi sertifikat TLS yang tepat dan penyimpanan data stok secara persisten diperlukan untuk pengembangan menuju penggunaan yang lebih andal.
- Sketch hasil pemulihan mempertahankan perilaku dalam demonstrasi, termasuk mekanisme polling dan logika penjadwalan. Firmware bersumber dari rekaman lama dan cache kompilasi. Pengujian ulang prototipe fisik diperlukan sebelum mengoperasikannya tanpa pengawasan.
