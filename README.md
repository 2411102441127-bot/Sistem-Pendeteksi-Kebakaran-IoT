# Sistem-Pendeteksi-Kebakaran-IoT

Project UAS Internet of Things (IoT) dengan judul Sistem Pendeteksi Dini Kebakaran Rumah Berbasis IoT dengan Peringatan Alarm dan Notifikasi Telegram.

1. Deskripsi Project

Sistem Pendeteksi Dini Kebakaran Rumah Berbasis IoT merupakan sebuah prototipe yang dirancang untuk mendeteksi indikasi awal kebakaran menggunakan sensor infrared dan sensor MQ-2.

Sistem menggunakan NodeMCU ESP8266 sebagai mikrokontroler utama untuk membaca data sensor dan mengirimkan informasi melalui koneksi internet.

Ketika sensor mendeteksi kondisi yang berpotensi membahayakan, sistem akan mengaktifkan buzzer sebagai alarm peringatan, memperbarui informasi pada Dashboard Web, serta mengirimkan notifikasi melalui Telegram.

2. Tujuan Project

- Membuat prototipe pendeteksi dini indikasi kebakaran berbasis IoT.
- Mendeteksi indikasi api menggunakan sensor infrared.
- Mendeteksi gas atau asap menggunakan sensor MQ-2.
- Memberikan peringatan melalui buzzer.
- Menampilkan kondisi sensor melalui Dashboard Web.
- Mengirimkan notifikasi peringatan melalui Telegram.

3. Komponen Hardware

Komponen hardware yang digunakan dalam project ini adalah:

1. NodeMCU ESP8266
   Sebagai mikrokontroler utama yang mengolah data sensor dan menghubungkan sistem ke internet.

2. Sensor Infrared
   Digunakan untuk mendeteksi indikasi api.

3. Sensor MQ-2
   Digunakan untuk mendeteksi gas atau asap melalui keluaran digital (DO).

4. Buzzer
   Digunakan sebagai alarm peringatan ketika terdeteksi kondisi yang memenuhi kriteria bahaya.

5. Breadboard
   Digunakan sebagai tempat merangkai komponen elektronik.

6. Kabel Jumper
   Digunakan untuk menghubungkan setiap komponen.

7. Resistor
   Digunakan untuk mendukung rangkaian elektronik dan menyesuaikan tegangan sinyal sesuai kebutuhan.

4. Software dan Teknologi

- Arduino IDE
- HTML
- CSS
- JavaScript
- Firebase
- Telegram Bot
- GitHub

5. Fitur Sistem

1. Deteksi Api
   Menggunakan sensor infrared untuk mendeteksi indikasi api.

2. Deteksi Gas dan Asap
   Menggunakan sensor MQ-2 dengan keluaran digital (DO).

3. Alarm Buzzer
   Buzzer berbunyi ketika sistem mendeteksi kondisi yang memenuhi kriteria peringatan.

4. Dashboard Web
   Menampilkan informasi dan perubahan status sensor secara langsung.

5. Notifikasi Telegram
   Mengirimkan pesan peringatan kepada pengguna ketika terdeteksi indikasi bahaya.

6. Cara Kerja Sistem

1. Sensor infrared dan MQ-2 membaca kondisi lingkungan.
2. NodeMCU ESP8266 menerima dan mengolah keluaran sensor.
3. Ketika terdeteksi kondisi yang memenuhi kriteria peringatan, buzzer akan berbunyi.
4. Informasi sensor dikirimkan ke Firebase.
5. Dashboard Web menampilkan perubahan status sensor.
6. Telegram mengirimkan notifikasi peringatan kepada pengguna.

7. Struktur Repository

Sistem-Pendeteksi-Kebakaran-IoT/
│
├── Fire_detection.ino
├── index.html
├── style.css
├── script.js
└── README.md

8. Cara Menjalankan Project

A. Menjalankan Hardware

1. Siapkan NodeMCU ESP8266 dan seluruh komponen.
2. Hubungkan sensor infrared, MQ-2, dan buzzer sesuai rangkaian.
3. Buka file "Fire_detection.ino" menggunakan Arduino IDE.
4. Sesuaikan konfigurasi Wi-Fi, Firebase, dan Telegram Bot.
5. Hubungkan NodeMCU ke komputer.
6. Pilih board dan port yang sesuai.
7. Upload program ke NodeMCU ESP8266.

B. Menjalankan Dashboard Web

1. Buka folder project menggunakan Visual Studio Code.
2. Pastikan file "index.html", "style.css", dan "script.js" berada dalam satu folder.
3. Sesuaikan konfigurasi Firebase pada file yang digunakan.
4. Jalankan file "index.html" menggunakan browser.
5. Pastikan koneksi internet tersedia agar dashboard dapat menerima pembaruan data.

9. Hasil yang Diharapkan

Sistem dapat mendeteksi indikasi api melalui sensor infrared dan mendeteksi gas atau asap melalui sensor MQ-2. Ketika kondisi memenuhi kriteria peringatan, buzzer akan berbunyi, Dashboard Web menampilkan perubahan status sensor, dan Telegram mengirimkan notifikasi kepada pengguna.

10. Catatan Keamanan

- Pastikan seluruh rangkaian terhubung dengan benar sebelum digunakan.
- Perhatikan batas tegangan GPIO NodeMCU ESP8266.
- Jangan mengunggah password Wi-Fi, token Telegram, atau kredensial rahasia Firebase ke repository publik.
- Prototipe ini merupakan alat demonstrasi dan bukan pengganti sistem keselamatan kebakaran yang telah tersertifikasi.

11. Penutup

Project ini merupakan penerapan teknologi Internet of Things (IoT) dalam bidang keamanan rumah, khususnya sebagai prototipe sistem pendeteksi dini kebakaran dengan alarm dan notifikasi berbasis internet.

---

Project UAS Internet of Things (IoT)
