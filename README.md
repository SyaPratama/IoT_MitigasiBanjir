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

## Instalasi di Windows, Linux, dan macOS

### Persiapan umum

1. Pasang [Git](https://git-scm.com/downloads) dan
   [Visual Studio Code](https://code.visualstudio.com/download).
2. Dari halaman **Extensions** di VS Code, pasang:
   - [PlatformIO IDE](https://marketplace.visualstudio.com/items?itemName=platformio.platformio-ide)
   - [Wokwi Simulator](https://marketplace.visualstudio.com/items?itemName=wokwi.wokwi-vscode)
3. Clone dan buka proyek:

   ```sh
   git clone https://github.com/SyaPratama/IoT_MitigasiBanjir.git
   cd IoT_MitigasiBanjir
   code .
   ```

4. Tunggu PlatformIO menginisialisasi proyek. Saat build pertama, PlatformIO
   mengunduh platform, toolchain board, dan library yang terdaftar di
   `platformio.ini`.
5. Untuk memakai simulator Wokwi, aktifkan lisensi melalui Command Palette
   (`Ctrl+Shift+P` pada Windows/Linux atau `Cmd+Shift+P` pada macOS), lalu
   jalankan **Wokwi: Request a New License** dan ikuti instruksi di browser.
   Ketersediaan lisensi mengikuti ketentuan Wokwi.

PlatformIO IDE menyediakan workflow build dari dalam VS Code. Jika memilih
PlatformIO Core CLI mandiri, pasang Python 3 lalu gunakan perintah sesuai OS:

```powershell
# Windows PowerShell
py -m pip install --upgrade platformio
```

```sh
# Linux atau macOS
python3 -m pip install --upgrade platformio
```

Buka terminal baru dan pastikan `pio --version` berhasil. Jika Linux menolak
instalasi pip global karena dikelola distro, gunakan PlatformIO IDE atau buat
virtual environment Python untuk PlatformIO.

### Windows

Langkah persiapan umum di atas cukup untuk build firmware dan menjalankan
simulator dengan custom chip yang sudah tersedia. Perintah `git clone` dan
`code .` dapat dijalankan dari PowerShell.

Untuk mengubah source custom chip dan membangun ulang file `.wasm`, pasang
[MSYS2](https://www.msys2.org/). Buka terminal **MSYS2 UCRT64**, lalu jalankan:

```sh
pacman -Syu
pacman -S --needed make mingw-w64-ucrt-x86_64-clang mingw-w64-ucrt-x86_64-lld
```

Tutup dan buka kembali terminal UCRT64 setelah pembaruan MSYS2, lalu jalankan
`make chips` dari direktori proyek.

### Linux

Pasang Git dan VS Code menggunakan package manager distro atau instruksi resmi,
kemudian ikuti persiapan umum. Pada Debian/Ubuntu, toolchain custom chip opsional
dapat dipasang dengan:

```sh
sudo apt update
sudo apt install git make clang lld
```

Pada Fedora, gunakan `sudo dnf install git make clang lld`. Distro lain dapat
menggunakan package manager masing-masing untuk memasang Git, Make, Clang, dan
LLD. Setelah itu, jalankan `make chips` dari root proyek bila perlu membangun
ulang custom chip.

### macOS

Pasang Git dan VS Code dari situs resminya. Jika Git atau tool command-line
belum tersedia, pasang Xcode Command Line Tools:

```sh
xcode-select --install
```

Untuk membangun ulang custom chip, pasang [Homebrew](https://brew.sh/) dan
toolchain berikut:

```sh
brew install llvm lld make
export PATH="$(brew --prefix llvm)/bin:$(brew --prefix lld)/bin:$PATH"
```

Jalankan `make chips` dari root proyek. Jika `clang`, `wasm-ld`, atau `make`
tidak ditemukan, pastikan direktori bin Homebrew tersebut ada di `PATH`.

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

File WebAssembly custom chip sudah disertakan di repository, jadi instalasi
normal tidak membutuhkan Clang, LLD, atau Make. Toolchain tersebut hanya
diperlukan jika source custom chip diubah. Untuk membangun ulang:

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
