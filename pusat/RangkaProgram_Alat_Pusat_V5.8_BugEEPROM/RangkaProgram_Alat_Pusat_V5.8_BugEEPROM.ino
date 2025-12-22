/*
  Catatan:
  1. bagaimana nanti cara mengupdate jam? sekali saja ketika awal menyala sudah cukup?
     apakah harus ada fitur update jam lewat internet melalui trigger dari hp? atau dari button
  2. bagaimana nanti cara tau lora sudah behasil mengirim atau tidak? karena sekarang menggunkan fitur deepsleep
  3. (OK) Desain Tampilan Oled nantinya bagaimana? (suhu batuan, suhu lingkungan, humidity, baterai)
  4. Nama file SDCard bagaimana? apakah data perhari yang nantinya ada 30 file (1 bulan)
  5. Pelajari cara pengiriman lora dan penerimaan lora, dan pelajari juga Mesh network cara menggunaanya
  6. KQ330 masih belum di masukin programnya
  7. Data apa saja yang akan dikirim lewat sim800l? waktu,temp1,hum1,temp2,hum2,temp3,hum3
  Tahap:
  1. buat semua rangka program
  2. tes penyimpanan pada SDCARD
  3. tes pengiriman lora menggunkan metode mesh
  4. tes pengiriman data ke interet lewat sim800l
  UPDATE:
  v1.7.2
  - Penambahan Fungi untuk mengetahui lokasi, misal ketika awal menyala selama 5 menit alat akan terus mengirim dan menerima laporan rute dan signal dari setiap sensor
  v1.7.3
  - Penambahan Variable EEPROM dan Update OTA
  v1.8
  - Penambahan Fungsi Post data periodic
  - Penambahan Fungsi Post data Json Lokasi
  v1.11
  - Pengetesan feedback dan OTA
  v1.12
  - Update Rute lora ditrigger / diperintah oleh alat pusat
  - Data waktu dihilangkan hanya epochtime saja yang di kirim, tetapi pada sdcard tetap di pakai
  - Harus disaipkan alamat node pada repeater yang di mulai 11 dan data tersebut dapat di setting di web
  - Data sensor dikirim setiap 5 menit sekali dan alat pusat juga mengirim setiap 5 menit sekali setelah data masuk
  - Baterai dibuat presentasi bukan lagi tegangan. sensor = 100%(3.3V) 0%(3.1V). alat = 100%(3.85V)-0%(3.55V)
  - Tampilan display alat pusat ketika di tekan Oled masih belum di tambahkan fungsinya
  - Tes OTA Alat Pusat (tunggu response dari web bisa di ganti ganti)
  v2.1
  - Ganti ke RTOS
  v2.2.1
  - gabungan prorgam bu sofie
  v4.4
  sim800l jangan di matiin
  v4.5
  ada error jadi tidak di pakai
  v4.6
  perbaikan fungsi mapping agar selalu berhasil
  v5.1 (cek referensi alat TMA untuk pengiriman data csv)
  .jika id dibawah 100 langsung tulis di csv
	.jika id diatas 100 (repeater) maka tambahkan data timestamp
	.jika gagal mengirim tidak usah mengulang, karena data langsung tersimpan di csv
	.nama file berdasarkan tgl, jadi jika berganti hari cek apakah ada tgl hari sebelumnya? jika ada rename jadi tgl hari terbaru
  v5.1.1 pengambilan info baterai di repater
  - berikan komando untuk meminta baterai repater
  - eeprom ditambahkan semuanya (settingan calibrasi baterai, velocity, pressure)
  - waktu harus di update jika post berhasil
  - tambahan fungsi mengapus file lama jika ukuran litleFS sudah mencapai 1MB
  v5.2.2
  - niali baterai dari repeater komanya terlalu banyak\
  - nilai baterai repeater kadang ada yang tidak ada
  v5.3
  - AddSerial Web Server
  V5.4
  -readfeedback
  -send data feedback
  v5.5
  -bug eeprom tidak tersave
  v.5.7
  - bug little fs, tidak usah ada pengecekan ukuran little fs, tetapi nanti hapus semua data saja ketika berhasil mengirim
*/

//===================== Library =====================//
#define OLD_LAST_VERSION 1
#include <ArduinoJson.h>
#include <RadioHead.h>
#include "FS.h"
#include "SD.h"
#include "SPI.h"
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>
#include <RTClib.h>
#include <WiFiClient.h>
#include <NTPClient.h>
#include <WiFiUdp.h>
#include <Wire.h>
#include <Adafruit_Sensor.h>
#include <Adafruit_BME280.h>
#include <algorithm>
#include <stdlib.h>  // untuk strtol
#include <Arduino.h>
#include "TimeLib.h"
#include <RHRouter.h>
#include <RHMesh.h>
#include <RH_RF95.h>
#include <EEPROM.h>
#include "FS.h"
#include "SPIFFS.h"
#include <CRC32.h>
#include <Update.h>
#include <WiFi.h>
#include <LittleFS.h>
#include <esp_task_wdt.h>

//WEB SIRIAL
#include <WiFi.h>
#include <AsyncTCP.h>
#include <ESPAsyncWebServer.h>
#include <WebSerial.h>
AsyncWebServer Aserver(80);
unsigned long last_print_time = millis();
const char* ssid = "Alat Tambang"; // WiFi AP SSID
const char* password = ""; // WiFi AP Password

//===================== Initialization =====================//
#define RECEIVER_MODE 1
#define TRANSMIT_MODE 0
bool LoRaMode=RECEIVER_MODE;

#define PIN_IN_OLED_BT 36
#define PIN_BMS 35
#define PIN_TRIG_OLED 32
#define PIN_LED_INDICATOR 2
#define PIN_TRIG_SDCARD 4
#define PIN_CS_SDCARD 5
#define PIN_CS_LORA 25
#define PIN_TRIG_SIM800l_BME 12

//==========>LoRa
#define LORA_MISO 19
#define LORA_MOSI 23
#define LORA_SCK 18
#define LORA_RST 26
#define LORA_CS 25
#define LORA_DI0 27

// In this small artifical network of 4 nodes,
#define CLIENT_ADDRESS 1
uint8_t nodeId;
#define RH_MESH_MAX_MESSAGE_LEN 100
uint8_t ibuf[RH_MESH_MAX_MESSAGE_LEN];
char buf[RH_MESH_MAX_MESSAGE_LEN];

RH_RF95 driver(LORA_CS, LORA_DI0);
RHMesh manager(driver, CLIENT_ADDRESS);
uint8_t data[RH_MESH_MAX_MESSAGE_LEN];

//=========>LORA MAPPING
int iCounterMap;
//==========>TINYGSM
#define TINY_GSM_USE_GPRS true
// #define TINY_GSM_MODEM_SIM800
#define TINY_GSM_MODEM_A76XXSSL_SIM800L
#define TINY_GSM_RX_BUFFER 1030
#define LOGGING  // untuk mengatifkan logging arduinoHTTPClient
#include <ArduinoHttpClient.h>
#include <TinyGsmClient.h>
#define TINY_GSM_DEBUG Serial
#define SerialMon Serial
#define SerialAT Serial2
// #define DUMP_AT_COMMANDS true
#ifdef DUMP_AT_COMMANDS
#include <StreamDebugger.h>
StreamDebugger debugger(SerialAT, SerialMon);
TinyGsm modem(debugger);
TinyGsmSim800 modemSim800L(debugger);

#else
TinyGsm modem(SerialAT);
TinyGsmSim800 modemSim800L(SerialAT);

#endif

// Your GPRS credentials, if any
const char serverUpdateOTA[] = "firebasestorage.googleapis.com";
const char resourceUpdateOTA[] = "/v0/b/otastorage-503b9.appspot.com/o/TambangPusat32.bin?alt=media";

// Your GPRS credentials, if any
const char apn[] = "internet";
const char gprsUser[] = "";
const char gprsPass[] = "";
// https://asia-east1-tambang-2b501.cloudfunctions.net/Tambang/test-csv/:id?feedback=1-2
const char server[] = "asia-east1-tambang-2b501.cloudfunctions.net";
// char resource[200];
const int port = 443;

TinyGsmClientSecure client(modem);
TinyGsmSim800::GsmClientSecureSim800 clientSim800L(modemSim800L);

HttpClient http(client, server, port);
HttpClient httpSim800L(clientSim800L, server, port);

bool modemA7670RTC;


#define MAX_URL_LENGTH 300            // Sesuaikan dengan panjang maksimal URL yang diharapkan
char SendURL[MAX_URL_LENGTH];         // Deklarasikan array karakter di tingkat global
#define MAX_RESPONS_LENGTH 550        // Sesuaikan dengan panjang maksimal URL yang diharapkan
char GetRespons[MAX_RESPONS_LENGTH];  // Deklarasikan array karakter di tingkat global

bool bAPNfail;
long long NumberEEPROM;
char KUOTA[12];
char KADALUARSA[12];
int8_t signalSIM800L;
int16_t ReportGet;
int Detik;
int Menit;
int Jam;
int Tanggal;
int Bulan;
int Tahun;
unsigned long TimeUpdate;
unsigned long Last_TimeUpdate;
int TimeUpload = 5;
time_t unixTimeGMT7;
tmElements_t te;  //Time elements structure
time_t unixTime;  // a time stamp
//==========>DeepSleep
#define BUTTON_PIN_BITMASK 0x1000000000
#define uS_TO_S_FACTOR 1000000 /* Conversion factor for micro seconds to seconds */
#define TIME_TO_SLEEP 5        /* Time ESP32 will go to sleep (in seconds) */
#define TIMESLEEP 10
//==========>SDCard
File dataFile;
#define SD_MISO 19  // Pin MISO untuk SD card
#define SD_MOSI 23  // Pin MOSI untuk SD card
#define SD_SCK 18   // Pin SCK untuk SD card
#define SD_CS 5     // Pin CS untuk SD card
//==========>BME280
float fTempC;
float fHumidity;
float Last_fTempC;
float Last_fHumidity;
Adafruit_BME280 bme;  // I2C
//==========>OLED
#define SCREEN_WIDTH 128
#define SCREEN_HEIGHT 64
#define OLED_RESET -1  // Reset pin # (or -1 if sharing Arduino reset pin)
Adafruit_SSD1306 display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, OLED_RESET);
int MENU;
int Last_MENU;
#define HOME_LAYOUT 1
#define TRY_DOWNLOAD 2
#define DOWNLOAD_PROSSES 3
int CounterWaitDownload;
int Counter3s;
uint32_t LastTime;
int iRSSIDisplay;
//==========>RTC
RTC_DS3231 rtc;
bool rtcUpdated = false;
String sTimeUpdate;
String sLast_TimeUpdate;
uint32_t CurrentTime;
uint32_t LastPeriodReportTime;
uint32_t TimeModPeriodical;
bool bGetTimeSim800l;
//==========>Interrup
#define TIMER_INTERRUP 200
volatile int CounterInterrup;
//==========>BMS
float BMSADCSampling;
float VoltageBattery;
float VoltageBMS;
float BatteryVoltageLimit;
float BatteryPercentage;
//===========>PARSING SAVE ARRAY
const int MAX_SENSORS = 4;      // Maksimum jumlah sensor
const int MAX_DATA_SENSOR = 4;  // Maksimum data yang disimpan per sensor
int jenis_sensor[MAX_SENSORS][MAX_DATA_SENSOR];
float suhu[MAX_SENSORS][MAX_DATA_SENSOR];
float kelembaban[MAX_SENSORS][MAX_DATA_SENSOR];
uint32_t waktu[MAX_SENSORS][MAX_DATA_SENSOR];
float baterai[MAX_SENSORS][MAX_DATA_SENSOR];
int16_t signalrssi[MAX_SENSORS][MAX_DATA_SENSOR];
int currentDataIndex[MAX_SENSORS] = { 1 };  // Indeks data saat ini untuk setiap sensor
/*************EEPROM**************/
#define EEPROM_SIZE 512
int xAddress;
int iLastVersion;
int iTotalNode;
int iTimeReportPeriodic;
int iTimePeriodicSensor;
int iTotalRepeater;
float fCalBatPusat;
char CRC32Web[12];
float fCalBatR[20];
float fCalBatS[11];
float fCalTempM[11];
float fCalTempB[11];
float fCalHumM[11];
float fCalHumB[11];
float fCalVeloM[11];
float fCalVeloB[11];
float fCalPresM[11];
float fCalPresB[11];
int iJumlahSensor;
char MergedMacAddress[13];
String Kondisi[4];
String sDataNode[5];
bool bDataNode[5];
bool bOTAStart;
int OTAretry;

bool bSudahWaktunyaPost;
int postRetryCount;
int CounterTunggu1m;
int postRuteRetryCount;
bool bDisplayOled;
int CounterDisplay;
bool bBeritahuSemuaSensor;
int CounterOTA;
bool bPrepareHomeLayout;
bool bKirimDataRuteLora;
bool bStartTaksLoRa;

int CounterTaskSendData;
int Last_currentHour;
DateTime currentNow;
int currentHour;
int currentDay;
int currentMonth;
int currentYear;
int currentMinute;
int currentSecond;
int Last_currentDay;
int CounterON;
bool bDisplayMapping;
bool bDisplayPeriodic;
bool bMatikanDisplay;
bool bWebSerialON;
char fileName[64];
char fileLoc[64];
#define CHUNCK_SIZE 256

bool SudahBerhasil;
bool SudahProsesPost;
int Last_Jam;
int CounterFailed;

bool bLoraSudahSelesaiMenulis;
bool bAdaDataBaruMasuk;

bool bFeedbackWebReady;

/************** Char to porgmem ***********************/
static const char tail[] PROGMEM = "\r\n--SNoveLab--\r\n";
static const char headData[] PROGMEM = "\r\n--SNoveLab\r\nContent-Disposition: form-data; name=\"CRC32\"\r\n\r\n";

/*************OldData**************/
int oldTotalNode; int oldTimeReportPeriodic; int oldTimePeriodicSensor; int oldJumlahSensor; int oldTotalRepeater;
float oldCalBatPusat; float oldCalBatS[11]; float oldCalBatR[11]; float oldCalTempM[11]; float oldCalTempB[11]; float oldCalHumM[11]; float oldCalHumB[11];
float oldCalVeloM[11]; float oldCalVeloB[11]; float oldCalPresM[11]; float oldCalPresB[11];
char oldCRC32Web[12];
/*************RTC MEMORY ESP32**************/
/*************RTOS ESP32**************/
// TaskHandle_t Task1;
// TaskHandle_t Task2;
// TaskHandle_t Task3;
//===================== PrepareAddres =====================//
void vPrepareID() {
  unsigned char mac[6];
  WiFi.macAddress(mac);
  snprintf(MergedMacAddress, sizeof(MergedMacAddress), "%02X%02X%02X%02X%02X%02X", mac[0], mac[1], mac[2], mac[3], mac[4], mac[5]);
}
//===================== Interrup LED =====================//
hw_timer_t *My_timer = NULL;
void IRAM_ATTR onTimer() {
  // digitalWrite(PIN_LED_INDICATOR, !digitalRead(PIN_LED_INDICATOR));
}
void InisialisasiInterrup() {
  My_timer = timerBegin(0, 80, true);
  timerAttachInterrupt(My_timer, &onTimer, true);
  timerAlarmWrite(My_timer, 1000000, true);
  timerAlarmEnable(My_timer);  //Just Enable
}
// void SetInterrup1s(){
//   bSetInterrup1s = 1;
//   bSetInterrup500ms = 0;
// }
// void SetInterrup500ms(){
//   bSetInterrup1s = 0;
//   bSetInterrup500ms = 1;
//   // Counter1s = 0;
// }
//===================== PIN Mode =====================//
#define MAX_SPIFFS 750 // 1mb => 750kb
void deleteOldestFile() {
  SerialMon.print(F("Listing directory: ")); SerialMon.println();
  File dir = LittleFS.open("/");
  if (!dir || !dir.isDirectory()) {
    SerialMon.println(F("Failed to open directory or not a directory"));
    return;
  }
  String oldestFileName;
  unsigned long smallestNumericPart = ULONG_MAX; // Initialize with maximum unsigned long value
  File file = dir.openNextFile();
  while (file) {
    String fileName = file.name();
    file.close();
    int startIndex = fileName.lastIndexOf('/') + 1;
    int endIndex = fileName.lastIndexOf('.');
    if (startIndex != -1 && endIndex != -1 && endIndex > startIndex) {
      String numericPart = fileName.substring(startIndex, endIndex);
      unsigned long lNameFile = strtoul(numericPart.c_str(), nullptr, 10);
      if (lNameFile < smallestNumericPart) {
        smallestNumericPart = lNameFile;
        oldestFileName = fileName;
      }
    }
    file = dir.openNextFile();
  }
  dir.close();

  if (smallestNumericPart != ULONG_MAX) {
    SerialMon.print(F("Deleting oldest file: ")); 
    SerialMon.println(oldestFileName);
    String fullPath = "/" + oldestFileName;
    if (LittleFS.remove(fullPath)) {
      SerialMon.println(F("File deleted successfully"));
    } else {
      SerialMon.println(F("Failed to delete file"));
    }
  } else {
    SerialMon.println(F("No files to delete"));
  }
}
void vPinModeSetup() {
  pinMode(PIN_IN_OLED_BT, INPUT);
  pinMode(PIN_TRIG_SIM800l_BME, OUTPUT);
  pinMode(PIN_TRIG_OLED, OUTPUT);
  pinMode(PIN_LED_INDICATOR, OUTPUT);
  pinMode(PIN_TRIG_SDCARD, OUTPUT);
  pinMode(PIN_CS_SDCARD, OUTPUT);
  pinMode(PIN_CS_LORA, OUTPUT);
  // pinMode(LORA_DI0,INPUT);
  digitalWrite(PIN_LED_INDICATOR, HIGH);
  delay(2000);
  digitalWrite(PIN_LED_INDICATOR, LOW);
  delay(2000);
  digitalWrite(PIN_LED_INDICATOR, HIGH);
  digitalWrite(PIN_CS_SDCARD,HIGH);
  digitalWrite(PIN_CS_LORA,HIGH);
}
// void vTurnOffSD() {
//   digitalWrite(SD_Trigger,LOW);
//   digitalWrite(PIN_CS_SDCARD, HIGH);
// }
void vSDCard_On() {
  digitalWrite(PIN_CS_LORA, HIGH);
  digitalWrite(PIN_CS_SDCARD, LOW);
}
void vLoRa_On() {
  digitalWrite(PIN_CS_SDCARD, HIGH);
  digitalWrite(PIN_CS_LORA, LOW);
}
void vBME_SIM_TrigOn() {
  // digitalWrite(PIN_CS_SDCARD, LOW);
  digitalWrite(PIN_TRIG_SIM800l_BME, HIGH);
}
void vBME_SIM_TrigOff() {
  digitalWrite(PIN_TRIG_SIM800l_BME, LOW);
}
void vOled_TrigOn() {
  digitalWrite(PIN_TRIG_OLED, HIGH);
}
void vSDCard_TrigOn() {
  // digitalWrite(PIN_CS_LORA, HIGH);
  digitalWrite(PIN_TRIG_SDCARD, HIGH);
  digitalWrite(PIN_CS_SDCARD, LOW);
}
void vSDCard_TrigOff() {
  digitalWrite(PIN_TRIG_SDCARD, LOW);
  digitalWrite(PIN_CS_SDCARD, HIGH);
}
void vLora_TrigOn() {
  digitalWrite(PIN_CS_SDCARD, HIGH);
  digitalWrite(PIN_CS_LORA, LOW);
}
void vTrigger_Off() {
  digitalWrite(PIN_TRIG_OLED, LOW);
  digitalWrite(PIN_TRIG_SDCARD, LOW);
}
void vSetBDataNode() {
  for (int i = 1; i <= iTotalNode; i++) {
    bDataNode[i] = 0;
  }
}
//===================== Initialization =====================//
void vInitBME280() {
  Serial.println(F("BME280 test"));
  bool status;
  status = bme.begin(0x76);
  if (!status) {
    Serial.println("Could not find a valid BME280 sensor, check wiring!");
    // while (1);
  }
}

void vInitLora() {
  nodeId = CLIENT_ADDRESS;
  Serial.print(F("initializing client =  "));
  Serial.println(CLIENT_ADDRESS);
  // SPI.begin(LORA_SCK, LORA_MISO, LORA_MOSI, LORA_CS);
  if (!manager.init())
    Serial.println("init failed");
  driver.setFrequency(915.0);
  driver.setTxPower(20, false);
}

void vInitRTC() {
  if (!rtc.begin()) {
    Serial.println("Couldn't find RTC");
  }
  if (rtc.lostPower() && !rtcUpdated) {
    bGetTimeSim800l = 1;
  }
  Serial.print("Waktu RTC sekarang: ");
  DateTime now = rtc.now();
  uint32_t timestampRTC = now.unixtime();
  CurrentTime = timestampRTC - 25200;
  if (CurrentTime < 1713758328) {
    bGetTimeSim800l = 1;
  }
  // Serial.println("    ");
  // vGetTimeRTC();
}
void vInitOled() {
  if (!display.begin(SSD1306_SWITCHCAPVCC, 0x3C)) {
    Serial.println(F("SSD1306 allocation failed"));
  }
  display.clearDisplay();
  display.display();  // Inisialisasi dengan tampilan kosong
  delay(1000);        // Tunda sebentar
  // Mulai tampilan
  // MENU = HOME_LAYOUT;
}
void vInitExInterrupOled() {
  esp_sleep_enable_ext1_wakeup(BUTTON_PIN_BITMASK, ESP_EXT1_WAKEUP_ALL_LOW);
  esp_sleep_enable_ext0_wakeup(GPIO_NUM_27, 1);  //1 = High, 0 = Low
  esp_sleep_enable_timer_wakeup(TIMESLEEP * 1000000);
}
//===================== Oled Display =====================//
void vHOMELayout() {
  display.clearDisplay();
  display.setTextSize(1);
  display.setTextColor(SSD1306_WHITE);
  // Atur tata letak tanggal dan jam di bagian atas (tengah)
  display.setCursor(8, 3);
  display.print(" ");

  display.setCursor((SCREEN_WIDTH / 2) - 24, 16);
  display.print("dBm");

  display.setCursor(SCREEN_WIDTH - 15, 16);
  display.print("v");

  display.drawCircle((SCREEN_WIDTH / 2) - 25, (SCREEN_HEIGHT / 2) + 8, 2, SSD1306_WHITE);
  display.setTextSize(2, 3);
  display.setCursor((SCREEN_WIDTH / 2) - 20, (SCREEN_HEIGHT / 2) + 5);
  display.print("C");

  display.setCursor(SCREEN_WIDTH - 20, (SCREEN_HEIGHT / 2) + 5);
  display.print("%");
  display.display();  // Inisialisasi dengan tampilan kosong
}
void vDisplaySensor() {
  display.setTextSize(1);
  // Tampilkan data pada layar
  display.setCursor(8, 3);  // Kolom T
  display.setTextColor(SSD1306_BLACK);
  display.print(sLast_TimeUpdate);
  display.setCursor(8, 3);  // Kolom T
  display.setTextColor(SSD1306_WHITE);
  display.print(sTimeUpdate);

  display.setCursor(8, 16);  // Kolom T
  display.setTextColor(SSD1306_BLACK);
  display.print(iRSSIDisplay);
  display.setCursor(8, 16);  // Kolom T
  display.setTextColor(SSD1306_WHITE);
  display.print(iRSSIDisplay);

  display.setCursor((SCREEN_WIDTH / 2) + 17, 17);
  display.setTextColor(SSD1306_BLACK);
  display.print(VoltageBattery, 0);
  display.setCursor((SCREEN_WIDTH / 2) + 17, 17);
  display.setTextColor(SSD1306_WHITE);
  display.print(VoltageBattery, 0);

  display.setTextSize(2, 3);
  display.setCursor(5, (SCREEN_HEIGHT / 2) + 3);  // Kolom T
  display.setTextColor(SSD1306_BLACK);
  display.print(Last_fTempC, 0);
  display.setCursor(5, (SCREEN_HEIGHT / 2) + 3);  // Kolom T
  display.setTextColor(SSD1306_WHITE);
  display.print(fTempC, 0);

  display.setCursor((SCREEN_WIDTH / 2) + 5, (SCREEN_HEIGHT / 2) + 3);  // Kolom H
  display.setTextColor(SSD1306_BLACK);
  display.print(Last_fHumidity, 0);
  display.setCursor((SCREEN_WIDTH / 2) + 5, (SCREEN_HEIGHT / 2) + 3);  // Kolom H
  display.setTextColor(SSD1306_WHITE);
  display.print(fHumidity, 0);

  display.display();
  // Serial.print("sTimeUpdate=");
  // Serial.println(sTimeUpdate);
  sLast_TimeUpdate = sTimeUpdate;
  // Serial.print("sLast_TimeUpdate = ");
  // Serial.println(sLast_TimeUpdate);

  Last_fTempC = fTempC;
  Last_fHumidity = fHumidity;
}
void vDisplayText(const char *line1, const char *line2) {
  display.clearDisplay();
  display.setTextSize(2);
  display.setTextColor(SSD1306_WHITE);
  int16_t x1, y1;
  uint16_t w, h;
  // Hitung posisi untuk line1
  display.getTextBounds(line1, 0, 0, &x1, &y1, &w, &h);
  display.setCursor((SCREEN_WIDTH - w) / 2, 10);
  display.print(line1);
  // Hitung posisi untuk line2
  display.getTextBounds(line2, 0, 0, &x1, &y1, &w, &h);
  display.setCursor((SCREEN_WIDTH - w) / 2, 35);
  display.print(line2);
  display.display();  // Menampilkan perubahan pada layar
}
//===================== SIM800L =======================//
void vSetupSim800l() {
  SerialAT.begin(19200);
}

//----------- GET TIME ------------//
void vAssignToTimeVariable() {
  te.Second = Detik;
  te.Hour = Jam;  //11 pm
  te.Minute = Menit;
  te.Day = Tanggal;
  te.Month = Bulan;
  te.Year = Tahun - 1970;  //Y2K, in seconds = 946684800UL
  unixTime = makeTime(te);
  unixTimeGMT7 = unixTime - 25200;
}
unsigned long ulConvertDateTimttoEpoch() {
  vGetTimeSIM800l();
  vAssignToTimeVariable();
  uint8_t failedTime = 0;
  while (unixTimeGMT7 <= 1658897438) {
    failedTime++;
    if (failedTime == 3) {
      Serial.println("modem_restart_failedTime++>3");
      Serial.println("ModemRestart");
      if(modemA7670RTC){
        modem.restart();

      } else {
        modemSim800L.restart();
      }
    } else if (failedTime == 6) {
      // ESP.restart();
    }
    vGetTimeSIM800l();
    vAssignToTimeVariable();
    SerialMon.print("unixTimeGMT7:");
    SerialMon.println(unixTimeGMT7);
    Serial.print("unixTimeGMT7:");
    Serial.println(unixTimeGMT7);
  }
  return unixTimeGMT7;
}
void vGetCurrentTime() {
  CurrentTime = ulConvertDateTimttoEpoch();
}
void vCheckCREG() {
  int xi = 0;
  for (xi = 0; xi < 2 && !modemSim800L.waitForNetwork(25000L, false); xi++) {
    SerialMon.println(F("modemSim800L.restart() vCheckCREG"));
    modemSim800L.restart();  //2
  }
  if (xi == 3) {
    SerialMon.println(F("Network registration FAIL"));
  }
  SerialMon.println(F("Network registration OK"));
}
void vGetTimeSIM800l() {

  if(modemA7670RTC){
    modem.init();
    vCheckCREG();
    float timezone = 0;
    while (!modem.getNetworkTime(&Tahun, &Bulan, &Tanggal, &Jam, &Menit, &Detik, &timezone)) {
      delay(0);
    }
    SerialAT.println("AT&W");
    SerialMon.print("Tanggal:");
    SerialMon.println(Tanggal);
    SerialMon.print("Bulan:");
    SerialMon.println(Bulan);
    SerialMon.print("Tahun:");
    SerialMon.println(Tahun);
    SerialMon.print("Jam:");
    SerialMon.println(Jam);
    SerialMon.print("Menit:");
    SerialMon.println(Menit);
    SerialMon.print("Detik:");
    SerialMon.println(Detik);
    te.Second = Detik;
    te.Hour = Jam;  //11 pm
    te.Minute = Menit;
    te.Day = Tanggal;
    te.Month = Bulan;
    te.Year = Tahun - 1970;  //Y2K, in seconds = 946684800UL
    unixTime = makeTime(te);
    unixTimeGMT7 = unixTime - 25200;

  } else {
    modemSim800L.init();
    vCheckCREG();
    float timezone = 0;
    while (!modemSim800L.getNetworkTime(&Tahun, &Bulan, &Tanggal, &Jam, &Menit, &Detik, &timezone)) {
      delay(0);
    }
    SerialAT.println("AT&W");
    SerialMon.print("Tanggal:");
    SerialMon.println(Tanggal);
    SerialMon.print("Bulan:");
    SerialMon.println(Bulan);
    SerialMon.print("Tahun:");
    SerialMon.println(Tahun);
    SerialMon.print("Jam:");
    SerialMon.println(Jam);
    SerialMon.print("Menit:");
    SerialMon.println(Menit);
    SerialMon.print("Detik:");
    SerialMon.println(Detik);
    te.Second = Detik;
    te.Hour = Jam;  //11 pm
    te.Minute = Menit;
    te.Day = Tanggal;
    te.Month = Bulan;
    te.Year = Tahun - 1970;  //Y2K, in seconds = 946684800UL
    unixTime = makeTime(te);
    unixTimeGMT7 = unixTime - 25200;
  }
}
bool gprsConnectNew(const char *apn, const char *user = NULL, const char *pwd = NULL) {
  Serial.println("2");
  modemSim800L.gprsDisconnect();
   Serial.println("3");
  // Set the connection type to GPRS and the APN
  SerialAT.print("AT+SAPBR=3,1,\"Contype\",\"GPRS\",\"APN\",\"");
  SerialAT.print(apn);
  SerialAT.println("\"");
  modemSim800L.waitResponse();
   Serial.println("4");
  vTaskDelay(30);
  // Set the user name and password if provided
  if (user && strlen(user) > 0 && pwd && strlen(pwd) > 0) {
     Serial.println("5");
    SerialAT.print("AT+SAPBR=3,1,\"USER\",\"");
    SerialAT.print(user);
    SerialAT.println("\"");
    modemSim800L.waitResponse();
    vTaskDelay(30);
    SerialAT.print("AT+SAPBR=3,1,\"PWD\",\"");
    SerialAT.print(pwd);
    SerialAT.println("\"");
    modemSim800L.waitResponse();
    vTaskDelay(30);
  }
   Serial.println("6");
  // Define the PDP context and activate it
  SerialAT.print("AT+CGDCONT=1,\"IP\",\"");
  SerialAT.print(apn);
  SerialAT.println("\"");
  modemSim800L.waitResponse();
  vTaskDelay(30);
  Serial.println("7");
  SerialAT.println("AT+CGACT=1,1");
  Serial.println("8");
  vTaskDelay(30);
  if (modemSim800L.waitResponse(15000L) != 1) {
    vTaskDelay(30);
    return false; 
  }
   Serial.println("9");
  // Open the GPRS bearer context
  SerialAT.println("AT+SAPBR=1,1");
  modemSim800L.waitResponse(20000L);
  vTaskDelay(30);
  // Query the GPRS bearer context status
  SerialAT.println("AT+SAPBR=2,1");
   Serial.println("10");
  if (modemSim800L.waitResponse(10000L) != 1) { return false; }
  // Attach to GPRS
  SerialAT.println("AT+CGATT=1");
   Serial.println("11");
  if (modemSim800L.waitResponse(15000L) != 1) { return false; }
  // Set to multi-IP, quick send, and manual data retrieval
  SerialAT.println("AT+CIPMUX=1");
  modemSim800L.waitResponse();
  SerialAT.println("AT+CIPQSEND=1");
  modemSim800L.waitResponse();
  SerialAT.println("AT+CIPRXGET=1");
  modemSim800L.waitResponse();
  // Start Task and Set APN, USER NAME, PASSWORD
  SerialAT.print("AT+CSTT=\"");
  SerialAT.print(apn);
  SerialAT.print("\",\"");
  SerialAT.print(user);
  SerialAT.print("\",\"");
  SerialAT.print(pwd);
  SerialAT.println("\"");
  vTaskDelay(30);
  if (modemSim800L.waitResponse(15000L) != 1) { return false; }
  // Bring Up Wireless Connection with GPRS or CSD
  SerialAT.println("AT+CIICR");
  if (modemSim800L.waitResponse(15000L) != 1) { return false; }
  // Get Local IP Address
  SerialAT.println("AT+CIFSR;E0");
  if (modemSim800L.waitResponse(10000L) != 1) { return false; }
  // Configure Domain Name Server (DNS)
  SerialAT.println("AT+CDNSCFG=\"8.8.8.8\",\"8.8.4.4\"");
  modemSim800L.waitResponse();
  vTaskDelay(30);
  return true;
}

void vUploadDataSIM800L() { 
  if (!modem.isGprsConnected()) {
    setupModule();
  }
  ReportGet = 0;
  for (int i = 0; i < 3 && ReportGet != 200; i++) {
    if (modem.isNetworkConnected()) {
      int err = http.get(SendURL);
      ReportGet = http.responseStatusCode();
      Serial.print("ReportGet:");
      Serial.println(ReportGet);
      if (ReportGet == 200) {
        char DataRawReport[550];
        strncpy(GetRespons, http.responseBody().c_str(), sizeof(GetRespons) - 1);  // Salin URL ke array karakter
        GetRespons[sizeof(GetRespons) - 1] = '\0';                                 // Pastikan string diakhiri dengan null terminator
        Serial.print("GetRespons:");
        Serial.println(GetRespons);
      } else {
        SerialMon.println(F("GPRS disconnected"));
        modem.gprsDisconnect();
        SerialMon.println(F("failed to connect. Retry"));
        Serial.println("ModemRestart");
        modem.restart();  //3
        setupModule();
      }
    } else {
      SerialMon.println(F("GPRS disconnected"));
      modem.gprsDisconnect();
      SerialMon.println(F("failed to connect. Retry"));
      Serial.println("ModemRestart");
      modem.restart();  //3
      setupModule();
    }
    delay(1000);
  }
  http.stop();
  delay(1000);
  Serial.println("AT+HTTPTERM");
  SerialAT.println("AT+HTTPTERM");
}
//=================== RTC =======================//
void vSettingRTC() {
  Wire.beginTransmission(0x68);
  Wire.write(0xF);
  Wire.write(0x00);
  Wire.endTransmission();

  Wire.beginTransmission(0x68);
  Wire.write(0xF);
  Wire.write(0x00);
  Wire.endTransmission();
}
void vGetCurrentTimeRTC() {
  DateTime now = rtc.now();
  uint32_t timestampRTC = now.unixtime();
  if (timestampRTC < 1722504838) {
    uint8_t failedTime = 0;
    while (timestampRTC <= 1722504838) {
      failedTime++;
      if (failedTime == 3) {
        Serial.println("modem_restart_failedTime++>3");
        Serial.println("ModemRestart");
        modem.restart();
      } else if (failedTime == 6) {
        // ESP.restart();
      }
      vGetTimeSIM800l();
      vAssignToTimeVariable();
      rtc.adjust(DateTime(unixTime));
      DateTime now = rtc.now();
      timestampRTC = now.unixtime();
      SerialMon.print("timestampRTC:");
      SerialMon.println(timestampRTC);
      Serial.print("timestampRTC:");
      Serial.println(timestampRTC);
    }
  }
  Jam = String(now.hour(), DEC).toInt();
  te.Second = now.second();
  te.Hour = now.hour();  //11 pm
  te.Minute = now.minute();
  te.Day = now.day();
  te.Month = now.month();
  te.Year = now.year();  //- 1970; //Y2K, in seconds = 946684800UL
  unixTime = makeTime(te);
  CurrentTime = timestampRTC - 25200;
  Serial.print("CurrentTimeRTC = ");
  Serial.println(CurrentTime);
}
//===================== Function =====================//
float voltageToPercentage(float voltage) {
  if (voltage >= 3.85) {
    return 100.0;
  } else if (voltage <= 3.55) {
    return 0.0;
  } else {
    // Linearly interpolate between 3.55V and 3.85V
    return (voltage - 3.55) / (3.85 - 3.55) * 100.0;
    //100/0.3 * Voltage  + (-100/0.3 * 3.55)
  }
}
void vReadVoltageBMS() {
  SerialMon.print("fCalBatPusat : ");
  SerialMon.println(fCalBatPusat);
  unsigned long BMSADC = 0;
  unsigned long BMSOne = 0;
  for (int i = 0; i < 10; i++) {
    BMSOne = analogRead(PIN_BMS);
    BMSADC += BMSOne;
    //    SerialMon.print("BMSOne = "); SerialMon.println(BMSOne);
    delay(10);
  }
  BMSADCSampling = BMSADC / 10;
  //  VoltageBMS = BMSADCSampling / 1023;
  VoltageBMS = BMSADCSampling / 4095;
  VoltageBattery = 4.2 * VoltageBMS * fCalBatPusat;  // * 0.98;//* 0.9487;* 0.9755;
  Serial.print("VoltageBattery=");
  Serial.println(VoltageBattery);
  // BatteryPercentage = voltageToPercentage(VoltageBattery);
  // Serial.print("BatteryPercentage=");
  // Serial.println(BatteryPercentage);
}
void vReadTempBME280() {
  digitalWrite(PIN_TRIG_SIM800l_BME, HIGH);
  fTempC = bme.readTemperature();
  Serial.print("TempBMEC = ");
  Serial.print(fTempC);
  Serial.println(" *C");
  fHumidity = bme.readHumidity();
  Serial.print("Humidity = ");
  Serial.print(fHumidity);
  Serial.println(" %");
  // digitalWrite(PIN_TRIG_SIM800l_BME, LOW);
}

void printSensorData(int sensor) {
  Serial.print("fCalTempM[");
  Serial.print(sensor);
  Serial.print("]: ");
  Serial.println(fCalTempM[sensor]);

  Serial.print("fCalTempB[");
  Serial.print(sensor);
  Serial.print("]: ");
  Serial.println(fCalTempB[sensor]);

  Serial.print("fCalHumM[");
  Serial.print(sensor);
  Serial.print("]: ");
  Serial.println(fCalHumM[sensor]);

  Serial.print("fCalHumB[");
  Serial.print(sensor);
  Serial.print("]: ");
  Serial.println(fCalHumB[sensor]);

  Serial.print("fCalBatS[");
  Serial.print(sensor);
  Serial.print("]: ");
  Serial.println(fCalBatS[sensor]);
}

void vPrepareDataRTC(int sensor, unsigned long epochtime, int info) {
  Serial.print("sensor = ");
  Serial.println(sensor);
  // printSensorData(sensor);
  char DataSaveAddServer[120];
  // sprintf(DataSaveAddServer, "%d,%lu,%d,%d,%.2f,%.2f,%.2f,%.2f,%.2f,%d", info, epochtime, iTimePeriodicSensor, iTotalNode, fCalTempM[sensor], fCalTempB[sensor], fCalHumM[sensor], fCalHumB[sensor], fCalBatS[sensor], iRSSIDisplay);
  sprintf(DataSaveAddServer, "%d,%lu,%d,%.4f,%.4f,%.4f,%.4f,%.4f,%.4f,%.4f,%.4f,%.4f", info, epochtime, iTimePeriodicSensor, fCalTempM[sensor], fCalTempB[sensor], fCalHumM[sensor], fCalHumB[sensor],
  fCalVeloM[sensor], fCalVeloB[sensor], fCalPresM[sensor], fCalPresB[sensor],  fCalBatS[sensor]);

  Serial.println(DataSaveAddServer);
  for (int i = 0; i < strlen(DataSaveAddServer); i++) {
    data[i] = DataSaveAddServer[i];
    //    Serial.print(data[i]);
    //    Serial.print(" ");
  }
}

void vSendDataViaLoRa(int SERVER) {
  if (manager.sendtoWait(data, sizeof(data), SERVER) == RH_ROUTER_ERROR_NONE) {
    Serial.println("sendtoWait ok");
    Serial.println("Data Sudah Terkirim");
  }
}
void vReceiveDataLoRa() {
  uint8_t len = sizeof(ibuf);
  uint8_t from;
  if (bFeedbackWebReady == 1){
    if (manager.recvfromAck(ibuf, &len, &from)) {
      bAdaDataBaruMasuk = 1;
      Serial.print("data alat sensor ke-");
      Serial.print(from);
      Serial.print(": ");
      Serial.print((char*)ibuf);
      Serial.print(" rssi: ");
      Serial.println(driver.lastRssi());
      iRSSIDisplay = driver.lastRssi();
      Serial.println(" ");
      // vParsingData(ibuf, len);
      vParsingDataAndSaveCSV(ibuf, len);
      //     Send a reply back to the originator client
      //     KIRIM DATA JAM Berupa Epochtime
      unsigned long TimeSendUpdate = TimeUpdate;
      vPrepareDataRTC(from - 1, TimeSendUpdate, 200);
      if (manager.sendtoWait(data, sizeof(data), from) != RH_ROUTER_ERROR_NONE)
        Serial.println("sendtoWait failed");
    }
  }
}
void vDeepSleep() {
  esp_sleep_enable_timer_wakeup(TIME_TO_SLEEP * uS_TO_S_FACTOR);
  Serial.println("Setup ESP32 to sleep for every " + String(TIME_TO_SLEEP) + " Seconds");
  Serial.println("Going to sleep now");
  delay(1000);
  Serial.flush();
  esp_deep_sleep_start();
}
void vGetTimeRTC() {
  // Serial.print("Waktu RTC sekarang: ");
  DateTime now = rtc.now();
  uint32_t timestampRTC = now.unixtime();
  // Offset for GMT+7 in seconds
  // const int gmtOffset = 25200;
  // Calculate GMT+7 time
  // DateTime gmtPlus7 = now + TimeSpan(gmtOffset);
  // CurrentTime = timestampRTC;
  char formattedDateTime[20];
  sprintf(formattedDateTime, "%04d-%02d-%02d %02d:%02d:%02d", now.year(), now.month(), now.day(), now.hour(), now.minute(), now.second());
  // sprintf(formattedDateTime, "%04d-%02d-%02d %02d:%02d:%02d", gmtPlus7.year(), gmtPlus7.month(), gmtPlus7.day(), gmtPlus7.hour(), gmtPlus7.minute(), gmtPlus7.second());
  sTimeUpdate = String(formattedDateTime);
  // Serial.println(sTimeUpdate);
}
void vGetTimeRTCSDCARD() {
  // Serial.print("Waktu RTC sekarang: ");
  // DateTime now = rtc.now();
  // CurrentTime = now.unixtime();
  char formattedDateTime[20];
  sprintf(formattedDateTime, "%04d-%02d-%02d %02d:%02d:%02d", currentYear, currentMonth, currentDay, currentHour, currentMinute, currentSecond);
  sTimeUpdate = String(formattedDateTime);
  // Serial.println(sTimeUpdate);
}
void vParsingData(uint8_t *data, size_t len) {
  // Ubah array byte menjadi string
  String dataString = "";
  for (size_t i = 0; i < len; i++) {
    dataString += (char)data[i];
  }
  int jenis_sensor_new = dataString.substring(0, dataString.indexOf(",")).toInt();
  if (jenis_sensor_new != 0 && jenis_sensor_new <= iTotalNode) {
    dataString = dataString.substring(dataString.indexOf(",") + 1);
    uint32_t waktu_epochtime = dataString.substring(0, dataString.indexOf(",")).toInt();
    dataString = dataString.substring(dataString.indexOf(",") + 1);
    float suhu_new = dataString.substring(0, dataString.indexOf(",")).toFloat();
    dataString = dataString.substring(dataString.indexOf(",") + 1);
    float kelembaban_new = dataString.substring(0, dataString.indexOf(",")).toFloat();
    dataString = dataString.substring(dataString.indexOf(",") + 1);
    float baterai_new = dataString.substring(0, dataString.indexOf(",")).toFloat();
    dataString = dataString.substring(dataString.indexOf(",") + 1);
    int rssi = dataString.toInt();  // Ambil nilai RSSI

    // Masukkan data baru ke indeks pertama
    jenis_sensor[jenis_sensor_new][1] = jenis_sensor_new;
    suhu[jenis_sensor_new][1] = suhu_new;
    kelembaban[jenis_sensor_new][1] = kelembaban_new;
    waktu[jenis_sensor_new][1] = waktu_epochtime;
    baterai[jenis_sensor_new][1] = baterai_new;
    signalrssi[jenis_sensor_new][1] = rssi;
    // vCheckCondition();

    // Tampilkan hasil parsing
    Serial.print("Sensor: " + String(jenis_sensor_new));
    Serial.print(", WaktuEpochtime: " + String(waktu_epochtime));
    Serial.print(", Suhu: " + String(suhu_new));
    Serial.print(", Kelembaban: " + String(kelembaban_new));
    Serial.print(", Baterai: " + String(baterai_new, 2));  // Menampilkan dua angka di belakang koma
    Serial.println(", signal: " + String(rssi));
  }
  else {
    Serial.print("Data Dari Sensor =");
    Serial.println(jenis_sensor_new);
  }
}
void vCopyFile( const char* sourceFile , const char* targetFile){
  // // Nama file sumber dan tujuan
  // const char* sourceFile = "/source.txt";
  // const char* targetFile = "/target.txt";
  // Membuka file sumber (file yang akan dicopy)
  File src = LittleFS.open(sourceFile, "r");
  if (!src) {
    Serial.println("Failed to open source file for reading");
    return;
  }
  // Membuka file tujuan (file yang akan diappend)
  File target = LittleFS.open(targetFile, "a"); // Mode append
  if (!target) {
    Serial.println("Failed to open target file for appending");
    src.close();
    return;
  }
  // Menyalin konten dari sumber ke tujuan
  while (src.available()) {
    char c = src.read();
    target.write(c);
  }
  // Tutup kedua file
  src.close();
  target.close();
  Serial.println("File copy and append complete");
}
void vSaveDataToLittleFS(const char *DataSave) {
  vSetupLittleFS();
  snprintf(fileName, sizeof(fileName), "Tambang_%04d-%02d-%02d.csv", currentYear,currentMonth,currentDay);
  snprintf(fileLoc, sizeof(fileLoc), "/Tambang_%04d-%02d-%02d.csv", currentYear,currentMonth,currentDay);
  Serial.println(fileLoc);
  Serial.println(DataSave);
  if (readFile(LittleFS,fileLoc)) {
    appendFile(LittleFS,fileLoc,DataSave);
  }
  else {
    // writeFile(LittleFS,fileLoc,"");
    appendFile(LittleFS,fileLoc,DataSave);
  }
}
void vParsingDataAndSaveCSV(uint8_t *data, size_t len){
  Serial.println("vParsingDataAndSaveCSV");
  // Ubah array byte menjadi string
  String dataString = "";
  for (size_t i = 0; i < len; i++) {
    dataString += (char)data[i];
  }
  int jenis_sensor_new = dataString.substring(0, dataString.indexOf(",")).toInt();
  if (jenis_sensor_new != 0 && jenis_sensor_new <= 100) {
    Serial.print("Data Dari Sensor = ");
    Serial.println(jenis_sensor_new);
    String dataStringEpochTime = dataString.substring(dataString.indexOf(",") + 1);
    uint32_t waktu_epochtime = dataStringEpochTime.substring(0, dataStringEpochTime.indexOf(",")).toInt();
    Serial.print("waktu_epochtime = ");
    Serial.println(waktu_epochtime);
    Serial.print("TimeUpdate = ");
    Serial.println(TimeUpdate - 900);
    if (waktu_epochtime < TimeUpdate - 900 || waktu_epochtime > TimeUpdate){ // dibawah 15 menit dari waktu sekarang
      // data jangan di save tetapi kirim balilkan datanya saja
      Serial.println("(waktu_epochtime < TimeUpdate - 900 )");
    }
    else {
      Serial.print("Data Dari Sensor =");
      Serial.print(jenis_sensor_new);
      Serial.print(", Data : ");
      Serial.println(dataString.c_str());
      bLoraSudahSelesaiMenulis = 0;
      vSaveDataToLittleFS(dataString.c_str());
      bLoraSudahSelesaiMenulis = 1;
    }
    if (bWebSerialON) {
      WebSerial.print("Data Dari Sensor =");
      WebSerial.print(jenis_sensor_new);
      WebSerial.print(", Data : ");
      WebSerial.println(dataString.c_str());
    }
  }
  else {
    Serial.print("Data Dari Repeater =");
    Serial.println(jenis_sensor_new);
    dataString = dataString.substring(dataString.indexOf(",") + 1);
    float baterai_new = dataString.substring(0, dataString.indexOf(",")).toFloat();
    dataString = dataString.substring(dataString.indexOf(",") + 1);
    int rssi = dataString.toInt();  // Ambil nilai RSSI
    char DataRepeater[100];
    sprintf(DataRepeater, "%d,%lu,%.2f,nan,nan,nan,nan,nan,%d\n", jenis_sensor_new,TimeUpdate,baterai_new,rssi);  // v5.3.1
    vSaveDataToLittleFS(DataRepeater);
    if (bWebSerialON) {
      WebSerial.print("Data Dari Repeater =");
      WebSerial.print(jenis_sensor_new);
      WebSerial.print(". Data : ");
      WebSerial.println(dataString.c_str());
    }
  }
}

//====== SDCARD function ===========//
void deleteOldData() {
  // DateTime now = rtc.now();
  char formattedDateTime[30];
  // sprintf(formattedDateTime, "%04d-%02d-%02d.txt", currentDay, currentMonth, currentYear);
  // String currentFilename = String(formattedDateTime) + ".txt";
  DateTime thirtyDaysAgo = currentNow - TimeSpan(30, 0, 0, 0);  // Mengurangi 30 hari dari waktu sekarangvSaveDataToSDCard
  // Mencari file-file yang harus dihapus
  for (int i = 0; i < 30; i++) {
    thirtyDaysAgo = thirtyDaysAgo - TimeSpan(1, 0, 0, 0);  // Mengurangi satu hari
    sprintf(formattedDateTime, "/Tambang_%04d-%02d-%02d.csv", thirtyDaysAgo.year(), thirtyDaysAgo.month(), thirtyDaysAgo.day());
    String oldFilename = String(formattedDateTime);
    // Menghapus file jika ada
    if (LittleFS.exists(oldFilename)) {
      LittleFS.remove(oldFilename);
      Serial.println("Old data deleted: " + oldFilename);
    }
  }
}
void vConvertTimeToString() {
  // Serial.print("Waktu RTC sekarang: ");
  // DateTime now = rtc.now();
  // CurrentTime = now.unixtime();
  char formattedDateTime[30];
  sprintf(formattedDateTime, "%04d-%02d-%02d %02d:%02d:%02d", currentYear, currentMonth, currentDay, currentHour, currentMinute, currentSecond);
  sTimeUpdate = String(formattedDateTime);
}
void vSaveDataToSDCard() {
  // vGetTimeRTC();
  // vInitSDCard();
  vSetupLittleFS();
  // vConvertTimeToString();
  char filename[64] = "";
  snprintf(filename, sizeof(filename), "/Tambang_%04d-%02d-%02d.csv", currentYear,currentMonth,currentDay);
  char DataSave[256];
  sprintf(DataSave, "%s,%.2f,%.2f,%.2f,%d,%s,%.2f,%.2f,%.2f,%d,%s,%.2f,%.2f,%.2f,%d,%s\n", sTimeUpdate.c_str(), suhu[1][1], kelembaban[1][1], baterai[1][1], signalrssi[1][1], Kondisi[1].c_str(), suhu[2][1], kelembaban[2][1], baterai[2][1], signalrssi[2][1], Kondisi[2].c_str(), suhu[3][1], kelembaban[3][1], baterai[3][1], signalrssi[3][1], Kondisi[3].c_str());
  Serial.println(filename);
  Serial.println(DataSave);
  if (readFile(LittleFS,filename)) {
    appendFile(LittleFS,filename,DataSave);
    // vSDCard_TrigOff();
  } else {
    writeFile(LittleFS,filename,"Time,1.Temperature(C),1.Humudity(%),1.Baterai(V),1.Kondisi,2.Temperature(C),2.Humudity(%),2.Baterai(V),2.Signal(rssi),2.Kondisi,3.Temperature(C),3.Humudity(%),3.Baterai(V),3.Signal(rssi),3.Kondisi\n");
    appendFile(LittleFS,filename,DataSave);
    // vSDCard_TrigOff();
  }
  // Menghapus data yang lebih dari 30 hari
  if (currentDay != Last_currentDay){
    Last_currentDay = currentDay;
    Serial.println("deleteOldData");
    deleteOldData();
  }
  // Serial.println("vSDCard_TrigOff");
  // vSDCard_TrigOff();
  // vLoRa_On();
}
//====== Post Sim800l ============//
void vPrintArray(int sensor) {
  // Serial print nilai suhu, kelembaban, dan baterai
  for (int i = 1; i <= 3; ++i) {
    Serial.print("Suhu[");
    Serial.print(sensor);
    Serial.print("][");
    Serial.print(i);
    Serial.print("]: ");
    Serial.println(suhu[sensor][i], 2);

    Serial.print("Kelembaban[");
    Serial.print(sensor);
    Serial.print("][");
    Serial.print(i);
    Serial.print("]: ");
    Serial.println(kelembaban[sensor][i], 2);

    Serial.print("Baterai[");
    Serial.print(sensor);
    Serial.print("][");
    Serial.print(i);
    Serial.print("]: ");
    Serial.println(baterai[sensor][i], 2);
    Serial.println();  // Tambahkan baris kosong untuk pemisah
  }
}

// void vRenameLittleFS(const char *Oldfile, const char *Newfile){
//   if (LittleFS.exists(Oldfile)) {
//     Serial.println("Renaming file...");
//     // Rename file from "/oldfile.txt" to "/newfile.txt"
//     if (LittleFS.rename(Oldfile, Newfile)) {
//       Serial.println("File renamed successfully");
//     } else {
//       Serial.println("Failed to rename file");
//     }
//   } 
//   else {
//     Serial.println("File /oldfile.txt does not exist");
//   }
// }
void vRenameLittleFS(const char *Oldfile, const char *Newfile) {
  // Cek apakah file lama ada
  if (LittleFS.exists(Oldfile)) {
    Serial.println("Mengganti nama file...");
    
    // Ganti nama file dari Oldfile ke Newfile
    if (LittleFS.rename(Oldfile, Newfile)) {
      Serial.println("Nama file berhasil diganti.");
      
      // Cek apakah file baru berhasil dibuat
      if (LittleFS.exists(Newfile)) {
        Serial.println("File baru ada setelah penggantian nama.");
      } else {
        Serial.println("File baru tidak ada setelah penggantian nama.");
      }

      // Cek apakah file lama masih ada
      if (!LittleFS.exists(Oldfile)) {
        Serial.println("File lama sudah tidak ada.");
      } else {
        Serial.println("File lama masih ada (seharusnya sudah tidak ada).");
      }
      
    } else {
      Serial.println("Gagal mengganti nama file.");
    }
  } 
  else {
    Serial.print("File ");
    Serial.print(Oldfile);
    Serial.println(" tidak ditemukan.");
  }
}

void performPost() {
  vBME_SIM_TrigOn();
  // vSetupLittleFS();
  char fileName[80] = "";
  char fileLoc[80] = "";
  snprintf(fileName, sizeof(fileName), "Tambang_%04d-%02d-%02d.csv", currentYear,currentMonth,currentDay);
  snprintf(fileLoc, sizeof(fileLoc), "/Tambang_%04d-%02d-%02d.csv", currentYear,currentMonth,currentDay);
  char fileNameUpload[80] = "";
  char fileLocUpload[80] = "";
  snprintf(fileNameUpload, sizeof(fileNameUpload), "Up_Tambang_%04d-%02d-%02d.csv", currentYear,currentMonth,currentDay);
  snprintf(fileLocUpload, sizeof(fileLocUpload), "/Up_Tambang_%04d-%02d-%02d.csv", currentYear,currentMonth,currentDay);
  bDisplayPeriodic = 1;
  Serial.println("performPost");
  Serial.print("fileName=");
  Serial.println(fileName);
  Serial.print("fileLoc=");
  Serial.println(fileLoc);
  Serial.print("fileNameUpload=");
  Serial.println(fileNameUpload);
  Serial.print("fileLocUpload=");
  Serial.println(fileLocUpload);
  char DataPusat[150]; // v5.3.1
  sprintf(DataPusat, "0,%lu,%.2f,%.2f,%.2f,nan,nan,nan,%d\n", TimeUpdate,VoltageBattery,fTempC,fHumidity,iRSSIDisplay); // v5.3.1
  vSaveDataToLittleFS(DataPusat);  // v5.3.1
  //===================================//
  /*
  3. Jika gagal copy dari line ke 2 ke dalam file Asli baru
  (catatan jika file belum ada langsung rename file)
  (jika file sudah ada baru copy dari line ke 2)
  */
  bAdaDataBaruMasuk = 0;
  Serial.println("bAdaDataBaruMasuk = 0;");
  String sCRCFile = vCheckCRCfile(fileLoc,10000);
  Serial.print("sCRCFile = ");
  Serial.println(sCRCFile);
  vRenameLittleFS(fileLoc,fileLocUpload);
  Serial.println("vRenameLittleFS");

  if (vPostDataPeriodicCSV(fileLocUpload, fileNameUpload) == 200) {
    Serial.println("BERHASIL POST");
    if (bWebSerialON) {
      WebSerial.println("BERHASIL POST");
    }
    WebSerial.println("BERHASIL POST");
    bSudahWaktunyaPost = 0;
    postRetryCount = 0;  // Reset retry count on success
    CounterTunggu1m = 0;
    // vBME_SIM_TrigOff();
    deleteData(fileLocUpload);
    bDisplayPeriodic = 0;
    SudahProsesPost = 1;
    SudahBerhasil = 0;
    vUpdateTimeFromGPRS();
  } else {
    postRetryCount++;
    if (postRetryCount >= 1) {
      if (bWebSerialON) {
        WebSerial.println("GAGAL POST setelah 1 kali percobaan");
      }
      Serial.println("GAGAL POST setelah 1 kali percobaan");
      bSudahWaktunyaPost = 0;  // Stop trying after 3 failures
      postRetryCount = 0;      // Reset retry count
      CounterTunggu1m = 0;
      // vBME_SIM_TrigOff();
      bDisplayPeriodic = 0;
      while (bAdaDataBaruMasuk > 0 ){
        if (bLoraSudahSelesaiMenulis){
          vCopyFile(fileLocUpload,fileLoc);
          //CopyFile asli ke file upload (ada pengecekan apakah file asli sudah)
          bAdaDataBaruMasuk = 0;
        }
      }
      
      deleteData(fileLoc);
      vRenameLittleFS(fileLocUpload, fileLoc);
      //delet file asli (tambahkan bloking)
      //lalu rename file upload menjadi file asli
    }
  }
}
// void performPost_Backup() {
//   vBME_SIM_TrigOn();
//   // vSetupLittleFS();
  
//   char fileNameRaw[80] = "";
//   char fileLocRaw[80] = "";
//   snprintf(fileNameRaw, sizeof(fileNameRaw), "Tambang_%04d-%02d-%02d.csv", currentYear,currentMonth,currentDay);
//   snprintf(fileLocRaw, sizeof(fileLocRaw), "/Tambang_%04d-%02d-%02d.csv", currentYear,currentMonth,currentDay);
//   bDisplayPeriodic = 1;
//   Serial.println("performPost");
//   Serial.print("fileName=");
//   Serial.println(fileName);
//   Serial.print("fileLoc=");
//   Serial.println(fileLoc);
//   char DataPusat[150]; // v5.3.1
//   sprintf(DataPusat, "0,%lu,%.2f,%.2f,%.2f,nan,nan,nan,%d\n", TimeUpdate,VoltageBattery,fTempC,fHumidity,iRSSIDisplay); // v5.3.1
//   vSaveDataToLittleFS(DataPusat);  // v5.3.1
//   // if (vPostDataPeriodicCSV("/Tambang_2024-08-26.csv", "Tambang_2024-08-26.csv") == 200) {
//   if (vPostDataPeriodicCSV(fileLoc, fileName) == 200) {
//     Serial.println("BERHASIL POST");
//     if (bWebSerialON) {
//       WebSerial.println("BERHASIL POST");
//     }
//     WebSerial.println("BERHASIL POST");
//     bSudahWaktunyaPost = 0;
//     postRetryCount = 0;  // Reset retry count on success
//     CounterTunggu1m = 0;
//     // vBME_SIM_TrigOff();
//     deleteData(fileLoc);
//     bDisplayPeriodic = 0;
//     SudahProsesPost = 1;
//     SudahBerhasil = 0;
//     vUpdateTimeFromGPRS();
//   } else {
//     postRetryCount++;
//     if (postRetryCount >= 1) {
//       if (bWebSerialON) {
//         WebSerial.println("GAGAL POST setelah 1 kali percobaan");
//       }
//       Serial.println("GAGAL POST setelah 1 kali percobaan");
//       bSudahWaktunyaPost = 0;  // Stop trying after 3 failures
//       postRetryCount = 0;      // Reset retry count
//       CounterTunggu1m = 0;
//       // vBME_SIM_TrigOff();
//       bDisplayPeriodic = 0;
//     }
//   }
// }
void vWebSerial(){
  WiFi.softAP(ssid, password);
  // Once connected, print IP
  Serial.print("IP Address: ");
  Serial.println(WiFi.softAPIP());
  Aserver.on("/", HTTP_GET, [](AsyncWebServerRequest *request) {
    request->send(200, "text/plain", "Hi! This is WebSerial demo. You can access webserial interface at http://" + WiFi.softAPIP().toString() + "/webserial");
  });
  // WebSerial is accessible at "<IP Address>/webserial" in browser
  WebSerial.begin(&Aserver);
  /* Attach Message Callback */
  WebSerial.onMessage([&](uint8_t *data, size_t len) {
    Serial.printf("Received %u bytes from WebSerial: ", len);
    Serial.write(data, len);
    Serial.println();
    WebSerial.println("Received Data...");
    String d = "";
    for(size_t i=0; i < len; i++){
      d += char(data[i]);
    }
    WebSerial.println(d);
  });
  // Start server
  Aserver.begin();
}

void vCheckCondition(){
  Serial.print("CurrentTime =");
  Serial.println(CurrentTime);
  Serial.print("iTimePeriodicSensor * 60 * 2 =");
  Serial.println(iTimePeriodicSensor * 60 * 2);
  for (int i = 1; i <= 3; i++) {
    Serial.print("waktu[");
    Serial.print(i);
    Serial.print("]=");
    Serial.println(waktu[i][1]);
    if (TimeUpdate - waktu[i][1] > (iTimePeriodicSensor * 60 * 2)) {
      Kondisi[i] = "OFF";
    } else {
      Kondisi[i] = "ON";
    }
    Serial.print("Kondisi[");
    Serial.print(i);
    Serial.print("]=");
    Serial.println(Kondisi[i]);
  }
}
void vFunctionGetBatRepeater(){
  if (currentHour != Last_Jam) {
    // Serial.println("currentHour != Last_Jam");
    if (SudahProsesPost && !SudahBerhasil){
      if (currentHour < 19){
        Serial.print("AmbilData Jam = ");
        Serial.println(currentHour);
        vGetBatRepater(currentHour);
        if (CounterFailed >= 3){
          SudahBerhasil = 1;
          Serial.print("currentHour = ");
          Serial.println(currentHour);
          Last_Jam = currentHour;
          Serial.print("Last_Jam = ");
          Serial.println(Last_Jam);
          SudahProsesPost = 0;
          CounterFailed = 0;
        }
      }
      else {
        Serial.println("Skip get bat repeater");
        Last_Jam = currentHour;
        SudahProsesPost = 0;
        SudahBerhasil = 1;
      }
    }
  }
}
void vFunctionGetBatRepeater2(){
  if (currentHour != Last_Jam) {
    // Serial.println("currentHour != Last_Jam");
    if (SudahProsesPost && !SudahBerhasil){
      if (currentHour < 21){
        // if (currentHour > 10){
          // Serial.print("AmbilData Repeater = ");
          // Serial.println(currentHour - 10);
          // vGetBatRepater(currentHour - 10);
        // }
        // else {
          Serial.print("AmbilData Repeater = ");
          Serial.println(currentHour);
          vGetBatRepater(currentHour);
        // }
        if (CounterFailed >= 3){
          SudahBerhasil = 1;
          Serial.print("currentHour = ");
          Serial.println(currentHour);
          Last_Jam = currentHour;
          Serial.print("Last_Jam = ");
          Serial.println(Last_Jam);
          SudahProsesPost = 0;
          CounterFailed = 0;
        }
      }
      else {
        Serial.println("Skip get bat repeater");
        Last_Jam = currentHour;
        SudahProsesPost = 0;
        SudahBerhasil = 1;
      }
    }
  }
}

void vUpdateTimeFromGPRS(){
  vGetCurrentTime();
  rtc.adjust(DateTime(unixTime));
  DateTime now = rtc.now();
  uint32_t timestampRTC = now.unixtime();
  Serial.print("1.timestampRTC:");
  Serial.println(timestampRTC);
}

//========================== 4G ============================//

String modelResponse = "";

bool tryDetectModule(long baud, unsigned long timeoutMs) {
  Serial.print("Mencoba baudrate: ");
  Serial.println(baud);

  flushSerialAT();
  SerialAT.begin(baud);
  delay(100);

  flushSerialAT();




  unsigned long startTime = millis();
  while (millis() - startTime < timeoutMs) {
    flushSerialAT();

    SerialAT.println("AT+CGMM");
    delay(100);


    String resp;
    unsigned long timeStart = millis();
    while (millis() - timeStart < 1000) {
      while (SerialAT.available()) {
        char c = SerialAT.read();
        resp += c;
      }
    }

    Serial.println(resp);

    if (resp.indexOf("OK") >= 0 && resp.length() > 6) {
      modelResponse = extractModelFromCGMM(resp);
      return true;
    }
  }

  return false;
}
void flushSerialAT() {
  while (SerialAT.available()) SerialAT.read();
}
String extractModelFromCGMM(String response) {
  response.replace("\r", "");
  response.trim();

  int okIndex = response.indexOf("OK");
  if (okIndex == -1) return "";

  String beforeOK = response.substring(0, okIndex);
  beforeOK.trim();

  int lastLine = beforeOK.lastIndexOf('\n');
  String model = beforeOK.substring(lastLine + 1);
  model.trim();

  return model;
}
void vCheckCREGLte() {

  // lteConnect();
  int16_t sq;
  SerialMon.print("Wait for the modem to register with the network.");
  Serial.println("vCheckCREG___");
  

  RegStatus status = REG_NO_RESULT;
  int xi = 1;
  // timerAlarmWrite(My_timer, 1000000, true);  // creg blinking
  while ((status == REG_NO_RESULT || status == REG_SEARCHING || status == REG_UNREGISTERED) && xi < 25) {
    status = modem.getRegistrationStatus();
    switch (status) {
      case REG_UNREGISTERED:
      case REG_SEARCHING:
        sq = modem.getSignalQuality();
        SerialMon.printf("[%lu] Signal Quality:%d\n", millis() / 1000, sq);
        delay(1000);
        if (xi % 25 == 0) {
          SerialMon.println(F("modem.restart() vCheckCREG"));
          modem.restart();
        }
        break;
      case REG_DENIED:
        SerialMon.println("Network registration was rejected, please check if the APN is correct");
        return;
      case REG_OK_HOME:
        SerialMon.println("Online registration successful");
        // timerAlarmWrite(My_timer, 3000000, true);  // creg OK blinking
        break;
      case REG_OK_ROAMING:
        SerialMon.println("Network registration successful, currently in roaming mode");
        break;
      default:
        SerialMon.printf("Registration Status:%d\n", status);
        delay(1000);
        break;
    }
    xi++;
  }

  SerialMon.println();
  SerialMon.printf("Registration Status:%d\n", status);
}
void setupModule() {
  if (modemA7670RTC) {
    modem.init();
    // if (modem.isGprsConnected()) {
      SerialMon.println("GPRSconnected");
      
      bAPNfail = 0;
    // } else {
      // vCheckCREG();
      vCheckCREGLte();
      Serial.println("SetupModule");
      
      if (!lteConnect()) {
        SerialMon.println("APNfail");
        
        bAPNfail = 1;
      } else {
        SerialMon.println(F("GPRS config OK"));
        
        bAPNfail = 0;
      }
    // }
    if (!bAPNfail) {
      SerialMon.println(F("Performing HTTPS GET request... "));
       
      http.connectionKeepAlive();  // Currently, this is needed for HTTPS
    }

  } else {
    modemSim800L.init();
    if (modemSim800L.isGprsConnected()) {
      SerialMon.println("GPRSconnected");
      
      bAPNfail = 0;
    } else {
      vCheckCREG();
      Serial.println("SetupModule");
      
      if (!gprsConnectNew(apn, gprsUser, gprsPass)) {
        SerialMon.println("APNfail");
        
        bAPNfail = 1;
      } else {
        SerialMon.println(F("GPRS config OK"));
        bAPNfail = 0;
      }
    }
    if (!bAPNfail) {
      SerialMon.println(F("Performing HTTPS GET request... "));
      httpSim800L.connectionKeepAlive();  // Currently, this is needed for HTTPS
    }
  }
}
bool lteConnect() {
  SimStatus sim = SIM_ERROR;
  while (sim != SIM_READY) {
    sim = modem.getSimStatus();
    switch (sim) {
      case SIM_READY:
        Serial.println("SIM card online");
        break;
      case SIM_LOCKED:
        Serial.println("The SIM card is locked. Please unlock the SIM card first.");
        // const char *SIMCARD_PIN_CODE = "123456";
        // modem.simUnlock(SIMCARD_PIN_CODE);
        break;
      default:
        break;
    }
    delay(1000);
  }

  if (!modem.setNetworkMode(MODEM_NETWORK_AUTO)) {
    Serial.println("Set network mode failed!");
  }
  String mode = modem.getNetworkModes();
  Serial.print("Current network mode : ");
  Serial.println(mode);

  Serial.printf("Set network apn : %s\n", apn);
  modem.sendAT(GF("+CGDCONT=1,\"IP\",\""), apn, "\"");
  if (modem.waitResponse() != 1) {
    Serial.println("Set network apn error !");
  }

  vCheckCREGLte();
  // ga ada CIICR
  // ga ada set DNS ? AT+CIPOPEN
  String ueInfo;
  if (modem.getSystemInformation(ueInfo)) {
    Serial.print("Inquiring UE system information:");
    Serial.println(ueInfo);
  }

  if (!modem.setNetworkActive()) {
    Serial.println("Enable network failed!");
  }


  delay(5000);


  String ipAddress = modem.getLocalIP();
  Serial.print("Network IP:");
  Serial.println(ipAddress);

  return true;
}



//========================== SETUP ============================//
void setup() {
  Serial.begin(115200);
  Serial.println(" ");
  Serial.println("Alat ON");
  Serial.print("Firmware Version: ");
  Serial.println(OLD_LAST_VERSION);
  Serial.print("bFeedbackWebReady: ");
  Serial.println(bFeedbackWebReady);
  vPinModeSetup();
  Serial.print("bStartTaksLoRa =");
  Serial.println(bStartTaksLoRa);
  vEEPROMRead();
  vSetBDataNode();
  esp_task_wdt_init(30, false);
  // SPI.begin(LORA_SCK, LORA_MISO, LORA_MOSI, LORA_CS);
  //======Ambil data tegangan baterai
  vReadVoltageBMS();
  vOled_TrigOn();
  vInitOled();
  //=======Nyalakan SIM800L
  // vSetupSim800l();
  
  if (tryDetectModule(115200, 15000)) {
    // detectedBaud = 19200;
    Serial.println("Modul terdeteksi @115200");
  } else if (tryDetectModule(19200, 15000)) {
    // detectedBaud = 115200;
    Serial.println("Modul terdeteksi @19200");
  } else {
    Serial.println("Modul tidak merespons pada kedua baudrate");
  }

  if (modelResponse != "") {
    Serial.print("Model: ");
    Serial.println(modelResponse);

    if (modelResponse.indexOf("SIM") >= 0) {
      Serial.println("Terdeteksi: SIM800 series");
      modemA7670RTC = false;
    } else if (modelResponse.indexOf("A76") >= 0) {
      Serial.println("Terdeteksi: A7670 series");
      modemA7670RTC = true;
    } else {
      Serial.println("Terdeteksi model tidak dikenal");
    }
    flushSerialAT();
  }


  vBME_SIM_TrigOn();
  vInitBME280();
  vReadTempBME280();
  SerialMon.println("bisFirstTrunedOn");
  vInitRTC();
  if (bGetTimeSim800l) {
    vGetCurrentTime();
    rtc.adjust(DateTime(unixTime));
    DateTime now = rtc.now();
    uint32_t timestampRTC = now.unixtime();
    Serial.print("1.timestampRTC:");
    Serial.println(timestampRTC);
  }
  vSettingRTC();
  vGetCurrentTimeRTC();
  vGetTimeRTC();
  vSetupLittleFS();
  // deleteData("/Tambang_2024-10-11.csv");
  // deleteData("/Up_Tambang_2024-10-11.csv");
  Serial.println("Selesai Delete");
  DateTime now = rtc.now();
  uint32_t timestampRTC = now.unixtime();
  Last_TimeUpdate = timestampRTC - 25200;
  Serial.print("2.timestampRTC:");
  Serial.println(timestampRTC);
  // vBME_SIM_TrigOff();
  // vSDCard_TrigOff();
  currentHour = now.hour();
  Last_currentHour = currentHour;
  xTaskCreatePinnedToCore(
    TaskSendData,   /* Task function. */
    "TaskSendData",     /* name of task. */
    30480,       /* Stack size of task */
    NULL,        /* parameter of the task */
    1,           /* priority of the task */
    NULL,      /* Task handle to keep track of created task */
    0);          /* pin task to core 0 */                  
  xTaskCreatePinnedToCore(
    TaskLoRa,   /* Task function. */
    "TaskLoRa",     /* name of task. */
    10000,       /* Stack size of task */
    NULL,        /* parameter of the task */
    3,           /* priority of the task */
    NULL,      /* Task handle to keep track of created task */
    1);          /* pin task to core 1 */
  xTaskCreatePinnedToCore(
    TaskDisplay,   /* Task function. */
    "TaskDisplay",     /* name of task. */
    10096,       /* Stack size of task */
    NULL,        /* parameter of the task */
    2,           /* priority of the task */
    NULL,      /* Task handle to keep track of created task */
    0);          /* pin task to core 1 */
  xTaskCreatePinnedToCore(
    TaskRTC,   /* Task function. */
    "TaskRTC",     /* name of task. */
    3000,       /* Stack size of task */
    NULL,        /* parameter of the task */
    3,           /* priority of the task */
    NULL,      /* Task handle to keep track of created task */
    0);          /* pin task to core 1 */
}

void loop() {

}

void TaskSendData( void * pvParameters ){
  (void) pvParameters;
  TickType_t xLastWakeTime;
  const TickType_t xFrequency = 1000/ portTICK_PERIOD_MS;
  xLastWakeTime = xTaskGetTickCount ();
  int Counter;
  DateTime now = rtc.now();
  currentNow = rtc.now();
  uint32_t timestampRTC = now.unixtime();
  TimeUpdate = timestampRTC - 25200;
  currentHour = now.hour();
  currentMinute = now.minute();
  currentYear = now.year();
  currentMonth = now.month();
  currentDay = now.day();
  currentSecond = now.second();
  snprintf(fileName, sizeof(fileName), "Tambang_%04d-%02d-%02d.csv", currentYear,currentMonth,currentDay);
  snprintf(fileLoc, sizeof(fileLoc), "/Tambang_%04d-%02d-%02d.csv", currentYear,currentMonth,currentDay);
  bSudahWaktunyaPost = 1;
  for(;;){
    if (!bOTAStart) {
      if (bSudahWaktunyaPost) {
        CounterTunggu1m++;
        if (CounterTunggu1m < 3){
          vReadTempBME280();
        }
        if (CounterTunggu1m >= 20) {
          performPost();
          CounterTunggu1m = 20;
        }
      } 
      else {
        // if ((TimeUpdate - Last_TimeUpdate >= 5 * 60) && currentSecond >= 30) { //SOFI
        if ((currentMinute % 5 == 0) && (TimeUpdate - Last_TimeUpdate >= 5 * 60) && currentSecond >= 20) {
          Last_TimeUpdate = TimeUpdate;
          bSudahWaktunyaPost = 1;
          CounterTunggu1m = 0;
          Serial.println("bSudahWaktunyaPost = 1");
          if (bWebSerialON) {
            WebSerial.println("bSudahWaktunyaPost = 1");
          }
        }
      }
    }
    else {
      vBME_SIM_TrigOn();
      vUpdateOTA();
      OTAretry++;
      if (OTAretry > 2) {
        bOTAStart = 0;
      }
    }
    vTaskDelayUntil( &xLastWakeTime, xFrequency );
  }
}
void vGetBatRepater(int Repeater) {
  uint8_t dataReapter[120];
  Serial.print("Repeater = ");
  Serial.println(Repeater);
  char DataSaveAddServer[120];
  sprintf(DataSaveAddServer, "%d,%f", 200, fCalBatR[Repeater]);
  Serial.println(DataSaveAddServer);
  for (int i = 0; i < strlen(DataSaveAddServer); i++) {
    dataReapter[i] = DataSaveAddServer[i];
    //    Serial.print(data[i]);
    //    Serial.print(" ");
  }
  Repeater = Repeater + 100;
  Serial.println("TRANSMIT_MODE");
  Serial.print("Send Data Lora to Repater = ");
  Serial.println("Repeater");
  char RouterCode=manager.sendtoWait(dataReapter, sizeof(dataReapter), Repeater);
  if (RouterCode == RH_ROUTER_ERROR_NONE){
    uint8_t len = sizeof(ibuf);
    uint8_t from;
    if (manager.recvfromAckTimeout(ibuf, &len, 10000, &from)){
      Serial.print("got reply from : 0x");
      Serial.print(from, HEX);
      Serial.print(": ");
      Serial.println((char*)ibuf);
      Serial.println(driver.lastRssi());
      int iRSSIFeedback = driver.lastRssi();
      Serial.println("Data FeedBack");
      Serial.print("iRSSIFeedback = ");Serial.println(iRSSIFeedback);
      vParsingDataAndSaveCSV(ibuf, len);
      // LoRaMode = RECEIVER_MODE;
      SudahBerhasil = 1; //SOFI
      Last_Jam = currentHour;
      SudahProsesPost = 0;
      CounterFailed = 0;
    }
    else {
      Serial.println("No reply");
    }
    Serial.println("sendtoWait ok");
    Serial.println("Data Sudah Terkirim");
    // LoRaMode = RECEIVER_MODE;
  }
  else {
    Serial.println("sendtoWait failed.");
    if (RouterCode ==RH_ROUTER_ERROR_NO_ROUTE){
      Serial.println("RH_ROUTER_ERROR_NO_ROUTE");
    }
    else if (RouterCode ==RH_ROUTER_ERROR_UNABLE_TO_DELIVER){
      Serial.println("RH_ROUTER_ERROR_UNABLE_TO_DELIVER");
    }
    CounterFailed++;
    Serial.print("CounterFailed = ");
    Serial.println(CounterFailed);
  }
}
void TaskLoRa( void * pvParameters ) {
  (void) pvParameters;
  TickType_t xLastWakeTime;
  const TickType_t xFrequency = 200/ portTICK_PERIOD_MS;
  xLastWakeTime = xTaskGetTickCount ();
  int CounterLora;
   //=====Nyalakan Lora
  vLoRa_On();
  vInitLora();
  Last_Jam = 0;
  SudahBerhasil = 0;
  SudahProsesPost = 0; // dibuat 0nya ketika sudah selesai mengirim repater
  for(;;){
    if (!bOTAStart) {
      CounterLora++;
      vFunctionGetBatRepeater2();
      if (CounterLora >= 100){
        CounterLora = 0;
        Serial.println("vReceiveDataLoRa");
        if (bWebSerialON){
          WebSerial.println("vReceiveDataLoRa");
        }
      }
      vReceiveDataLoRa();
      if (bWebSerialON){
        WebSerial.loop();
      }
    }
    vTaskDelayUntil( &xLastWakeTime, xFrequency );
  }
}
void TaskDisplay( void * pvParameters ){
  (void) pvParameters;
  TickType_t xLastWakeTime;
  const TickType_t xFrequency = 1000/ portTICK_PERIOD_MS;
  xLastWakeTime = xTaskGetTickCount ();
  int CounterDisplaySerial = 0;
  bool bTahanDisplay = 0;
  bool bWifiDisplayON = 0;
  for(;;){
    // Serial.println("TaskDisplay");
    if (digitalRead(PIN_IN_OLED_BT) == 0) { //(ditekan)
      CounterOTA++;
      Serial.println(CounterOTA);
      if (CounterOTA >= 5) {
        if (!bWebSerialON && CounterOTA == 5){
          bDisplayOled = 0;
          Serial.println("WIFI ON");
          // bOTAStart = 1;
          // CounterOTA = 0;
          bWebSerialON = 1;
          vWebSerial();
        }
        else if (bWebSerialON == 1 && CounterOTA == 9){
          vDisplayText("WIFI OFF", "SERIAL");
          Serial.println("WIFI OFF");
          bWebSerialON = 0;
          WiFi.mode(WIFI_OFF);
        }
      }
      else {
        bDisplayOled = 1;
        bPrepareHomeLayout = 1;
      }
    }
    else {
      CounterOTA = 0;
    }
    if (bPrepareHomeLayout) {
      digitalWrite(PIN_TRIG_SIM800l_BME, HIGH);
      vInitBME280();
      vReadTempBME280();
      vReadVoltageBMS();
      vHOMELayout();
      bPrepareHomeLayout = 0;
    }
    if (bDisplayOled) {
      CounterDisplay++;
      if (CounterDisplay <= 10) {
        vGetTimeRTC();
        vDisplaySensor();
        bMatikanDisplay = 0;
      } else {
        if (!bDisplayPeriodic || !bDisplayMapping){
          // digitalWrite(PIN_TRIG_SIM800l_BME, LOW);
        }
        bDisplayOled = 0;
        CounterDisplay = 0;
      }
    }
    else if (bDisplayPeriodic == 1){
      // Serial.println("Try to POST Periodic");
      vDisplayText("POST", "PERIOD");
      bMatikanDisplay = 0;
    }
    else if (bWebSerialON && bWifiDisplayON == 0){
      vDisplayText("WIFI ON", "SERIAL");
      bMatikanDisplay = 0;
      bTahanDisplay = 1;
      bWifiDisplayON = 1;
    }
    else if (!bWebSerialON && bWifiDisplayON == 1){
      vDisplayText("WIFI OFF", "SERIAL");
      bMatikanDisplay = 0;
      bTahanDisplay = 1;
      bWifiDisplayON = 0;
    }
    else if (!bDisplayPeriodic && !bDisplayMapping && !bDisplayOled){
      if (!bMatikanDisplay){
        display.clearDisplay();
        display.display();
        bMatikanDisplay = 1;
      }
    }
    else {
      if (bTahanDisplay){
        CounterDisplaySerial++;
        if (CounterDisplaySerial >= 5){
          CounterDisplaySerial = 0;
          bTahanDisplay = 0;
          display.clearDisplay();
          display.display();
          bMatikanDisplay = 1;
        }
      }
    }
    vTaskDelayUntil( &xLastWakeTime, xFrequency );
  }
}
void TaskRTC( void * pvParameters ){
  (void) pvParameters;
  TickType_t xLastWakeTime;
  const TickType_t xFrequency = 1000/ portTICK_PERIOD_MS;
  xLastWakeTime = xTaskGetTickCount ();
  for(;;){
    DateTime now = rtc.now();
    currentNow = rtc.now();
    uint32_t timestampRTC = now.unixtime();
    TimeUpdate = timestampRTC - 25200;
    currentHour = now.hour();
    currentMinute = now.minute();
    currentYear = now.year();
    currentMonth = now.month();
    currentDay = now.day();
    currentSecond = now.second();
    vTaskDelayUntil( &xLastWakeTime, xFrequency );
  }
}

