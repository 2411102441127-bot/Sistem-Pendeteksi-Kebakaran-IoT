#include <ESP8266WiFi.h>
#include <WiFiClientSecure.h>
#include <ESP8266HTTPClient.h>
#include <UniversalTelegramBot.h>

// =================================
// PIN SENSOR
// =================================
#define SENSOR_API D1
#define SENSOR_GAS D6
#define BUZZER D5

// =================================
// WIFI
// =================================
const char* ssid = "ASRAMA LOLENG";
const char* password = "loleng123";

// =================================
// TELEGRAM
// =================================
#define BOT_TOKEN "9162768513:AAE6hrJcL2tjhxvVENo0yomfrq9njdgETp0"
#define CHAT_ID "6323626154"

// =================================
// FIREBASE
// =================================
const char* FIREBASE_URL =
"https://kebakaran-70008-default-rtdb.firebaseio.com/monitoring/sensor_api.json";

// =================================
// KONEKSI
// =================================
WiFiClientSecure telegramClient;
WiFiClientSecure firebaseClient;

UniversalTelegramBot bot(BOT_TOKEN, telegramClient);

// =================================
// PENGATURAN WAKTU
// =================================
unsigned long waktuMulai = 0;
unsigned long waktuBaca = 0;
unsigned long waktuSerial = 0;

const unsigned long PEMANASAN = 30000;
const unsigned long INTERVAL_BACA = 50;
const unsigned long INTERVAL_SERIAL = 500;

// =================================
// STATUS
// =================================
bool alarmAktif = false;
bool statusSudahDibaca = false;

// =================================
// FUNGSI KIRIM TELEGRAM
// =================================
bool kirimPesanTelegram(String pesan) {

  if (WiFi.status() != WL_CONNECTED) {
    Serial.println("Telegram gagal: WiFi terputus!");
    return false;
  }

  Serial.println("Mengirim notifikasi Telegram...");

  // Tutup koneksi HTTPS sebelumnya
  telegramClient.stop();

  delay(100);

  // Kirim pesan
  bool berhasil = bot.sendMessage(
    CHAT_ID,
    pesan,
    ""
  );

  if (berhasil) {
    Serial.println("TELEGRAM BERHASIL DIKIRIM!");
  } else {
    Serial.println("TELEGRAM GAGAL DIKIRIM!");
  }

  // Tutup koneksi setelah pengiriman
  telegramClient.stop();

  return berhasil;
}

// =================================
// FUNGSI NOTIFIKASI BAHAYA / AMAN
// =================================
bool kirimTelegram(bool bahaya, int gas, int api) {

  String pesan;

  if (bahaya) {

    pesan = "PERINGATAN KEBAKARAN!\n\n";

    if (api == LOW) {
      pesan += "API TERDETEKSI!\n";
    }

    if (gas == LOW) {
      pesan += "GAS TERDETEKSI!\n";
    }

    pesan += "\nSegera periksa kondisi rumah!";

  } else {

    pesan = "KONDISI KEMBALI AMAN\n\n";
    pesan += "Sensor api dan gas sudah tidak mendeteksi bahaya.";

  }

  return kirimPesanTelegram(pesan);
}

// =================================
// FUNGSI KIRIM FIREBASE
// =================================
bool kirimFirebase(int gas, int api, bool bahaya) {

  if (WiFi.status() != WL_CONNECTED) {
    Serial.println("Firebase gagal: WiFi terputus!");
    return false;
  }

  HTTPClient https;

  String status = bahaya ? "BAHAYA" : "AMAN";

  String payload = "{";
  payload += "\"gas\":" + String(gas) + ",";
  payload += "\"api\":" + String(api) + ",";
  payload += "\"buzzer\":" + String(bahaya ? 1 : 0) + ",";
  payload += "\"status\":\"" + status + "\"";
  payload += "}";

  Serial.println("Mengirim data ke Firebase...");
  Serial.println(payload);

  if (!https.begin(firebaseClient, FIREBASE_URL)) {
    Serial.println("Firebase gagal dibuka!");
    return false;
  }

  https.addHeader("Content-Type", "application/json");
  https.setTimeout(5000);

  int httpCode = https.PUT(payload);

  Serial.print("Firebase HTTP Code: ");
  Serial.println(httpCode);

  bool berhasil = (httpCode == 200);

  if (berhasil) {
    Serial.println("DATA FIREBASE BERHASIL DIKIRIM!");
  } else {
    Serial.println("DATA FIREBASE GAGAL DIKIRIM!");

    if (httpCode > 0) {
      Serial.println(https.getString());
    }
  }

  https.end();
  firebaseClient.stop();

  return berhasil;
}

// =================================
// SETUP
// =================================
void setup() {

  Serial.begin(9600);

  pinMode(SENSOR_API, INPUT_PULLUP);
  pinMode(SENSOR_GAS, INPUT_PULLUP);
  pinMode(BUZZER, OUTPUT);

  digitalWrite(BUZZER, LOW);

  Serial.println();
  Serial.println("SISTEM PENDETEKSI KEBAKARAN");
  Serial.println("Menghubungkan WiFi...");

  WiFi.mode(WIFI_STA);
  WiFi.setAutoReconnect(true);
  WiFi.begin(ssid, password);

  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }

  Serial.println();
  Serial.println("WIFI BERHASIL TERHUBUNG!");
  Serial.println(WiFi.localIP());

  // Pengaturan HTTPS
  telegramClient.setInsecure();
  firebaseClient.setInsecure();

  telegramClient.setTimeout(15000);
  firebaseClient.setTimeout(5000);

  delay(1000);

  // NOTIFIKASI AWAL
  Serial.println("Menguji Telegram...");

  kirimPesanTelegram(
    "Sistem Pendeteksi Kebakaran berhasil aktif."
  );

  waktuMulai = millis();

  Serial.println("Pemanasan sensor MQ-2 selama 30 detik...");
}

// =================================
// LOOP
// =================================
void loop() {

  // PEMANASAN SENSOR
  if (millis() - waktuMulai < PEMANASAN) {

    digitalWrite(BUZZER, LOW);

    if (millis() - waktuSerial >= 500) {
      waktuSerial = millis();
      Serial.println("Pemanasan sensor MQ-2...");
    }

    return;
  }

  // INTERVAL PEMBACAAN SENSOR
  if (millis() - waktuBaca < INTERVAL_BACA) {
    return;
  }

  waktuBaca = millis();

  // BACA SENSOR
  int api = digitalRead(SENSOR_API);
  int gas = digitalRead(SENSOR_GAS);

  // LOW = TERDETEKSI
  bool bahaya = (api == LOW || gas == LOW);

  // TAMPILAN SERIAL
  if (millis() - waktuSerial >= INTERVAL_SERIAL) {

    waktuSerial = millis();

    Serial.print("Sensor Api: ");
    Serial.print(api);

    Serial.print(" | Sensor Gas: ");
    Serial.print(gas);

    Serial.print(" | Status: ");
    Serial.println(bahaya ? "BAHAYA" : "AMAN");
  }

  // KONDISI PERTAMA SETELAH PEMANASAN
  if (!statusSudahDibaca) {

    statusSudahDibaca = true;
    alarmAktif = bahaya;

    if (bahaya) {

      digitalWrite(BUZZER, HIGH);

      Serial.println("BAHAYA TERDETEKSI!");

      kirimFirebase(gas, api, true);
      kirimTelegram(true, gas, api);

    } else {

      digitalWrite(BUZZER, LOW);

      kirimFirebase(gas, api, false);
    }

    return;
  }

  // KONDISI BERBAHAYA
  if (bahaya && !alarmAktif) {

    alarmAktif = true;

    // BUZZER LANGSUNG MENYALA
    digitalWrite(BUZZER, HIGH);

    Serial.println();
    Serial.println("!!! ALARM KEBAKARAN AKTIF !!!");

    kirimFirebase(gas, api, true);
    kirimTelegram(true, gas, api);
  }

  // KONDISI KEMBALI AMAN
  else if (!bahaya && alarmAktif) {

    alarmAktif = false;

    digitalWrite(BUZZER, LOW);

    Serial.println();
    Serial.println("KONDISI KEMBALI AMAN");

    kirimFirebase(gas, api, false);
    kirimTelegram(false, gas, api);
  }

  // KONDISI NORMAL
  if (!alarmAktif) {
    digitalWrite(BUZZER, LOW);
  }
}