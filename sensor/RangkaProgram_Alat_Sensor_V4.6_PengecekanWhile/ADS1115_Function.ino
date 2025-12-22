void vADS1115Init(){
  if (!ads.begin()) {
    Serial.println("Tidak dapat mendeteksi ADS1115. Periksa koneksi.");
  }
  else {
    // Jika berhasil, cetak pesan bahwa ADS1115 siap
    Serial.println("ADS1115 siap!");
    // Set penguatan (gain) jika diperlukan, default adalah GAIN_TWOTHIRDS
    // ads.setGain(GAIN_TWOTHIRDS);
  }
}

void vReadADCtoVoltage() {
  int16_t maxADC = 0; // Inisialisasi untuk nilai ADC maksimum
  unsigned long startMillis = millis(); // Catat waktu mulai
  for (int i = 0; i < 100; i++) {
    // Baca nilai dari channel 0
    ADC0 = ads.readADC_SingleEnded(0);
    // Simpan nilai ADC tertinggi
    if (ADC0 > maxADC) {
      maxADC = ADC0;
    }
    // Tunggu sekitar 20 ms sebelum pengambilan sampel berikutnya
    // untuk mencapai 50 sampel dalam 1 detik
    delay(3);
  }
  // Konversi nilai ADC tertinggi ke voltase
  fVoltageADC = maxADC * 0.1875 / 1000.0;
  // Cetak nilai ADC maksimum dan tegangan ke Serial Monitor
  Serial.print("Nilai ADC Tertinggi: "); Serial.println(maxADC);
  Serial.print("Voltage: "); Serial.println(fVoltageADC, 4);
}

void vCalculatePower(float Sens, int CTMotorP, int CTMotorS, int CTSensorP, int CTSensorS) {
  float fRealCurrent;
  float fPowerRAW;
  float fVrms;
  float fRawCurrent;
  Sens = Sens - 1.65;
  Serial.print("Voltage: "); Serial.println(Sens, 4);
  // Menghitung nilai fVrms
  fVrms = Sens / 1.4142;
  Serial.print("fVrms (Voltage RMS): ");
  Serial.println(fVrms, 4);
  // Menghitung nilai fRawCurrent
  float BeforfRawCurrent = (fVrms / CTSensorS) * CTSensorP;
  fRawCurrent = BeforfRawCurrent * 1.1696 - 0.2206;
  Serial.print("fRawCurrent (Raw Current): ");
  Serial.println(fRawCurrent, 4);

  fRealCurrent = fRawCurrent * fCalVelM + fCalVelB;
  // Menghitung nilai fRealCurrent
  // fRealCurrent = (fRawCurrent / CTMotorS) * CTMotorP;
  // Serial.print("fRealCurrent (Real Current): ");
  // Serial.println(fRealCurrent, 4);
  // Menghitung nilai fPowerRAW
  // fPowerRAW = fRealCurrent * 220;
  // Serial.print("fPowerRAW (Power): ");
  // Serial.println(fPowerRAW, 4);

  fPowerRAW = fRawCurrent * 1000 * fCalPresB * 3;
  fPower = fPowerRAW;
  Serial.print("fPower (Power): ");
  Serial.println(fPower, 4);
  if (fPower < 0){
    fPower = 0;
  }
}
