
/*
  Catatan:
  1. bagaimana nanti cara mengupdate jam? sekali saja ketika awal menyala sudah cukup?
     apakah harus ada fitur update jam lewat internet melalui trigger dari hp? atau dari button
  2. bagaimana nanti cara tau lora sudah behasil mengirim atau tidak? karena sekarang menggunkan fitur deepsleep
  3. (OK) Desain Tampilan Oled nantinya bagaimana? (suhu batuan, suhu lingkungan, humidity, baterai)
  4. Nama file SDCard bagaimana? apakah data perhari yang nantinya ada 30 file (1 bulan)
  5. Pelajari cara pengiriman lora dan penerimaan lora, dan pelajari juga Mesh network cara menggunaanya
  6. KQ330 masih belum di masukin programnya

  V1.4
  - penambahan fungsi penyimpanan data pada SDCard, harus berdasarkan tgl, ketika sudah lebih dari 30 hari maka data terakhir harus di hapus, folder Data/04_04_2024

  V1.6 Penambahan Variabel EpochTime

  v1.10 Penambahan maapping lokasi dan OTA via wifi (cek porgam uv ufm)
  v1.11 Penambahana data eeprom yang nantinya di ambil dari feedback alat pusat
  v1.15.3
  - pengen ada penambahan fungsi untuk jika sudah pernah mapping jangan dlu lakukan lagi sampai 5 menit kemudian baru dibolehkan
  v.1.16 Bug setelah mapping alat tidak mengirim lagi
  
  V2.1 Perubahan
  1. Program dibuat 1 untuk semua sensor
  2. pengiriman di buat fix
  id,timeStamp,battery,temperature,humidity,velocity,pressure,signal
  3. feedback juga dibuat fix (penambahan claibrasi velocity dan pressure)

  V2.1 Perubahan
  1. penambahan tampilan velocity dan pressure


  V4.3
  1. tamabahan ketika terkirim maka di tambah 20 detik, bukan di ganti ke 20 timedeepsleepnya

  V4.5
  pembacaan while pada fungsi sensor ketika awal menyala

  v4.6
  perbaikan while
*/

#define VERSION 452
//===================== Library =====================//
#include "max6675.h"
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
#include <RHRouter.h>
#include <RHMesh.h>
#include <RH_RF95.h>
#include "TimeLib.h"
#include <esp_sleep.h>
#include <HTTPClient.h>
#include <WiFi.h>
#include <Update.h>
#include <EEPROM.h>
#include <ESPAsyncWebServer.h>
#include "IndexWeb.h"
#include <Adafruit_ADS1X15.h>
Adafruit_ADS1115 ads;  /* Use this for the 16-bit version */
//===================== Initialization =====================//
#define PIN_IN_OLED_BT 36
#define PIN_CS_THERMO 32
#define PIN_D0_THERMO 19
#define PIN_CLK_THERMO 18
#define PIN_BMS 35
#define PIN_MISO_TRIG_STEPUP 33
#define PIN_CS_LORA 25
#define PIN_RST_LORA 26
#define PIN_D0_LORA 27
#define PIN_SCK_TRIG_LORA 14
#define PIN_TRIG_OLED 12
#define PIN_MOSI_TRIG_BME_MAX 13
#define PIN_LED_INDICATOR 2
#define PIN_TRIG_SDCARD 4
#define PIN_CS_SDCARD 5
//==========>WakeUp Reason
#define TIMER 1
#define OLED 2
#define LORA 3
#define OTA 4
int WakeUpReason;
//==========>LoRa
// // mode VSPI
// // define the pins used by the transceiver module
#define LORA_MISO 19  //33//12 //19
#define LORA_MOSI 23  //13//13 //23
#define LORA_SCLK 18  //14//18
#define LORA_RST 26
#define LORA_CS 25  //32
#define LORA_DI0 27
#define SDA_2 33
#define SCL_2 32
//==========>SDCARD
File fileDataLogger;
bool StopSaveData;
bool SelesaiMencatat;
bool WaitDownload;
bool bTungguDownload = 0;
File fileChunked;
//==========>AsyncWebServer
AsyncWebServer server(80);
IPAddress newIP(192, 168, 4, 2);
int bStartWebServer = 0;
String Chart;
// In this small artifical network of 4 nodes,
#define CLIENT_ADDRESS 1
// #define SERVER_ADDRESS 2
// #define SERVER_ADDRESS 3
// #define SERVER_ADDRESS 4

#define RH_MESH_MAX_MESSAGE_LEN 100
#define RECEIVER_MODE 1
#define TRANSMIT_MODE 0


uint8_t ibuf[RH_MESH_MAX_MESSAGE_LEN];
uint8_t data[RH_MESH_MAX_MESSAGE_LEN];
RH_RF95 driver(LORA_CS, LORA_DI0);
// Class to manage message delivery and receipt, using the driver declared above
RHMesh *manager;
// RHMesh manager(driver, SERVER_ADDRESS);
bool LoRaMode = TRANSMIT_MODE;

char buf[RH_MESH_MAX_MESSAGE_LEN];


#define N_NODES 11
uint8_t nodeId;
uint8_t routes[N_NODES];  // full routing table for mesh
int16_t rssi[N_NODES];    // signal strength info
bool SudahBerhasil;
//==========>DeepSleep
#define BUTTON_PIN_BITMASK 0x1000000000
// #define uS_TO_S_FACTOR 1000000 /* Conversion factor for micro seconds to seconds */
#define uS_TO_S_FACTOR 990000 /* Conversion factor for micro seconds to seconds */
#define TIME_TO_SLEEP 30       /* Time ESP32 will go to sleep (in seconds) */
#define TIMEOUT_DEEPSLEEP_TRANSMIT 60
#define TIMEOUT_DEEPSLEEP_RECEIVE 20
#define TIMEOUT_DEEPSLEEP_OLED 20
#define TIMEOUT_TRANSMIT 5000
#define TIME_WAIT_WAKEUP_ALL_DEVICE 1100
#define SAMPLING_BAT 10
int TimeOutDeepsleep;
//==========>SDCard
File dataFile;
//==========>MAX6675
MAX6675 thermocouple(PIN_CLK_THERMO, PIN_CS_THERMO, PIN_D0_THERMO);
//==========>BME280
float fTempC = -999;
float fHumidity = -999;
String Last_Time;
float Last_fTempC;
float Last_fHumidity;
Adafruit_BME280 bme;  // I2C
//==========>Pressure & Velocity
float mDifferentialPressure;
float mTemperature;
float mDifferentialPressure2;
float mTemperature2;
float fPressure = -999;
float fVelocity = -999;
float Last_fPressure;
float Last_fVelocity;
//==========>Wifi NTPClient GetTime
// const char *ssid = "Marnov";
// const char *password = "jujurdanamanah";
const char* ssid = "UpdateTime";
const char* password = "12345678";
const char *firmwareURL = "https://firebasestorage.googleapis.com/v0/b/otastorage-503b9.appspot.com/o/Tambang32.bin?alt=media";
const char *ssidAP = "DataLogger";
const char *passwordAP = "marnov123";
const long utcOffsetInSeconds = 25200;
WiFiUDP ntpUDP;
NTPClient timeClient(ntpUDP, "pool.ntp.org", utcOffsetInSeconds);
int CounterConnect;
//==========>OLED
#define SCREEN_WIDTH 128
#define SCREEN_HEIGHT 64
#define OLED_RESET -1  // Reset pin # (or -1 if sharing Arduino reset pin)
Adafruit_SSD1306 display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, OLED_RESET);
int MENU;
int Last_MENU;
#define HOME_LAYOUT 1
#define HOME_LAYOUT_2 2
#define HOME_LAYOUT_3 5
#define TRY_DOWNLOAD 3
#define DOWNLOAD_PROSSES 4
int CounterWaitDownload;
int Counter3s;
//==========>RTC
RTC_DS3231 rtc;
bool rtcUpdated = false;
String TimeUpdate;
uint32_t LastPeriodReportTime;
uint32_t TimeModPeriodical;
int NumSensor;
//==========>Interrup
#define TIMER_INTERRUP 200
volatile bool bSetInterrup1s;
volatile bool bSetInterrup500ms;
volatile int CounterInterrup;
//==========>BMS
float CalBatScale = 1.082;
float BMSADCSampling;
float VoltageBattery;
float VoltageBMS;
float BatteryVoltageLimit;
float BatteryPercentage;
//==========>Time Mod
#define CORRECTION_TIME_DEEPSLEEP 1.02
unsigned long CurrentTime;
unsigned long TimeModSendData;
unsigned long TimeDeepSleep = 0;
int Wakeup = 3;
bool UpdateCurrentTime;
unsigned long previousMillis = 0;
const unsigned long timeoutInterval = 10000;  // Time-out setiap 3 detik
bool bStopForward = 0;
uint32_t LastTime;
int iCounter5s;
unsigned long millis1sec;
int iAddMappingCounter;
bool bBantuPerintahMapping;
bool bolehMapping;
bool bAwalNyala;
/*************EEPROM**************/
#define EEPROM_SIZE 512
int xAddress;             //0
int iTotalNode;           //1
float fCalBat;            //2
int iTimePeriodicSensor;  //3
float fCalTempM;          //4
float fCalTempB;          //5
float fCalHumM;           //6
float fCalHumB;           //7
float fCalVelM;            //9
float fCalVelB;            //10
float fCalPresM;            //11
float fCalPresB;            //12

int16_t ADC0;
float fVoltageADC;
// float fRealCurrent;
float fPower;
// float fVrms;
// float fRawCurrent;
float Last_fPower;
bool bSendFailed;
int iServerAddress;
RTC_DATA_ATTR int Last_currentDay;
int currentDay;
int CounterFailed;
#define TIME_MAPPING 8
int TimeSaveData;
/*************RTC MEMORY ESP32**************/
RTC_DATA_ATTR int16_t iRSSIFeedback;
RTC_DATA_ATTR bool bWaktuMappingRute;
RTC_DATA_ATTR int iCounterMap;
RTC_DATA_ATTR unsigned long LastSendDataTimeRTC;
RTC_DATA_ATTR unsigned long Last_TimeMapping;
RTC_DATA_ATTR int iRSSIAwal;
RTC_DATA_ATTR int iCounterRetry;
RTC_DATA_ATTR int Next_RTC_Transmit_Wakeup_Time;
//===================== Interrup LED =====================//
void print_wakeup_reason(){
  esp_sleep_wakeup_cause_t wakeup_reason;
  wakeup_reason = esp_sleep_get_wakeup_cause();
  switch(wakeup_reason)
  {
    case ESP_SLEEP_WAKEUP_EXT0 : Serial.println("Wakeup caused by external signal using RTC_IO"); LoRaMode = RECEIVER_MODE; WakeUpReason = LORA; break;
    case ESP_SLEEP_WAKEUP_EXT1 : Serial.println("Wakeup caused by external signal using RTC_CNTL"); WakeUpReason = OLED; break; 
    case ESP_SLEEP_WAKEUP_TIMER : Serial.println("Wakeup caused by timer"); LoRaMode = TRANSMIT_MODE; WakeUpReason = TIMER; break;
    case ESP_SLEEP_WAKEUP_TOUCHPAD : Serial.println("Wakeup caused by touchpad"); break;
    case ESP_SLEEP_WAKEUP_ULP : Serial.println("Wakeup caused by ULP program"); break;
    default : Serial.printf("Wakeup was not caused by deep sleep: %d\n",wakeup_reason); bAwalNyala = 1; Next_RTC_Transmit_Wakeup_Time = 0; break;
  }
}
hw_timer_t *My_timer = NULL;
void IRAM_ATTR onTimer(){
  digitalWrite(PIN_LED_INDICATOR, !digitalRead(PIN_LED_INDICATOR)); 
}
void InisialisasiInterrup(){
  My_timer = timerBegin(0, 80, true);
  timerAttachInterrupt(My_timer, &onTimer, true);
  timerAlarmWrite(My_timer, 1000000, true);
  timerAlarmEnable(My_timer); //Just Enable
}
void SetInterrup1s(){
  bSetInterrup1s = 1;
  bSetInterrup500ms = 0;
}
void SetInterrup500ms(){
  bSetInterrup1s = 0;
  bSetInterrup500ms = 1;
  // Counter1s = 0;
}
//===================== PIN Mode =====================//
void vPinModeSetup() {
  pinMode(PIN_IN_OLED_BT, INPUT);
  pinMode(PIN_MISO_TRIG_STEPUP, OUTPUT);
  pinMode(PIN_SCK_TRIG_LORA, OUTPUT);
  pinMode(PIN_MOSI_TRIG_BME_MAX, OUTPUT);
  // pinMode(PIN_TRIG_OLED,OUTPUT);
  pinMode(PIN_LED_INDICATOR, OUTPUT);
  pinMode(PIN_TRIG_SDCARD, OUTPUT);
  pinMode(PIN_TRIG_OLED,OUTPUT);
  pinMode(PIN_CS_LORA, OUTPUT);
  pinMode(PIN_CS_THERMO, OUTPUT);
  pinMode(PIN_CS_SDCARD, OUTPUT);
  digitalWrite(PIN_CS_THERMO, HIGH);
  digitalWrite(PIN_CS_SDCARD, HIGH);
  digitalWrite(PIN_CS_LORA, HIGH);
  // digitalWrite(PIN_TRIG_OLED, LOW);
}
void vMAX6675_On(){
  digitalWrite(PIN_CS_SDCARD,HIGH);
  digitalWrite(PIN_CS_LORA,HIGH);
  delay(1);
  digitalWrite(PIN_CS_THERMO,LOW);
  
}
void vSDCard_On(){
  digitalWrite(PIN_CS_THERMO,HIGH);
  digitalWrite(PIN_CS_LORA,HIGH);
  delay(1);
  digitalWrite(PIN_CS_SDCARD,LOW);
//  digitalWrite(PIN_CS_LORA,HIGH);
}
void vLoRa_On(){
  digitalWrite(PIN_CS_THERMO,HIGH);
  digitalWrite(PIN_CS_SDCARD, HIGH);
  delay(1);
  digitalWrite(PIN_CS_LORA, LOW);
}
void vBME_MAX_TrigOn(){
  digitalWrite(PIN_MOSI_TRIG_BME_MAX, HIGH);
}
void vStepUp_TrigOn(){
  digitalWrite(PIN_MISO_TRIG_STEPUP, HIGH);
}
void vOled_TrigOn(){
  digitalWrite(PIN_TRIG_OLED, HIGH);
}
void vSDCard_TrigOn(){
  digitalWrite(PIN_TRIG_SDCARD, HIGH);
}
void vLora_TrigOn(){
  digitalWrite(PIN_SCK_TRIG_LORA, HIGH);
}
void vTrigger_Off(){
  digitalWrite(PIN_MOSI_TRIG_BME_MAX, LOW);
  digitalWrite(PIN_MISO_TRIG_STEPUP, LOW);
  digitalWrite(PIN_TRIG_OLED, LOW);
  digitalWrite(PIN_TRIG_SDCARD, LOW);
  // digitalWrite(PIN_SCK_TRIG_LORA, LOW);
}
//===================== Initialization =====================//
void vInitMAX6675(){
  delay(100);
  Serial.println("  ");
  Serial.println("MAX6675 test");
  Serial.print("C = "); 
  Serial.println(thermocouple.readCelsius());
}
void vInitBME280() {
  Serial.println(F("BME280 test"));
  bool status;
  // Coba deteksi sensor hingga 3 kali
  for (int attempt = 0; attempt < 3; attempt++) {
    status = bme.begin(0x76);  // Alamat I2C dari BME280
    if (status) {
      Serial.println("BME280 sensor detected!");
      return;  // Keluar dari fungsi jika sensor terdeteksi
    }
    Serial.println("Could not find a valid BME280 sensor, retrying...");
    delay(100);  // Tunggu 1 detik sebelum mencoba lagi
  }
  // Jika sensor tidak terdeteksi setelah 3 kali percobaan
  Serial.println("Could not find a valid BME280 sensor, setting values to NAN.");
  fTempC = NAN;
  fHumidity = NAN;
}
// void vInitBME280(){
//   Serial.println(F("BME280 test"));
//   bool status;
//   status = bme.begin(0x76);  
//   if (!status) {
//     Serial.println("Could not find a valid BME280 sensor, check wiring!");
//     while (1);
//   }
// }
void vInitLora(){
  //Print the wakeup reason for ESP32
  nodeId = iServerAddress;

  SPI.begin(LORA_SCLK,LORA_MISO,LORA_MOSI,LORA_CS);
  manager = new RHMesh(driver, nodeId);
  Serial.print(F("Sensor Ke =  "));
  Serial.println(nodeId-1);
  // pinMode(LORA_RST,OUTPUT);
  // digitalWrite(LORA_RST,LOW);
  // digitalWrite(LORA_RST,HIGH);
  if (!manager->init())
    Serial.println("RF95 init failed");
    // Defaults after init are 434.0MHz, 0.05MHz AFC pull-in, modulation FSK_Rb2_4Fd36
    driver.setFrequency(915.0);
    driver.setTxPower(20, false);
    // driver.spiWrite(0x39, 0xF3);

  // long range configuration requires for on-air time
  boolean longRange = false;
    if (longRange) {
      RH_RF95::ModemConfig modem_config = {
        0x78, // Reg 0x1D: BW=125kHz, Coding=4/8, Header=explicit
        0xC4, // Reg 0x1E: Spread=4096chips/symbol, CRC=enable
        0x08  // Reg 0x26: LowDataRate=On, Agc=Off.  0x0C is LowDataRate=ON, ACG=ON
      };
      driver.setModemRegisters(&modem_config);
      if (!driver.setModemConfig(RH_RF95::Bw125Cr48Sf4096)) {
        Serial.println(F("set config failed"));
    }
  }
  //
  //  Serial.println("RF95 ready");
}

void vInitRTC(){
  delay(500);
  if (!rtc.begin()) {
    Serial.println("Couldn't find RTC");
  }
  if (rtc.lostPower() && !rtcUpdated) {
    Serial.println("lostPower RTC");
    // vWifiGetTimeSetup();
    rtc.adjust(DateTime(__DATE__, __TIME__));
  }
  Serial.println("    ");
  // vGetTimeRTC();
}
void vInitOled(){
  if (!display.begin(SSD1306_SWITCHCAPVCC, 0x3C)) {
    Serial.println(F("SSD1306 allocation failed"));
  }
  display.clearDisplay();
  display.display(); // Inisialisasi dengan tampilan kosong
  delay(100);  // Tunda sebentar
  // Mulai tampilan
  MENU = HOME_LAYOUT;
}
void vInitExInterrupOled(){
  esp_sleep_enable_ext1_wakeup(BUTTON_PIN_BITMASK,ESP_EXT1_WAKEUP_ALL_LOW);
  esp_sleep_enable_ext0_wakeup(GPIO_NUM_27,1); //1 = High, 0 = Low
  // esp_sleep_enable_timer_wakeup(10000000);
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
void vHOMELayout2() {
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

  display.setTextSize(2, 3);
  display.setCursor((SCREEN_WIDTH / 2) - 21, (SCREEN_HEIGHT / 2) + 5);
  display.print("ms");

  display.setCursor(SCREEN_WIDTH - 18, (SCREEN_HEIGHT / 2) + 5);
  display.print("p");
  display.display();  // Inisialisasi dengan tampilan kosong
}
void vHOMELayout3() {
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

  display.setTextSize(2, 3);
  // display.setCursor((SCREEN_WIDTH / 2) - 21, (SCREEN_HEIGHT / 2) + 5);
  // display.print("v");

  display.setCursor(SCREEN_WIDTH - 14, (SCREEN_HEIGHT / 2) + 5);
  display.print("w");
  display.display();  // Inisialisasi dengan tampilan kosong
}
void vDisplaySensorTempHum() {
  Serial.print("vDisplaySensorTempHum TempTermoC = ");
  Serial.print(fTempC);
  display.setTextSize(1);
  // Tampilkan data pada layar
  display.setCursor(8, 3);  // Kolom T
  display.setTextColor(SSD1306_BLACK);
  display.print(Last_Time);
  display.setCursor(8, 3);  // Kolom T
  display.setTextColor(SSD1306_WHITE);
  display.print(TimeUpdate);

  display.setCursor(8, 16);  // Kolom T
  display.setTextColor(SSD1306_BLACK);
  display.print(iRSSIFeedback);
  display.setCursor(8, 16);  // Kolom T
  display.setTextColor(SSD1306_WHITE);
  display.print(iRSSIFeedback);

  display.setCursor((SCREEN_WIDTH / 2) + 19, 17);
  display.setTextColor(SSD1306_BLACK);
  display.print(VoltageBattery, 2);
  display.setCursor((SCREEN_WIDTH / 2) + 19, 17);
  display.setTextColor(SSD1306_WHITE);
  display.print(VoltageBattery, 2);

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
  Last_Time = TimeUpdate;
  Last_fTempC = fTempC;
  Last_fHumidity = fHumidity;
}
void vDisplaySensorVelPress() {
  Serial.println("vDisplaySensorVelPres");
  Serial.print("fVelocity =");
  Serial.print(fVelocity);
  Serial.print(",fPressure =");
  Serial.println(fPressure);
  display.setTextSize(1);
  // Tampilkan data pada layar
  display.setCursor(8, 3);  // Kolom T
  display.setTextColor(SSD1306_BLACK);
  display.print(Last_Time);
  display.setCursor(8, 3);  // Kolom T
  display.setTextColor(SSD1306_WHITE);
  display.print(TimeUpdate);

  display.setCursor(8, 16);  // Kolom T
  display.setTextColor(SSD1306_BLACK);
  display.print(iRSSIFeedback);
  display.setCursor(8, 16);  // Kolom T
  display.setTextColor(SSD1306_WHITE);
  display.print(iRSSIFeedback);

  display.setCursor((SCREEN_WIDTH / 2) + 19, 17);
  display.setTextColor(SSD1306_BLACK);
  display.print(VoltageBattery, 2);
  display.setCursor((SCREEN_WIDTH / 2) + 19, 17);
  display.setTextColor(SSD1306_WHITE);
  display.print(VoltageBattery, 2);

  display.setTextSize(2, 3);
  display.setCursor(5, (SCREEN_HEIGHT / 2) + 3);  // Kolom T
  display.setTextColor(SSD1306_BLACK);
  display.print(Last_fVelocity, 1);
  display.setCursor(5, (SCREEN_HEIGHT / 2) + 3);  // Kolom T
  display.setTextColor(SSD1306_WHITE);
  display.print(fVelocity, 1);

  display.setCursor((SCREEN_WIDTH / 2) + 8, (SCREEN_HEIGHT / 2) + 3);  // Kolom H
  display.setTextColor(SSD1306_BLACK);
  display.print(Last_fPressure, 1);
  display.setCursor((SCREEN_WIDTH / 2) + 8, (SCREEN_HEIGHT / 2) + 3);  // Kolom H
  display.setTextColor(SSD1306_WHITE);
  display.print(fPressure, 1);

  display.display();
  Last_Time = TimeUpdate;
  Last_fPressure = fPressure;
  Last_fVelocity = fVelocity;
}
void vDisplaySensorPower() {
  Serial.println("vDisplaySensorVelPres");
  Serial.print("ADC0 =");
  Serial.print(ADC0);
  Serial.print(", fPower =");
  Serial.println(fPower);
  display.setTextSize(1);
  // Tampilkan data pada layar
  display.setCursor(8, 3);  // Kolom T
  display.setTextColor(SSD1306_BLACK);
  display.print(Last_Time);
  display.setCursor(8, 3);  // Kolom T
  display.setTextColor(SSD1306_WHITE);
  display.print(TimeUpdate);

  display.setCursor(8, 16);  // Kolom T
  display.setTextColor(SSD1306_BLACK);
  display.print(iRSSIFeedback);
  display.setCursor(8, 16);  // Kolom T
  display.setTextColor(SSD1306_WHITE);
  display.print(iRSSIFeedback);

  display.setCursor((SCREEN_WIDTH / 2) + 19, 17);
  display.setTextColor(SSD1306_BLACK);
  display.print(VoltageBattery, 2);
  display.setCursor((SCREEN_WIDTH / 2) + 19, 17);
  display.setTextColor(SSD1306_WHITE);
  display.print(VoltageBattery, 2);

  display.setTextSize(2, 3);
  display.setCursor(10, (SCREEN_HEIGHT / 2) + 3);  // Kolom T
  display.setTextColor(SSD1306_BLACK);
  display.print(Last_fPower, 2);
  display.setCursor(10, (SCREEN_HEIGHT / 2) + 3);  // Kolom T
  display.setTextColor(SSD1306_WHITE);
  display.print(fPower, 2);

  // display.setCursor((SCREEN_WIDTH / 2) + 8, (SCREEN_HEIGHT / 2) + 3);  // Kolom H
  // display.setTextColor(SSD1306_BLACK);
  // display.print(Last_fPressure, 0);
  // display.setCursor((SCREEN_WIDTH / 2) + 8, (SCREEN_HEIGHT / 2) + 3);  // Kolom H
  // display.setTextColor(SSD1306_WHITE);
  // display.print(fPressure, 0);

  display.display();
  Last_Time = TimeUpdate;
  Last_fPower = fPower;
  // Last_fVelocity = fVelocity;
}
void vDisplayBusy() {
  display.clearDisplay();
  display.setTextSize(2);
  display.setTextColor(SSD1306_WHITE);
  display.setCursor(27, 10);
  display.print("SDCARD");
  display.setCursor(37, 35);
  display.print("BUSY");
  display.display();  // Inisialisasi dengan tampilan kosong
}
void vDisplayTryDownload() {
  display.clearDisplay();
  display.setTextSize(2);
  display.setTextColor(SSD1306_WHITE);
  display.setCursor(45, 10);
  display.print("TRY");
  display.setCursor(13, 35);
  display.print("DOWNLOAD");
  display.display();  // Inisialisasi dengan tampilan kosong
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
void vDisplayRSSI(int RSSIdbm) {  //SOFI
  char text1[20];
  char text2[20];
  sprintf(text1, "SENSOR %d", iServerAddress - 1);
  sprintf(text2, "%ddBm", RSSIdbm);
  vDisplayText(text1, text2);
}
void vDisplayRepeater() {  //SOFI
  char text1[20];
  sprintf(text1, "SENSOR %d", iServerAddress - 1);
  vDisplayText(text1, "REPEATER");
}

void vCheckMenuDisplay() {
  if (Last_MENU != MENU) {
    Last_MENU = MENU;
    if (MENU == HOME_LAYOUT) {
      vHOMELayout();
    } 
    else if (MENU == HOME_LAYOUT_2){
      vHOMELayout2();
    }
    else if (MENU == DOWNLOAD_PROSSES) {
      vDisplayBusy();
    } 
    else if (MENU == TRY_DOWNLOAD) {
      vDisplayTryDownload();
    }
    else if (MENU == HOME_LAYOUT_3){
      vHOMELayout3();
    }
  }
}
//===================== Function =====================//
float voltageToPercentage(float voltage) {
  if (voltage >= 3.3) {
    return 100.0;
  } else if (voltage <= 3.1) {
    return 0.0;
  } else {
    // Linearly interpolate between 3.55V and 3.85V
    return (voltage - 3.1) / (3.3 - 3.1) * 100.0;
  }
}
void vReadVoltageBMS() {
  Serial.print("fCalBat : ");
  Serial.println(fCalBat);
  unsigned long BMSADC = 0;
  unsigned long BMSOne = 0;
  for (int i = 0; i < SAMPLING_BAT; i++) {
    BMSOne = analogRead(PIN_BMS);
    BMSADC += BMSOne;
  //    Serial.print("BMSOne = "); Serial.println(BMSOne);
    delay(10);
  }
  BMSADCSampling = BMSADC / SAMPLING_BAT;
  //  VoltageBMS = BMSADCSampling / 1023;
  VoltageBMS = BMSADCSampling / 4095;
  Serial.print("VoltageBMS=");
  Serial.println(VoltageBMS);
  VoltageBattery = 4.1 * VoltageBMS * fCalBat;// * 0.98;//* 0.9487;* 0.9755;
  Serial.print("VoltageBattery=");
  Serial.println(VoltageBattery);
  // BatteryPercentage = voltageToPercentage(VoltageBattery);
  // Serial.print("BatteryPercentage=");
  // Serial.println(BatteryPercentage);
}
void vReadTempBME280(){
  // fTempC = bme.readTemperature();
  float TempfTempC = bme.readTemperature();
  fTempC = fCalTempM*TempfTempC + fCalTempB;
  Serial.print("TempBMEC = ");
  Serial.print(fTempC);
  Serial.print(" *C");
  // fHumidity = bme.readHumidity();
  float TempfHumidity = bme.readHumidity();
  fHumidity = fCalHumM*TempfHumidity + fCalHumB;
  Serial.print(", Humidity = ");
  Serial.print(fHumidity);
  Serial.println(" %");
}
void vReadTempMAX6675(){
  // fTempC = thermocouple.readCelsius();
  float TempfTempC = thermocouple.readCelsius();
  fTempC = fCalTempM*TempfTempC + fCalTempB;
  Serial.print("TempTermoC = ");
  Serial.print(fTempC);
  Serial.println(" *C");
  fHumidity = 0;
}
// void writeFile(const char * path, const char * message){
//   // Serial.printf("Writing file: %s\n", path);
//   File file = SD.open(path, FILE_WRITE);
//   if(!file){
//     Serial.println("Failed to open file for writing");
//     return;
//   }
//   if(file.print(message)){
//     // Serial.println("File written");
//   } else {
//     // Serial.println("Write failed");
//   }
//   file.close();
// }
void vCheckFolderData(){
  if (!SD.exists("/Data")) {
    Serial.println("Folder Data tidak ada. Membuat folder...");
    if (SD.mkdir("/Data")) {
      Serial.println("Folder Data berhasil dibuat.");
    } else {
      Serial.println("Gagal membuat folder Data.");
    }
  } else {
    Serial.println("Folder Data sudah ada.");
  }
}

void vPrepareDataToPusat(float fBat,float fTempC,float fHumidity,float fVelocity, float fPressure, float fPower, int iSignal){
  DateTime now = rtc.now();
  uint32_t timestampRTC = now.unixtime();
  // uint32_t CurrentTime = timestampRTC - 25200; // Menghitung waktu dalam deti
  char DataSaveAddServer[150];
  sprintf(DataSaveAddServer, "%d,%lu,%.2f,%.2f,%.2f,%.2f,%.2f,%.2f,%d\n",iServerAddress-1,timestampRTC,fBat,fTempC,fHumidity,fVelocity,fPressure,fPower,iSignal);
  Serial.print("DataSaveAddServer : ");
  Serial.print(DataSaveAddServer);
  for (int i = 0; i < strlen(DataSaveAddServer); i++) {
    data[i] = DataSaveAddServer[i];
    Serial.print(data[i]);
    Serial.print(" ");
  }
}

void vPrepareDataToPusat2(float fBat, float fTempC, float fHumidity, float fVelocity, float fPressure, float fPower, int iSignal) {
  DateTime now = rtc.now();
  uint32_t timestampRTC = now.unixtime();
  char DataGabungan[RH_MESH_MAX_MESSAGE_LEN] = "";  // Initialize DataGabungan as an empty string
  int a = 0;

  for (int i = 0; i < 5; i++) {
    char DataSaveAddServer[100];
    sprintf(DataSaveAddServer, "%d,%lu,%.2f,%.2f,%.2f,%.2f,%.2f,%.2f,%d\n", iServerAddress - 1, timestampRTC - a, fBat, fTempC, fHumidity, fVelocity, fPressure, fPower, iSignal);
    Serial.print("DataSaveAddServer: ");
    Serial.print(DataSaveAddServer);
    // Concatenate DataSaveAddServer to DataGabungan
    strcat(DataGabungan, DataSaveAddServer);
    // Reset DataSaveAddServer (not strictly necessary as it'll be overwritten)
    memset(DataSaveAddServer, 0, sizeof(DataSaveAddServer));
    a += 60;  // Increment timestamp offset
  }

  Serial.print("DataGabungan: ");
  Serial.print(DataGabungan);
  // Copy DataGabungan to data array (assuming 'data' is defined globally or passed)
  for (int i = 0; i < strlen(DataGabungan); i++) {
    data[i] = DataGabungan[i];
    Serial.print(data[i]);
    Serial.print(" ");
  }
}


void vPrepareDataToPusat1(float fBat,float fTempC,float fHumidity,float fVelocity, float fPressure, int iSignal){
  DateTime now = rtc.now();
  uint32_t timestampRTC = now.unixtime();
  // uint32_t CurrentTime = timestampRTC - 25200; // Menghitung waktu dalam deti
  char DataSaveAddServer[150];
  sprintf(DataSaveAddServer, "%d,%lu,%.2f,%.2f,%.2f,%.2f,%.2f,%d\n",iServerAddress-1,timestampRTC,fBat,fTempC,fHumidity,fVelocity,fPressure,iSignal);
  Serial.print("DataSaveAddServer : ");
  Serial.print(DataSaveAddServer);
  for (int i = 0; i < strlen(DataSaveAddServer); i++) {
    data[i] = DataSaveAddServer[i];
    Serial.print(data[i]);
    Serial.print(" ");
  }
}

// ============== CSV SDCARD ===============// RIFKY
// Ensure header exists at the top of the file
void vCheckHeader(const char *path) {
  File file = SD.open(path, FILE_READ);
  if (!file) {
    Serial.println("File doesn't exist. Creating file with header...");
    writeFile(SD, path, "Id,Time,Battery(V),temperature(C),Humidity(%),Velocity(m/s),Pressure(Pa),Power(W),Signal(dBm)\r\n");
  } else {
    Serial.println("File exists. Checking header...");
    // Read the first line
    String firstLine = file.readStringUntil('\n');
    if (firstLine != "Id,Time,Battery(V),temperature(C),Humidity(%),Velocity(m/s),Pressure(Pa),Power(W),Signal(dBm)\r\n") {
      Serial.println("Header missing or incorrect. Adding correct header...");
      // Read the rest of the data
      String existingData = file.readString();
      file.close();
      String newData = "Id,Time,Battery(V),temperature(C),Humidity(%),Velocity(m/s),Pressure(Pa),Power(W),Signal(dBm)\r\n" + existingData;
      writeFile(SD, path, newData.c_str());
    } else {
      Serial.println("Header is present.");
      file.close();
    }
  }
}
// Function to save data in TempDataLogger.csv
void vWritetoSDCard(int id,float fBat,float fTempC,float fHumidity,float fVelocity, float fPressure, float fPower, int iSignal) {
  char dataSave[100];
  sprintf(dataSave, "%d,%s,%.2f,%.2f,%.2f,%.2f,%.2f,%.2f,%d\n" ,id,String(TimeUpdate).c_str(),fBat,fTempC,fHumidity,fVelocity,fPressure,fPower,iSignal);
  // Write new data to TempDataLogger.csv
  writeFile(SD, "/TempDataLogger.csv", dataSave);
  Serial.print("Save data: ");
  Serial.println(dataSave);
  // Move data from TempDataLogger.csv to DataLogger.csv
  moveTempToData();
}
void vWritetoSDCard1(int id,float fBat,float fTempC,float fHumidity,float fVelocity, float fPressure, int iSignal) {
  char dataSave[100];
  sprintf(dataSave, "%d,%s,%.2f,%.2f,%.2f,%.2f,%.2f,%d\n" ,id,String(TimeUpdate).c_str(),fBat,fTempC,fHumidity,fVelocity,fPressure,iSignal);
  // Write new data to TempDataLogger.csv
  writeFile(SD, "/TempDataLogger.csv", dataSave);
  Serial.print("Save data: ");
  Serial.println(dataSave);
  // Move data from TempDataLogger.csv to DataLogger.csv
  moveTempToData();
}
// Move data from TempDataLogger.csv to DataLogger.csv
void moveTempToData() {
  // Read existing data from DataLogger.csv
  File dataFile = SD.open("/DataLogger.csv", FILE_READ);
  String header = "Id,Time,Battery(V),temperature(C),Humidity(%),Velocity(m/s),Pressure(Pa),Signal(dBm)\r\n";
  String existingData = "";
  if (dataFile) {
    // Read and ignore the header
    dataFile.readStringUntil('\n');
    // Read the rest of the data
    existingData = dataFile.readString();
    dataFile.close();
  } else {
    Serial.println("Failed to open DataLogger.csv for reading");
    // vCheckHeader("/DataLogger.csv");
    return;
  }

  // Read new data from TempDataLogger.csv
  File tempFile = SD.open("/TempDataLogger.csv", FILE_READ);
  String newData = "";
  if (tempFile) {
    newData = tempFile.readString();
    tempFile.close();
  } else {
    Serial.println("Failed to open TempDataLogger.csv for reading");
    return;
  }
  // Write combined data to DataLogger.csv
  String finalData = header + newData + existingData;
  writeFile(SD, "/DataLogger.csv", finalData.c_str());
  // Clear TempDataLogger.csv
  writeFile(SD, "/TempDataLogger.csv", "");  // Clear the temp file
}
// Write to the SD card (MODIFIED FUNCTION)
void writeFile(fs::FS &fs, const char *path, const char *message) {
  Serial.printf("Writing file: %s\n", path);
  File file = fs.open(path, FILE_WRITE);
  if (!file) {
    Serial.println("Failed to open file for writing");
    return;
  }
  if (file.print(message)) {
    Serial.println("File written");
  } else {
    // Serial.println("Write failed");
  }
  file.close();
}
// ============== END ===============// RIFKY


// void vSaveDataToSDCard(float fTempC, float fHumidity, float fBat) {
//   DateTime now = rtc.now();
//   currentDay = now.day();
//   char filename[64] = "";
//   snprintf(filename, sizeof(filename), "/Sensor%d_%04d-%02d-%02d.csv" ,iServerAddress, now.year(),now.month(),now.day());
//   char DataSave[100];
//   sprintf(DataSave, "%s,%.2f,%.2f,%.2f,%d\n",TimeUpdate.c_str(),fTempC,fHumidity,fBat,iRSSIFeedback);
//   Serial.println(filename);
//   Serial.println(DataSave);
//   if (readFile(SD,filename)) {
//     appendFile(SD,filename,DataSave);
//     // vSDCard_TrigOff();
//   }
//   else {
//     writeFile(SD,filename, "Time,Temperature(C),Humudity(%),Baterai(V),RSSI(dBm)\n");
//     appendFile(SD,filename,DataSave);
//     // vSDCard_TrigOff();
//   }
//    // Menghapus data yang lebih dari 30 hari
//   if (currentDay != Last_currentDay){
//     Last_currentDay = currentDay;
//     Serial.println("deleteOldData");
//     deleteOldData();
//   }
//   vLoRa_On();
//   digitalWrite(PIN_TRIG_SDCARD, LOW);
// }
void deleteOldData() {
  DateTime now = rtc.now();
  char formattedDateTime[50];
  DateTime thirtyDaysAgo = now - TimeSpan(30, 0, 0, 0);  // Mengurangi 30 hari dari waktu sekarang
  // Mencari file-file yang harus dihapus
  for (int i = 0; i < 30; i++) {
    thirtyDaysAgo = thirtyDaysAgo - TimeSpan(1, 0, 0, 0);  // Mengurangi satu hari
    sprintf(formattedDateTime, "/Sensor%d_%04d-%02d-%02d.csv", iServerAddress, thirtyDaysAgo.year(), thirtyDaysAgo.month(), thirtyDaysAgo.day());
    String oldFilename = String(formattedDateTime);
    // Menghapus file jika ada
    if (SD.exists(oldFilename)) {
      SD.remove(oldFilename);
      Serial.println("Old data deleted: " + oldFilename);
    }
  }
}

void vSendDataViaLoRa(){
  if (!SudahBerhasil){
    Serial.println("TRANSMIT_MODE");
    Serial.println("Send Data to Lora");
    char RouterCode=manager->sendtoWait(data, sizeof(data), CLIENT_ADDRESS);
    if (RouterCode == RH_ROUTER_ERROR_NONE){
      uint8_t len = sizeof(ibuf);
      uint8_t from;
      if (manager->recvfromAckTimeout(ibuf, &len, TIMEOUT_TRANSMIT, &from)){
        Serial.print("got reply from : 0x");
        Serial.print(from, HEX);
        Serial.print(": ");
        Serial.println((char*)ibuf);
        Serial.println(driver.lastRssi());
        iRSSIFeedback = driver.lastRssi();
        Serial.println("Data FeedBack");
        Serial.print("iRSSIFeedback = ");Serial.println(iRSSIFeedback);
        vDisplayRSSI(iRSSIFeedback);//SOFI
        vParsingRTCUpdate(ibuf, len);
        LoRaMode = RECEIVER_MODE;
        // TimeOutDeepsleep = TIMEOUT_DEEPSLEEP_RECEIVE;
        TimeOutDeepsleep = millis()/1000 + 20;
        SudahBerhasil = 1; //SOFI
        vGetTimeRTC();
        Next_RTC_Transmit_Wakeup_Time = CurrentTime + (TimeSaveData * 60);
        Serial.print("0. Next_RTC_Transmit_Wakeup_Time= ");
        Serial.println(Next_RTC_Transmit_Wakeup_Time);
      }
      else {
        Serial.println("No reply");
      }
      Serial.println("sendtoWait ok");
      Serial.println("Data Sudah Terkirim");
      LoRaMode = RECEIVER_MODE;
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
      if (CounterFailed >= TIMEOUT_DEEPSLEEP_TRANSMIT*1000/TIMEOUT_TRANSMIT){
        bSendFailed = 1;
      }
    }
  }
  else {

  }
}

void vReceiveDataLoRa(){
  uint8_t len = sizeof(ibuf);
  uint8_t from;
  if (manager->recvfromAck(ibuf, &len, &from)) {
    Serial.print("got request from : 0x");
    Serial.print(from, HEX);
    Serial.print(": ");
    Serial.println((char*)ibuf);
    Serial.print(" rssi: ");
    Serial.println(driver.lastRssi());
    iRSSIFeedback = driver.lastRssi();
    vParsingRTCUpdate(ibuf, len);
    // // Send a reply back to the originator client
    // if (manager->sendtoWait(data, sizeof(data), from) != RH_ROUTER_ERROR_NONE)
    //   Serial.println("sendtoWait failed");
  }
}

void vParsingRTCUpdatebackup(uint8_t* buf, size_t len) {
  int statusCode;
  unsigned long epochtime;
  String dataString = "";

  // Buat string dari buffer yang diterima
  for (size_t i = 0; i < len; i++) {
    dataString += (char)buf[i];
  }
  Serial.print("dataString = ");
  Serial.println(dataString);
  // int statusFeedback = dataString.substring(0, dataString.indexOf(",")).toInt();
  // dataString = dataString.substring(dataString.indexOf(",") + 1);
  // uint32_t waktu_epochtime = dataString.substring(0, dataString.indexOf(",")).toInt();
  // Serial.println("WaktuEpochtime: " + String(waktu_epochtime));
  // if (statusFeedback == 200 ){
  //   // waktu_epochtime = epochtime;
  //   Serial.print("1.epochtime ");
  //   Serial.println(epochtime);
  //   Serial.print("2.epochtime ");
  //   Serial.println(epochtime);
  // }
  // int parsed = sscanf(dataString.c_str(), "%d,%lu,%d,%d,%f,%f,%f,%f,%f,%d", &statusCode, &epochtime, &iTimePeriodicSensor, &iTotalNode, &fCalBat, &fCalTempM, &fCalTempB, &fCalHumM, &fCalHumB, &fCalVelM, &fCalVelB, &fCalPresM, &fCalPresB);
  // sprintf(DataSaveAddServer, "%d,%lu,%d,%.6f,%.6f,%.6f,%.6f,%.6f,%.6f,%.6f,%.6f,%.6f", info, epochtime, iTimePeriodicSensor, fCalTempM[sensor], fCalTempB[sensor], fCalHumM[sensor], fCalHumB[sensor],
  // fCalVeloM[sensor], fCalVeloB[sensor], fCalPresM[sensor], fCalPresB[sensor],  fCalBatS[sensor]);
  int parsed = sscanf(dataString.c_str(), "%d,%lu,%d,%f,%f,%f,%f,%f,%f,%f,%f,%f", &statusCode, &epochtime, &iTimePeriodicSensor, &fCalTempM, &fCalTempB, &fCalHumM, &fCalHumB, &fCalVelM, &fCalVelB, &fCalPresM, &fCalPresB, &fCalBat);
  Serial.print("0.parsed : "); Serial.println(parsed);
  Serial.print("1.statusCode : "); Serial.println(statusCode);
  Serial.print("2.epochtime : "); Serial.println(epochtime);
  Serial.print("3. Time Periodic Sensor: ") ; Serial.println(iTimePeriodicSensor);
  Serial.print("4. fCalTempM: ") ; Serial.println(fCalTempM);
  Serial.print("5. fCalTempB: ") ; Serial.println(fCalTempB);
  Serial.print("6. fCalHumM: ") ; Serial.println(fCalHumM);
  Serial.print("7. fCalHumB: ") ; Serial.println(fCalHumB);
  Serial.print("8. fCalVelM: ") ; Serial.println(fCalVelM);
  Serial.print("9. fCalVelB: ") ; Serial.println(fCalVelB);
  Serial.print("10. fCalPresM: ") ; Serial.println(fCalPresM);
  Serial.print("11. fCalPresB: ") ; Serial.println(fCalPresB);
  Serial.print("12. fCalBat: ") ; Serial.println(fCalBat);
  rtc.adjust(DateTime(epochtime));
  DateTime now = rtc.now();
  uint32_t timestampRTC = now.unixtime();
  Serial.print("timestampRTC: ");
  Serial.println(timestampRTC);
  // Periksa apakah semua elemen berhasil diparse
  if (parsed == 13) {
    // Data berhasil diparse, lakukan operasi lanjutan di sini
    Serial.println("Data berhasil diparse:");
    Serial.print("Status Code: "); Serial.println(statusCode);
    if (statusCode == 200) {
      Serial.print("Epoch Time: "); Serial.println(epochtime);
      Serial.print("Time Periodic Sensor: "); Serial.println(iTimePeriodicSensor);
      Serial.print("Total Node: "); Serial.println(iTotalNode);
      Serial.print("Cal Temp M: "); Serial.println(fCalTempM);
      Serial.print("Cal Temp B: "); Serial.println(fCalTempB);
      Serial.print("Cal Hum M: "); Serial.println(fCalHumM);
      Serial.print("Cal Hum B: "); Serial.println(fCalHumB);
      Serial.print("Cal Bat S: "); Serial.println(fCalBat,6);
      // Serial.print("iRSSIAwal: "); Serial.println(iRSSIAwal);
      rtc.adjust(DateTime(epochtime));
      DateTime now = rtc.now();
      uint32_t timestampRTC = now.unixtime();
      Serial.print("timestampRTC: ");
      Serial.println(timestampRTC);
      vUpdateAllEEPROM();
    } else {
      Serial.println("Response Code !200");
    }
  } else {
    Serial.println("Gagal memparse data");
  }
}
void vParsingRTCUpdate(uint8_t* buf, size_t len) {
  int statusCode;
  unsigned long epochtime;
  String dataString = "";

  // Buat string dari buffer yang diterima
  for (size_t i = 0; i < len; i++) {
    dataString += (char)buf[i];
  }
  Serial.print("dataString = ");
  Serial.println(dataString);
  int parsed = sscanf(dataString.c_str(), "%d,%lu,%d,%f,%f,%f,%f,%f,%f,%f,%f,%f", &statusCode, &epochtime, &iTimePeriodicSensor, &fCalTempM, &fCalTempB, &fCalHumM, &fCalHumB, &fCalVelM, &fCalVelB, &fCalPresM, &fCalPresB, &fCalBat);
  Serial.print("parsed : "); Serial.println(parsed);
  // Periksa apakah semua elemen berhasil diparse
  if (parsed == 12) {
    // Data berhasil diparse, lakukan operasi lanjutan di sini
    Serial.println("Data berhasil diparse:");
    Serial.print("1.statusCode : "); Serial.println(statusCode);
    if (statusCode == 200) {
      Serial.print("2.epochtime : "); Serial.println(epochtime);
      Serial.print("3. Time Periodic Sensor: ") ; Serial.println(iTimePeriodicSensor);
      Serial.print("4. fCalTempM: ") ; Serial.println(fCalTempM);
      Serial.print("5. fCalTempB: ") ; Serial.println(fCalTempB);
      Serial.print("6. fCalHumM: ") ; Serial.println(fCalHumM);
      Serial.print("7. fCalHumB: ") ; Serial.println(fCalHumB);
      Serial.print("8. fCalVelM: ") ; Serial.println(fCalVelM);
      Serial.print("9. fCalVelB: ") ; Serial.println(fCalVelB);
      Serial.print("10. fCalPresM: ") ; Serial.println(fCalPresM);
      Serial.print("11. fCalPresB: ") ; Serial.println(fCalPresB);
      Serial.print("12. fCalBat: ") ; Serial.println(fCalBat,6);
      rtc.adjust(DateTime(epochtime));
      DateTime now = rtc.now();
      uint32_t timestampRTC = now.unixtime();
      Serial.print("timestampRTC: ");
      Serial.println(timestampRTC);
      vUpdateAllEEPROM();
    } else {
      Serial.println("Response Code !200");
    }
  } else {
    Serial.println("Gagal memparse data");
  }
}
void vGetTimeRTC_Receive(){
  // Serial.print("Waktu RTC sekarang: ");
  DateTime now = rtc.now();
  CurrentTime = now.unixtime();
}
void vGetTimeRTC(){
  // Serial.print("Waktu RTC sekarang: ");
  DateTime now = rtc.now();
  CurrentTime = now.unixtime();
  // Offset for GMT+7 in seconds
  const int gmtOffset = 25200;
  // Calculate GMT+7 time
  DateTime gmtPlus7 = now + TimeSpan(gmtOffset);
  // CurrentTime = timestampRTC - 25200;  // Catatan bisa saja tidak usah di kurang
  Serial.print("CurrentTime = ");
  Serial.println(CurrentTime);
  char formattedDateTime[20];
  sprintf(formattedDateTime, "%04d-%02d-%02d %02d:%02d:%02d", gmtPlus7.year(), gmtPlus7.month(), gmtPlus7.day(), gmtPlus7.hour(), gmtPlus7.minute(), gmtPlus7.second());
  TimeUpdate = String(formattedDateTime);
  Serial.println(TimeUpdate);
}
void vBypassDeepsleep(){
  // vCheckMode();
  
  gpio_hold_dis(GPIO_NUM_14);
  digitalWrite(PIN_SCK_TRIG_LORA, HIGH);
  gpio_deep_sleep_hold_en(); //SOFI
  gpio_hold_en(GPIO_NUM_14);
  
  Serial.println("Going to sleep now");
  TimeDeepSleep = 1;
  esp_sleep_enable_timer_wakeup(TimeDeepSleep  * uS_TO_S_FACTOR);
  Serial.println("Setup ESP32 to sleep for every " + String(TimeDeepSleep) + " Seconds");
  Serial.println("Going to sleep now");
  // vCheckMode();
  delay(1000);
  Serial.println("driver.setModeRx();");
  driver.setModeRx();
  esp_deep_sleep_start();
}
void vDeepSleep(){
  vGetTimeRTC();
  Serial.println("VDeepsleep");
  Serial.print("bSendFailed");
  Serial.println(bSendFailed);
  Serial.print("TimeSaveData");
  Serial.println(TimeSaveData);
  Serial.print("CurrentTime");
  Serial.println(CurrentTime);
  Serial.print("Next_RTC_Transmit_Wakeup_Time");
  Serial.println(Next_RTC_Transmit_Wakeup_Time);
  if (bSendFailed) {
    Next_RTC_Transmit_Wakeup_Time = CurrentTime + (TimeSaveData * 60);
    TimeDeepSleep = Next_RTC_Transmit_Wakeup_Time - CurrentTime;
    Serial.print("1. Next_RTC_Transmit_Wakeup_Time= ");
    Serial.println(Next_RTC_Transmit_Wakeup_Time);
    Serial.print("1.TimeDeepSleep = ");
    Serial.println(TimeDeepSleep);
  }
  else if (Next_RTC_Transmit_Wakeup_Time - 2 < CurrentTime){
    TimeDeepSleep = 1;
    Serial.print("2. Next_RTC_Transmit_Wakeup_Time = ");
    Serial.println(Next_RTC_Transmit_Wakeup_Time);
    Serial.print("2. TimeDeepSleep = ");
    Serial.println(TimeDeepSleep);
  }
  else {
    TimeDeepSleep = Next_RTC_Transmit_Wakeup_Time - CurrentTime;
    Serial.print("3. Next_RTC_Transmit_Wakeup_Time = ");
    Serial.println(Next_RTC_Transmit_Wakeup_Time);
    Serial.print("3. TimeDeepSleep = ");
    Serial.println(TimeDeepSleep);
  }
  unsigned long a = TimeDeepSleep;
  if (a > (TimeSaveData * 60)) {
    a = (TimeSaveData * 60) - 100;
    TimeDeepSleep = (TimeSaveData * 60);
  }
  Serial.print("4.TimeDeepSleep = ");
  Serial.println(TimeDeepSleep);
  esp_sleep_enable_timer_wakeup(TimeDeepSleep  * uS_TO_S_FACTOR);
  Serial.println("Setup ESP32 to sleep for every " + String(TimeDeepSleep) + " Seconds");
  Serial.println("Going to sleep now");
  Serial.println("Hold Pin Trig Lora");
  gpio_hold_dis(GPIO_NUM_14);
  digitalWrite(PIN_SCK_TRIG_LORA, HIGH);
  gpio_deep_sleep_hold_en(); //SOFI
  gpio_hold_en(GPIO_NUM_14);
  // vCheckMode();
  delay(1000);
  Serial.println("driver.setModeRx();");
  driver.setModeRx();
  esp_deep_sleep_start();
}
//========================== OTA ==============================//
bool bProcessOTA;
int iCounterChangeDisplay;
unsigned long prevMills = 0;
const long interval = 1000;
int Counter = 0;
void updateFirmware() {
  HTTPClient http;
  http.begin(firmwareURL);
  vDisplayText("TRY", "DOWNLOAD");
  int httpCode = http.GET();
  if (httpCode <= 0) {
    Serial.printf("HTTP failed, error: %s\n", http.errorToString(httpCode).c_str());
    vDisplayText("DOWNLOAD", "FAIL");
    WakeUpReason == LORA;
    return;
  }
  vDisplayText("DOWNLOAD", "PROGRAM");
  int contentLen = http.getSize();
  Serial.printf("Content-Length: %d\n", contentLen);
  if (!Update.begin(contentLen)) {
    Serial.println("Not enough space to begin OTA");
    vDisplayText("NOT", "SPACE");
    WakeUpReason == LORA;
    return;
  }
  vDisplayText("UPDATING", "PROGRAM");
  WiFiClient *client = http.getStreamPtr();
  size_t written = Update.writeStream(*client);
  Serial.printf("OTA: %d/%d bytes written.\n", written, contentLen);
  if (written != contentLen) {
    Serial.println("Wrote partial binary. Giving up.");
    vDisplayText(" WROTE", "FAIL");
    WakeUpReason == LORA;
    return;
  }
  if (!Update.end()) {
    Serial.println("Error from Update.end(): " + String(Update.getError()));
    vDisplayText("FAILED", String(Update.getError()).c_str());
    WakeUpReason == LORA;
    return;
  }
  if (Update.isFinished()) {
    vDisplayText("RESTART", "5s");
    Serial.println("Update successfully completed. Rebooting.");
    vTaskDelay(5000);
    ESP.restart();
  } else {
    Serial.println("Error from Update.isFinished(): " + String(Update.getError()));
    vDisplayText("FAILED", String(Update.getError()).c_str());
    WakeUpReason == LORA;
    return;
  }
}
void vPrepareDataRTC(int sensor, int info) {
  char DataSaveAddServer[100];
  sprintf(DataSaveAddServer, "%d,%lu,%d,%d,%.2f,%.2f,%.2f,%.2f,%.2f", info, 0, 0, 0, 0, 0, 0, 0, 0);
  Serial.println(DataSaveAddServer);
  for (int i = 0; i < strlen(DataSaveAddServer); i++) {
    data[i] = DataSaveAddServer[i];
    //    Serial.print(data[i]);
    //    Serial.print(" ");
  }
}
void vSendDataLoraStartMapping() {
  Serial.println("TRANSMIT_MODE");
  Serial.println("vSendDataLoraStartMapping");
  for (int i = 1; i <= iTotalNode; i++) {
    if (i == nodeId || i == 1) continue; // skip self and node 1
    uint8_t currentNodeAddress = i;
    for (int attempt = 0; attempt < 1; attempt++) {
      Serial.print("Attempt ");
      Serial.print(attempt + 1);
      Serial.print(" sending to node: ");
      Serial.println(currentNodeAddress);
      vPrepareDataRTC(currentNodeAddress, 201);
      // Send data and wait for acknowledgment
      if (manager->sendtoWait(data, sizeof(data), currentNodeAddress) == RH_ROUTER_ERROR_NONE) {
        Serial.println("Data sent, waiting for response...");
        uint8_t buf[RH_ROUTER_MAX_MESSAGE_LEN];
        uint8_t len = sizeof(buf);
        uint8_t from;
        // Wait for response with timeout (e.g., 2000 ms)
        if (manager->recvfromAckTimeout(buf, &len, 1000, &from)) {
          Serial.print("Received response from node: ");
          Serial.println(from);
          Serial.print("Response: ");
          Serial.println((char*)buf);
          break; // Exit the retry loop if response is received
        } else {
          Serial.println("No response, retrying...");
        }
      } else {
        Serial.println("Failed to send data, retrying...");
      }
    }
  }
  Serial.println("Data Sudah Terkirim ke Semua Node");
  bBantuPerintahMapping = 0;
}
String SendGabunganChart() {
  if (iServerAddress > 4 && iServerAddress != 10){
    vReadVelocity();
    if (iServerAddress == 8 || iServerAddress == 9){
      vReadPressure();
    }
  }
  else if (iServerAddress == 10){
    vReadADCtoVoltage();
    vCalculatePower(fVoltageADC, 100, 5, 5, 1);
  }
  if (iServerAddress != 4){
    vReadTempBME280();
  }
  char ChartRequestData[60];
  sprintf(ChartRequestData, "%.2f,%.2f,%.2f,%.2f", fHumidity,fTempC,fVelocity,fPressure);
  Chart = String(ChartRequestData);
  Serial.print("Chart = ");
  Serial.println(Chart);
  return Chart;
}
void vAsyncWebServer() {
  Serial.println("vAsyncWebServer");
  // Menambahkan route untuk menangani permintaan download
  server.on("/", HTTP_GET, [](AsyncWebServerRequest *request) {
    request->send_P(200, "text/html", index_html);
  });
  server.on("/ota", HTTP_GET, [](AsyncWebServerRequest *request) {
    bStartWebServer = 2;
  });
  server.on("/Sen", HTTP_GET, [](AsyncWebServerRequest *request) {
    request->send_P(200, "text/html", index_Sen);
  });
  server.on("/download", HTTP_GET, [](AsyncWebServerRequest *request){
    if (SD.exists("/DataLogger.csv")) {
      request->send(SD, "/DataLogger.csv", "text/csv");
      Serial.println("Proses download...");
      // WakeUpReason = TIMER;
      // LoRaMode = RECEIVER_MODE;
      vDisplayText("DOWNLOAD", "DATA");
      bTungguDownload = 1;
    }
  });
  server.on("/datasensor", HTTP_GET, [](AsyncWebServerRequest *request){
    request->send_P(200, "text/plain", SendGabunganChart().c_str());
  });
  server.onNotFound([](AsyncWebServerRequest *request) {
    request->send(404, "text/plain", "Not Found");
  });
  server.begin();
}



// void vInitVelocity(){
//   Wire.begin();
//   int ret = iInitSensorSPD810(1);
//   if (ret == 0) {
//     Serial.print("iInitSensorSPD810(1): success\n");
//   } else {
//     Serial.print("iInitSensorSPD810(1): failed, ret = ");
//     Serial.println(ret);
//     while (true) {
//       delay(1000);
//     }
//   }
// }
bool bRetryInitVelocity;
bool bRetryInitPressure;
void vInitVelocity(){
  Wire.begin();
  int ret = iInitSensorSPD810(1);
  if (ret == 0) {
    Serial.print("iInitSensorSPD810(1): success\n");
    bRetryInitVelocity = 0;
  } else {
    Serial.print("iInitSensorSPD810(1): failed, ret = ");
    Serial.println(ret);
    bRetryInitVelocity = 1;
    // return; // Keluar dari fungsi jika inisialisasi gagal
  }
}

void vInitPressure(){
  Wire1.begin(SDA_2, SCL_2);
  int ret2 = iInitSensorSPD810(2);
  if (ret2 == 0) {
    Serial.print("iInitSensorSPD810(2): success\n");
    bRetryInitPressure = 0;
  } else {
    Serial.print("iInitSensorSPD810(2): failed, ret = ");
    Serial.println(ret2);
    bRetryInitPressure = 1;
    // return; // Keluar dari fungsi jika inisialisasi gagal
  }
}
// void vInitPressure(){
//   Wire1.begin(SDA_2, SCL_2);
//   int ret2 = iInitSensorSPD810(2);
//   if (ret2 == 0) {
//     Serial.print("iInitSensorSPD810(2): success\n");
//   } else {
//     Serial.print("iInitSensorSPD810(2): failed, ret = ");
//     Serial.println(ret2);
//     while (true) {
//       delay(1000);
//     }
//   }
// }


void vReadVelocity(){
  int ret = readSample(1);
  float RawVelocity = 0;
  if (ret == 0) {
      float DataPascal = mDifferentialPressure;
       if (DataPascal <= 0 ){
        DataPascal = 0;
      }
      RawVelocity = sqrt(2 * DataPascal / 1.225);
      if (RawVelocity <= 0 ){
        RawVelocity = 0;
        fVelocity = RawVelocity;
      }
      else {
        fVelocity = RawVelocity * fCalVelM + fCalVelB;
        Serial.print("RawVelocity:");
        Serial.print(RawVelocity);
        Serial.println(" m/s");
      }
      Serial.print("Velocity:");
      Serial.print(fVelocity);
      Serial.println(" m/s");
      // Serial.print("Temp: ");
      // Serial.print(getTemperature());
      // Serial.print("C\n");
  } else {
      // Serial.print("Error in readSample(), ret = ");
      // Serial.println(ret);
  }
}
void vReadPressure(){
  int ret2 = readSample(2);
  float RawPressure = 0;
  if (ret2 == 0) {
      RawPressure = mDifferentialPressure2;
      Serial.print("RawPressure:");
      Serial.print(RawPressure);
      Serial.println(" Pa");
      if (RawPressure <= 0){
        RawPressure = 0;
        fPressure = RawPressure;
      }
      else {
        fPressure = RawPressure * fCalPresM + fCalPresB;
        // Serial.print("RawPressure:");
        // Serial.print(RawPressure);
        // Serial.println(" Pa");
      }
      Serial.print("fPressure:");
      Serial.print(fPressure);
      Serial.println(" Pa");
      // Serial.print("Temp: ");
      // Serial.print(sdp2.getTemperature());
      // Serial.print("C\n");
  } else {
      // Serial.print("Error in readSample(), ret = ");
      // Serial.println(ret2);
  }
}
void vCheckAndReadTemp(){
  if (iServerAddress == 4) {
    vMAX6675_On(); 
    delay(500);
    vInitMAX6675();  
    int retry = 0;
    while (fTempC <= -999 && retry <= 3) {
      delay(250);
      vReadTempMAX6675();
      retry++;
      Serial.println(retry);
    }
    fHumidity = NAN;
  }
  else {
    //ambil data suhu
    vInitBME280();
    int retry = 0;
    while (fTempC <= -999 && fHumidity <= -999 && retry <= 3) {
      vReadTempBME280();
      retry++;
      Serial.println(retry);
    }
  }
}
void vCheckAndReadVelocity(){
  if (iServerAddress > 4 && iServerAddress != 10){
    Serial.println("vCheckAndReadVelocity");
    vInitVelocity();
    int retry = 0;
    while (fVelocity <= -999 && retry <= 3) {
      if (bRetryInitVelocity){
        vInitVelocity();
      }
      vReadVelocity();
      retry++;
      Serial.println("vReadVelocity retry =");
      Serial.println(retry);
    }
    if (fVelocity < 0){
      fVelocity = 0;
    }
  }
  else {
    fVelocity = NAN;
  }
}
void vCheckAndReadPressure(){
  if (iServerAddress == 8 || iServerAddress == 9){
    Serial.println("vCheckAndReadPressure");
    vInitPressure();
    int retry = 0;
    while (fPressure <= -999 && retry <= 3) {
      if (bRetryInitPressure){
        vInitPressure();
      }
      vReadPressure();
      retry++;
      Serial.println("ReadPressure retry =");
      Serial.println(retry);
    }
  }
  else {
    fPressure = NAN;
  }
}
void vCheckAndReadPower(){
  if (iServerAddress == 10){
    vADS1115Init();
    for (int i = 0; i < 5; i++){
      vReadADCtoVoltage();
      vCalculatePower(fVoltageADC, 100, 5, 5, 1);
    }
  }
  else {
    fPower = NAN;
  }
}

void vWifiAPMode() {
  Serial.print("Wifi Restart");
  WiFi.mode(WIFI_OFF);
  WiFi.mode(WIFI_AP);
  WiFi.softAP(ssidAP, passwordAP);
  // Mengganti alamat IP access point
  WiFi.softAPConfig(newIP, IPAddress(192, 168, 4, 1), IPAddress(255, 255, 255, 0));
  Serial.println("Access Point started");
  Serial.print("SSID AP: ");
  Serial.println(ssidAP);
  Serial.print("Password AP: ");
  Serial.println(passwordAP);
  // Serial.println(WiFi.localIP());
}
void vOpenWebServer(){
  vWifiAPMode();
  vAsyncWebServer();
  vDisplayText("WEB", "SERVER");
}
void vReconnectingWifi(){
  if (millis1sec > millis()) {  //reset millis jika sudah overflow
    millis1sec = millis();
  }
  if (millis() - millis1sec > 10000) {  //every 10sec
    millis1sec = millis();
    if (!WiFi.isConnected()) {
      Serial.println("Try To Reconnect...");
      WiFi.disconnect();
      WiFi.mode(WIFI_STA);
      WiFi.begin(ssid, password);
      Serial.println("\nConnected to WiFi as STA");
    }
  }
}
void vCheckMode(){
  // driver.setModeIdle();
  uint8_t test = driver.spiRead(0x01)& 0b00000111;
  Serial.println(" ");
  Serial.print("Mode=");
  Serial.println(test);
  if (test ==5){
    Serial.println("ModeReceive");
  }
  else{
    Serial.println("BukanModeReceive");
  }
}

bool KirimDataSebelumMati;
void vDisplayFirstWakeup() {  //SOFI
  char text1[20];
  sprintf(text1, "SENSOR %d", iServerAddress - 1);
  vDisplayText(text1, "WAKEUP ALL");
}
void vOnOledRepeater(){
  vOled_TrigOn();
  vInitOled();
  vDisplayRepeater();   
}
void vOnOledAllWakeup(){
  vOled_TrigOn();
  vInitOled();
  vDisplayFirstWakeup();   
}

void vSendWakeupLora(){
  vLora_TrigOn();  // cek kembali perlu atau tidak? karena lora harus tetap on
  vLoRa_On();
  vInitLora();                                    //SOFI
  uint8_t messageForceWake[] = "WAKE";                      //SOFI
  driver.send(messageForceWake, sizeof(messageForceWake));  //SOFI
}
//========================== SETUP ============================//
void setup() {
  Serial.begin(115200);
  Serial.println(" ");
  Serial.println("Alat ON");
  print_wakeup_reason();
  Serial.print("WakeUpReason=");
  Serial.println(WakeUpReason);
  Serial.print("bAwalNyala= ");
  Serial.println(bAwalNyala);
  vEEPROMRead();
  vPinModeSetup();
  // Inisialisasi Trigger external wakeup
  vInitExInterrupOled();
  InisialisasiInterrup();
  // Tanya WakeUp Karena apa?
  vBME_MAX_TrigOn();
  vOled_TrigOn();
  vInitOled();
  // SDCARD CSV
  // vCheckHeader("/DataLogger.csv"); // RIFKY
  //Ambil data jam
  vInitRTC();
  vGetTimeRTC();
  if (WakeUpReason == LORA && CurrentTime - LastSendDataTimeRTC >= (iTimePeriodicSensor * 60) - 10){
    Serial.println("Sudah waktunya mengirim, karena 10 detik lagi harus mengirim");
    // WakeUpReason = TIMER;
    // LoRaMode = TRANSMIT_MODE;
    // UpdateCurrentTime=1;
    KirimDataSebelumMati = 1;
  }
  if (WakeUpReason == LORA) {
    vOnOledRepeater();
    vSendWakeupLora();
  } 
  else {
    //Ambil data tegangan baterai
    vCheckAndReadTemp();
    vCheckAndReadVelocity();   // sensor 5-9
    vCheckAndReadPressure();  // sensor 8-9
    vCheckAndReadPower();     // sensor 10
    vReadVoltageBMS();
    if (WakeUpReason == OLED) {
      vOled_TrigOn();
      vInitOled();
      char First[10];
      char Second[10];
      sprintf(First, "Ver %d" , VERSION);
      sprintf(Second, "Sensor %d", iServerAddress-1);
      vDisplayText(First, Second);
      delay(3000);
      vHOMELayout();
    }
    else {
      vSDCard_TrigOn();
      vSDCard_On();
      vInitSDCard();
      if (WakeUpReason == TIMER || bAwalNyala == 1) {
        vCheckHeader("/DataLogger.csv");
        vWritetoSDCard(iServerAddress-1,VoltageBattery,fTempC,fHumidity,fVelocity,fPressure,fPower,iRSSIFeedback);
        bAwalNyala = 0;
      }
      vPrepareDataToPusat(VoltageBattery, fTempC, fHumidity, fVelocity, fPressure, fPower, iRSSIFeedback);
      vOnOledAllWakeup();
      vSendWakeupLora();
      delay(TIME_WAIT_WAKEUP_ALL_DEVICE);
      //Nyalakan Lora
      // vLora_TrigOn();
      // vLoRa_On();
      // vInitLora();
    }
  }
  if (WakeUpReason == OLED){
    TimeOutDeepsleep = TIMEOUT_DEEPSLEEP_OLED;
  }
  else if (LoRaMode == RECEIVER_MODE) {
    TimeOutDeepsleep = TIMEOUT_DEEPSLEEP_RECEIVE;  // SOFI
  }
  else {
    TimeOutDeepsleep = TIMEOUT_DEEPSLEEP_TRANSMIT;  // SOFI
  }
  TimeSaveData = iTimePeriodicSensor;
  Serial.print("bWaktuMappingRute = ");
  Serial.println(bWaktuMappingRute);
  Serial.print("iCounterMap = ");
  Serial.println(iCounterMap);
  Serial.print("nodeId = ");
  Serial.println(nodeId);
  Serial.print("iTotalNode = ");
  Serial.println(iTotalNode);
  Serial.print("TimeOutDeepsleep = ");
  Serial.println(TimeOutDeepsleep);
}

void loop() {
  if (WakeUpReason == OTA) {
    if (bStartWebServer == 0) {
      vOpenWebServer();
      bStartWebServer = 1;
    }
    else if (bStartWebServer == 2) {
      if (WiFi.isConnected()) {
        updateFirmware();
        Serial.println("updateFirmware");
        bStartWebServer = 0;
      } else {
        vReconnectingWifi();
      }
    }
  }
  else if (WakeUpReason == OLED) {
    if (millis() - LastTime >= 1000) {
      LastTime = millis();
      iCounterChangeDisplay++;
      if (digitalRead(PIN_IN_OLED_BT) == 0) {
        iCounter5s++;
        Serial.println(iCounter5s);
      }
      vGetTimeRTC();
      if (iServerAddress > 4){
        if (iCounterChangeDisplay >= 6){
          if (iServerAddress == 10){
            MENU = HOME_LAYOUT_3;
            vCheckMenuDisplay();
            vDisplaySensorPower();
          }
          else {
            MENU = HOME_LAYOUT_2;
            vCheckMenuDisplay();
            vDisplaySensorVelPress();
          }
        }
        else {
            vDisplaySensorTempHum();
        }
      }
      else {
          vDisplaySensorTempHum();
      }
      if (iServerAddress > 4 && iServerAddress != 10){
        vReadVelocity();
        if (iServerAddress == 8 || iServerAddress == 9){
          vReadPressure();
        }
      }
      else if (iServerAddress == 10){
        vReadADCtoVoltage();
        vCalculatePower(fVoltageADC, 100, 5, 5, 1);
      }
      if (iServerAddress != 4){
        vReadTempBME280();
      }
      if (iCounter5s > 5) {
        iCounter5s = 6;
        WakeUpReason = OTA;
        WiFi.begin(ssid, password);
      }
    }
  }
  else {
    if (LoRaMode == RECEIVER_MODE) {
      if (driver.available()){
        vReceiveDataLoRa();
        Serial.println("Ada Data Repeatermasuk");
        if (TimeOutDeepsleep * 1000 - millis() < 10000){
          TimeOutDeepsleep = millis()/1000 + 10;
          Serial.print("TimeOutDeepsleep = ");
          Serial.println(TimeOutDeepsleep);
        }
      }
      
      // vGetTimeRTC_Receive();
      // if (Next_RTC_Transmit_Wakeup_Time - 2 < CurrentTime){
      //   vDeepSleep();
      // }
    }
    else if (LoRaMode == TRANSMIT_MODE) {
      vSendDataViaLoRa();
    }
  }

  if (bTungguDownload == 1) {
    unsigned long currentMillis = millis();
    if (currentMillis - prevMills >= interval) {
      prevMills = currentMillis;
      Counter++;
      Serial.print("COUNTER: ");
      Serial.println(Counter);
      if (Counter > 30) {
        display.clearDisplay();  // Bersihkan layar OLED
        display.display();       // Tampilkan pesan
        vTrigger_Off();
        Serial.println("bTungguDownload == 1 Waktunya DeepSleep");
        iCounterRetry = 0;   //SOFI
        while(driver.available()){
          vReceiveDataLoRa();  //SOFI
        }
        vDeepSleep();
      }
    }
  }
  else {
    //Go to sleep now if in receiving mode
    if ((millis() > TimeOutDeepsleep * 1000) && WakeUpReason != OTA && bWaktuMappingRute == 0) {
      display.clearDisplay();  // Bersihkan layar OLED
      display.display();       // Tampilkan pesan
      vTrigger_Off();
      Serial.println("(millis() > TimeOutDeepsleep * 1000) Waktunya DeepSleep");
      iCounterRetry = 0;   //SOFI
      while(driver.available()){
        vReceiveDataLoRa();  //SOFI
      }
      vDeepSleep();
    }
    if ((millis() > 300 * 1000) && WakeUpReason == OTA) {
      display.clearDisplay();  // Bersihkan layar OLED
      display.display();       // Tampilkan pesan
      vTrigger_Off();
      Serial.println("(millis() > 300 * 1000) Waktunya DeepSleep");
      iCounterRetry = 0;   //SOFI
      while(driver.available()){
        vReceiveDataLoRa();  //SOFI
      }
      vDeepSleep();
    }
  }
}


