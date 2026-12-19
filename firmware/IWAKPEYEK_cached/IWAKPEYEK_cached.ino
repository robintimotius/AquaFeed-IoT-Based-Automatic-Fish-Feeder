#include <WiFi.h>
#include <WiFiClientSecure.h>
#include <UniversalTelegramBot.h>
#include <Stepper.h>
#include <Wire.h>
#include <RTClib.h>
#include <ArduinoJson.h>
#include "secrets.h"

const char* ssid = WIFI_SSID;
const char* password = WIFI_PASSWORD;

WiFiClientSecure client;
UniversalTelegramBot bot(BOT_TOKEN, client);

// RTC
RTC_DS3231 rtc;

// Stepper (28BYJ-48 dengan ULN2003)
#define IN1 12
#define IN2 14
#define IN3 27
#define IN4 26
const int stepsPerRevolution = 2048;
Stepper myStepper(stepsPerRevolution, IN1, IN3, IN2, IN4);

// Waktu makan otomatis
const int jadwalJam[3] = {8, 14, 0};
const int jadwalMenit[3] = {0, 0, 5};
bool sudahMakanHariIni[3] = {false, false, false};
bool aktifJadwalOtomatis = true;


// Batas makan
int jumlahMakan = 0;
const int maksimalMakan = 9;

unsigned long lastCheck = 0;

void setup() {
  Serial.begin(115200);
  myStepper.setSpeed(15);

  WiFi.begin(ssid, password);
  client.setInsecure();
  Serial.print("Menghubungkan ke WiFi...");
  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }
  Serial.println("\nWiFi Terhubung");

  Wire.begin(22, 21);
  if (!rtc.begin()) {
    
    Serial.println("RTC tidak terdeteksi!");
    while (1);
  }
}

void loop() {
  DateTime now = rtc.now();
  Serial.print(now.hour());
  Serial.print(":");
  Serial.print(now.minute());
  Serial.print(":");
  Serial.println(now.second());
  // Cek waktu makan otomatis
if (aktifJadwalOtomatis) {
  for (int i = 0; i < 3; i++) {
    if (now.hour() == jadwalJam[i] && now.minute() == jadwalMenit[i]) {
      if (!sudahMakanHariIni[i]) {
        beriMakanOtomatis(i);
        sudahMakanHariIni[i] = true;
      }
    } else {
      sudahMakanHariIni[i] = false;
    }
  }
}

  // Cek pesan Telegram
  if (millis() - lastCheck > 1000) {
    int newMessages = bot.getUpdates(bot.last_message_received + 1);
    while (newMessages) {
      handlePesan(newMessages);
      newMessages = bot.getUpdates(bot.last_message_received + 1);
    }
    lastCheck = millis();
  }
}

void handlePesan(int jumlahPesan) {
  for (int i = 0; i < jumlahPesan; i++) {
    String chat_id = bot.messages[i].chat_id;
    String pesan = bot.messages[i].text;

    if (chat_id != CHAT_ID) {
      bot.sendMessage(chat_id, "Akses ditolak!", "");
      continue;
    }

    if (pesan == "/start") {
      String reply = "Hai! Berikut perintah yang tersedia:\n";
      reply += "/feed - Memberi makan ikan \n";
      reply += "/status - Cek jumlah makan saat ini \n";
      reply += "/infojadwal - Lihat jadwal makan otomatis\n";
      reply += "/matikanjadwal - Matikan makan otomatis\n";
      reply += "/aktifkanjadwal - Aktifkan makan otomatis\n";
      reply += "/reset - Reset jumlah makan";
      bot.sendMessage(chat_id, reply, "");
    }

    if (pesan == "/feed") {
      if (jumlahMakan >= maksimalMakan) {
        bot.sendMessage(chat_id, "Stok makanan habis. Harap isi ulang wadahnya.", "");
      } else {
        bot.sendMessage(chat_id, "Memberi makan ikan... ", "");
        kasihMakan();
        bot.sendMessage(chat_id, "Selesai!", "");
      }
    }

    if (pesan == "/status") {
      bot.sendMessage(chat_id, "Jumlah makan saat ini: " + String(jumlahMakan) + " dari 9 ", "");
    }

    if (pesan == "/reset") {
      jumlahMakan = 0;
      bot.sendMessage(chat_id, "Counter jumlah makan telah direset.", "");
    }
    if (pesan == "/infojadwal") {
  String jadwalMsg = "Jadwal Makan Otomatis:\n";
  for (int i = 0; i < 3; i++) {
    jadwalMsg += "- Jam " + String(jadwalJam[i]) + ":" + (jadwalMenit[i] < 10 ? "0" : "") + String(jadwalMenit[i]) + "\n";
  }
  bot.sendMessage(chat_id, jadwalMsg, "");
  }
  if (pesan == "/matikanjadwal") {
  aktifJadwalOtomatis = false;
  bot.sendMessage(chat_id, "Jadwal makan otomatis telah dimatikan. Kamu hanya bisa memberi makan secara manual.", "");
  }

if (pesan == "/aktifkanjadwal") {
  aktifJadwalOtomatis = true;
  bot.sendMessage(chat_id, "Jadwal makan otomatis telah diaktifkan.", "");
}
  }
}


void kasihMakan() {
  myStepper.step(220);  // 400 langkah untuk porsi makan
  jumlahMakan++;
  Serial.println("Makan ke-" + String(jumlahMakan));
  bot.sendMessage(CHAT_ID, "Makan ke-" + String(jumlahMakan), "");
  if (jumlahMakan >= maksimalMakan) {
    bot.sendMessage(CHAT_ID, "Stok makanan habis. Harap isi ulang wadahnya.", "");
  }
}

void beriMakanOtomatis(int index) {
  if (jumlahMakan >= maksimalMakan) {
    bot.sendMessage(CHAT_ID, "Jadwal makan jam " + String(jadwalJam[index]) + ":" + String(jadwalMenit[index]) + " gagal: stok habis!", "");
    return;
  }
  kasihMakan();
  bot.sendMessage(CHAT_ID, "Pemberian makan otomatis jam " + String(jadwalJam[index]) + ":" + String(jadwalMenit[index]) + " berhasil.","");
}

