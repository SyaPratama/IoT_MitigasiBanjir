# IoT Mitigasi Banjir

Kerangka firmware untuk sistem pemantauan banjir berbasis Wemos D1 Mini atau
ESP32 DevKit, dengan rancangan dukungan sensor OH49E, BMP280, dan radio
SX1278/RA-02. Proyek ini juga menyertakan kerangka simulasi Wokwi.

> **Status saat ini: template, belum menjadi firmware fungsional.** File
> implementasi `.cpp` dan `.c` berisi fungsi kosong atau nilai balik default.
> Pembacaan sensor, komunikasi LoRa, grafik chip, dan model chip Wokwi belum
> diimplementasikan. Build yang berhasil hanya memastikan kerangka dapat
> dikompilasi.

## Isi proyek

| Komponen | Lokasi | Peran |
| --- | --- | --- |
| Interface aplikasi | `include/app/TelemetryApp.h` | Deklarasi aplikasi firmware |
| Konfigurasi pin | `include/board/BoardConfig.h` | Pin Wemos D1 Mini dan ESP32 DevKit serta alamat I2C/frekuensi LoRa |
| Entry point firmware fisik | `src/main.cpp` | Fungsi Arduino `setup()` dan `loop()` |
| Aplikasi bersama | `src/app/TelemetryApp.cpp` | Kerangka koordinasi sensor dan radio |
| Entry point Wokwi | `src/wokwi/main.cpp` | Firmware khusus environment simulasi |
| Driver sensor OH49E | `lib/OH49E/src/` | Interface dan stub sensor Hall |
| Driver BMP280 | `lib/BMP280Sensor/src/` | Interface dan stub sensor tekanan/suhu |
| Adapter LoRa | `lib/LoRaLink/src/` | Interface dan stub radio SX1278 |
| Konfigurasi build | `platformio.ini` | Environment PlatformIO untuk board fisik dan Wokwi |
| Diagram Wokwi | `diagram.json`, `wokwi.toml` | Rangkaian dan registrasi custom chip lokal |
| Source custom chip | `chips/*.c` | Stub model chip Wemos, OH49E, dan BMP280 |

## Target build

Pasang PlatformIO Core atau gunakan terminal PlatformIO di VS Code. Perintah
berikut dijalankan dari root proyek:

```sh
pio run -e d1_mini
pio run -e esp32_dev
pio run -e wokwi_esp32
```

| Environment | Target | Source yang dibangun |
| --- | --- | --- |
| `d1_mini` | Wemos D1 Mini / ESP8266 | `src/main.cpp`, `src/app/TelemetryApp.cpp`, dan library di `lib/` |
| `esp32_dev` | ESP32 DevKit | Aplikasi dan library yang sama dengan target fisik Wemos |
| `wokwi_esp32` | ESP32 DevKit virtual | `src/wokwi/main.cpp` saja |

PlatformIO mengambil dependency yang didaftarkan pada `platformio.ini`:

- Adafruit BMP280 Library
- Adafruit Unified Sensor
- Sandeep Mistry LoRa

### Build custom chip Wokwi

Custom chip lokal dibangun menjadi WebAssembly:

```sh
make chips
```

Perintah ini membutuhkan `clang` dan `wasm-ld`. Jalankan ulang setelah source
di `chips/` berubah.

## Menjalankan simulasi Wokwi

1. Build firmware simulasi: `pio run -e wokwi_esp32`.
2. Buka proyek ini di VS Code dengan ekstensi Wokwi.
3. Jalankan **Wokwi: Start Simulator** dari Command Palette.
4. Jika mengubah source custom chip, jalankan `make chips`, lalu restart
   simulator.

Diagram menggunakan ESP32 DevKit sebagai host karena Wokwi tidak menjalankan
firmware ESP8266. Chip Wemos D1 Mini di diagram merupakan custom chip visual,
bukan mikrokontroler yang dapat menjalankan firmware. Custom chip saat ini
hanya kerangka kosong, jadi gambar, output analog OH49E, dan komunikasi I2C
BMP280 belum aktif.

Custom chip lokal dimuat oleh ekstensi Wokwi for VS Code melalui entri
`[chip.<nama>]` di `wokwi.toml`. Diagram di Wokwi.com pada browser tidak
otomatis memakai file custom chip lokal proyek ini.

## Rancangan wiring

Pemetaan berikut ada di `include/board/BoardConfig.h` dan merupakan rancangan
pin, bukan bukti rangkaian telah diuji pada perangkat fisik.

| Sinyal | Wemos D1 Mini | ESP32 DevKit |
| --- | --- | --- |
| OH49E OUT | A0 | GPIO34 |
| BMP280 SDA | D2 | GPIO21 |
| BMP280 SCL | D1 | GPIO22 |
| LoRa SCK | D5 | GPIO18 |
| LoRa MISO | D6 | GPIO19 |
| LoRa MOSI | D7 | GPIO23 |
| LoRa CS | D8 | GPIO5 |
| LoRa RESET | D0 | GPIO14 |
| LoRa DIO0 | Tidak digunakan pada stub | Tidak digunakan pada stub |

Rancangan BMP280 memakai alamat I2C `0x76`, dengan CSB ke 3V3 dan SDO ke GND.
Hubungkan catu daya dan ground sensor sesuai spesifikasi modul yang digunakan.

Frekuensi LoRa `433 MHz` di `BoardConfig.h` hanya nilai konfigurasi awal.
Pastikan band modul SX1278/RA-02 dan aturan frekuensi radio setempat sebelum
perangkat digunakan untuk transmisi.

## Memahami status template

- Fungsi `TelemetryApp::begin()` dan `TelemetryApp::loop()` belum berisi alur
  aplikasi.
- Driver OH49E dan BMP280 mengembalikan nilai placeholder.
- Operasi `LoRaLink` belum menginisialisasi, mengirim, atau menerima paket.
- `src/wokwi/main.cpp` dan `chips/*.c` tidak menggambar atau memodelkan
  komponen.
- Header berisi interface dan deklarasi yang menjadi titik awal implementasi.

Implementasi selanjutnya dapat ditambahkan tanpa menggabungkan firmware target
fisik dengan entry point khusus Wokwi.
