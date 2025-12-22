void vSerialPrintResponse(){
  // Print parsed values for debugging
  Serial.print("Last Version: ");
  Serial.println(iLastVersion);
  Serial.print("Total Node: ");
  Serial.println(iTotalNode);
  Serial.print("Cal Bat Pusat: ");
  Serial.println(fCalBatPusat);
  for (int i = 1; i <= 3; i++) {
    Serial.print("Cal Bat S[");
    Serial.print(i);
    Serial.print("]: ");
    Serial.println(fCalBatS[i]);
  }
  Serial.print("Time Report Periodic: ");
  Serial.println(iTimeReportPeriodic);
  Serial.print("Time Periodic Sensor: ");
  Serial.println(iTimePeriodicSensor);
  for (int i = 1; i <= 3; i++) {
    Serial.print("Cal Temp M[");
    Serial.print(i);
    Serial.print("]: ");
    Serial.println(fCalTempM[i]);
  }
  for (int i = 1; i <= 3; i++) {
    Serial.print("Cal Temp B[");
    Serial.print(i);
    Serial.print("]: ");
    Serial.println(fCalTempB[i]);
  }
  for (int i = 1; i <= 3; i++) {
    Serial.print("Cal Hum M[");
    Serial.print(i);
    Serial.print("]: ");
    Serial.println(fCalHumM[i]);
  }
  for (int i = 1; i <= 3; i++) {
    Serial.print("Cal Hum B[");
    Serial.print(i);
    Serial.print("]: ");
    Serial.println(fCalHumB[i]);
  }
  Serial.print("Jumlah Sensor: ");
  Serial.println(iJumlahSensor);
  Serial.print("CRC32 Web: ");
  Serial.println(CRC32Web);
}
void vSerialPrintResponse(int iLastVersionTemp, int iTotalNodeTemp, int iTotalRepeaterTemp, float fCalBatPusatTemp, int iTimeReportPeriodicTemp, int iTimePeriodicSensorTemp, int iJumlahSensorTemp, const char* CRC32WebCharTemp, 
                          float fCalBatSTemp[], float fCalTempBTemp[], float fCalTempMTemp[], float fCalHumBTemp[], float fCalHumMTemp[]) {
  // Print parsed values for debugging
 
  Serial.print("Last Version (Temp): ");
  Serial.println(iLastVersionTemp);
  Serial.print("Total Node (Temp): ");
  Serial.println(iTotalNodeTemp);
  Serial.print("Total Repeater (Temp): ");
  Serial.println(iTotalRepeaterTemp);
  Serial.print("Cal Bat Pusat (Temp): ");
  Serial.println(fCalBatPusatTemp);
  Serial.print("Time Report Periodic (Temp): ");
  Serial.println(iTimeReportPeriodicTemp);
  Serial.print("Time Periodic Sensor (Temp): ");
  Serial.println(iTimePeriodicSensorTemp);
  Serial.print("Jumlah Sensor: ");
  Serial.println(iJumlahSensorTemp);
  Serial.print("CRC32 Web: ");
  Serial.println(CRC32WebCharTemp);

  for (int i = 1; i <= 3; i++) {
    Serial.print("Cal Bat S[");
    Serial.print(i);
    Serial.print("] (Temp): ");
    Serial.println(fCalBatSTemp[i]);
  }
  
  for (int i = 1; i <= 3; i++) {
    Serial.print("Cal Temp M[");
    Serial.print(i);
    Serial.print("] (Temp): ");
    Serial.println(fCalTempMTemp[i]);
  }
  for (int i = 1; i <= 3; i++) {
    Serial.print("Cal Temp B[");
    Serial.print(i);
    Serial.print("] (Temp): ");
    Serial.println(fCalTempBTemp[i]);
  }
  for (int i = 1; i <= 3; i++) {
    Serial.print("Cal Hum M[");
    Serial.print(i);
    Serial.print("] (Temp): ");
    Serial.println(fCalHumMTemp[i]);
  }
  for (int i = 1; i <= 3; i++) {
    Serial.print("Cal Hum B[");
    Serial.print(i);
    Serial.print("] (Temp): ");
    Serial.println(fCalHumBTemp[i]);
  }

}

void vSerialPayloadData(){
  Serial.print("Timestamp: ");
  Serial.println(sTimeUpdate.c_str());
  Serial.print("Temp1: ");
  Serial.println(suhu[1][1]);
  Serial.print("Hum1: ");
  Serial.println(kelembaban[1][1]);
  Serial.print("Bat1: ");
  Serial.println(baterai[1][1]);
  Serial.print("Signal1: ");
  Serial.println(signalrssi[1][1]);
  Serial.print("Kondisi1: ");
  Serial.println(Kondisi[1].c_str());
  Serial.print("Temp2: ");
  Serial.println(suhu[2][1]);
  Serial.print("Hum2: ");
  Serial.println(kelembaban[2][1]);
  Serial.print("Bat2: ");
  Serial.println(baterai[2][1]);
  Serial.print("Signal2: ");
  Serial.println(signalrssi[2][1]);
  Serial.print("Kondisi2: ");
  Serial.println(Kondisi[2].c_str());
  Serial.print("Temp3: ");
  Serial.println(suhu[3][1]);
  Serial.print("Hum3: ");
  Serial.println(kelembaban[3][1]);
  Serial.print("Bat3: ");
  Serial.println(baterai[3][1]);
  Serial.print("Signal3: ");
  Serial.println(signalrssi[3][1]);
  Serial.print("Kondisi3: ");
  Serial.println(Kondisi[3].c_str());
  Serial.println(" ");
}
// void vUpdateResponseToEEPROM(){
//   Serial.println("vUpdateResponseToEEPROM");

//   Serial.print("Old iTotalNode: "); Serial.print(oldTotalNode);
//   Serial.print(", New iTotalNode: "); Serial.println(iTotalNode);

//   Serial.print("Old iTimeReportPeriodic: "); Serial.print(oldTimeReportPeriodic);
//   Serial.print(", New iTimeReportPeriodic: "); Serial.println(iTimeReportPeriodic);

//   Serial.print("Old iTimePeriodicSensor: "); Serial.print(oldTimePeriodicSensor);
//   Serial.print(", New iTimePeriodicSensor: "); Serial.println(iTimePeriodicSensor);

//   Serial.print("Old iJumlahSensor: "); Serial.print(oldJumlahSensor);
//   Serial.print(", New iJumlahSensor: "); Serial.println(iJumlahSensor);

//   Serial.print("Old fCalBatPusat: "); Serial.print(oldCalBatPusat, 6);
//   Serial.print(", New fCalBatPusat: "); Serial.println(fCalBatPusat, 6);

//   for (int i = 1; i <= iJumlahSensor; i++) {
//     Serial.print("Sensor "); Serial.println(i);
    
//     Serial.print("  Old fCalBatS: "); Serial.print(oldCalBatS[i], 6);
//     Serial.print(", New fCalBatS: "); Serial.println(fCalBatS[i], 6);

//     Serial.print("  Old fCalTempM: "); Serial.print(oldCalTempM[i], 6);
//     Serial.print(", New fCalTempM: "); Serial.println(fCalTempM[i], 6);

//     Serial.print("  Old fCalTempB: "); Serial.print(oldCalTempB[i], 6);
//     Serial.print(", New fCalTempB: "); Serial.println(fCalTempB[i], 6);

//     Serial.print("  Old fCalHumM: "); Serial.print(oldCalHumM[i], 6);
//     Serial.print(", New fCalHumM: "); Serial.println(fCalHumM[i], 6);

//     Serial.print("  Old fCalHumB: "); Serial.print(oldCalHumB[i], 6);
//     Serial.print(", New fCalHumB: "); Serial.println(fCalHumB[i], 6);

//     Serial.print("  Old fCalVeloM: "); Serial.print(oldCalVeloM[i], 6);
//     Serial.print(", New fCalVeloM: "); Serial.println(fCalVeloM[i], 6);

//     Serial.print("  Old fCalVeloB: "); Serial.print(oldCalVeloB[i], 6);
//     Serial.print(", New fCalVeloB: "); Serial.println(fCalVeloB[i], 6);

//     Serial.print("  Old fCalPresM: "); Serial.print(oldCalPresM[i], 6);
//     Serial.print(", New fCalPresM: "); Serial.println(fCalPresM[i], 6);

//     Serial.print("  Old fCalPresB: "); Serial.print(oldCalPresB[i], 6);
//     Serial.print(", New fCalPresB: "); Serial.println(fCalPresB[i], 6);
//   }

//   Serial.print("Old CRC32Web: "); Serial.print(oldCRC32Web);
//   Serial.print(", New CRC32Web: "); Serial.println(CRC32Web);

//   Serial.printf("OLD_LAST_VERSION: %d, newVersion: %d\n", OLD_LAST_VERSION, iLastVersion); 

//   if (iLastVersion != OLD_LAST_VERSION) {
//     bOTAStart=1;
//     OTAretry=0;
//     Serial.println("UPDATEOTA");
//   }

//   oldTotalNode = iTotalNode;
//   oldTimeReportPeriodic = iTimeReportPeriodic;
//   oldTimePeriodicSensor = iTimePeriodicSensor;
//   oldJumlahSensor = iJumlahSensor;
//   oldCalBatPusat = fCalBatPusat;
//   for (int i = 1; i <= iJumlahSensor; i++) {
//     oldCalBatS[i] = fCalBatS[i];
//     oldCalTempM[i] = fCalTempM[i];
//     oldCalTempB[i] = fCalTempB[i];
//     oldCalHumM[i] = fCalHumM[i];
//     oldCalHumB[i] = fCalHumB[i];
//     oldCalVeloM[i] = fCalVeloM[i];
//     oldCalVeloB[i] = fCalVeloB[i];
//     oldCalPresM[i] = fCalPresM[i];
//     oldCalPresB[i] = fCalPresB[i];
//   }
//   strcpy(oldCRC32Web, CRC32Web);
//   Serial.println("Selesai Update EEPROM");
// }

void vUpdateResponseToEEPROM(){
  Serial.println("vUpdateResponseToEEPROM");
  //UPDATE RESPONSE DATA KE EEPROM
  if (iTotalNode != oldTotalNode) {
    vUpiTotalNodeEEPROM();
    EEPROM.get(getEepromMemory(2), iTotalNode);
    Serial.print("1. iTotalNode = ");
    Serial.println(iTotalNode);
  }
  if (iTimeReportPeriodic != oldTimeReportPeriodic) {
    vUpiTimeReportPeriodicEEPROM();
    EEPROM.get(getEepromMemory(4), iTimeReportPeriodic);
    Serial.print("2. iTimeReportPeriodic = ");
    Serial.println(iTimeReportPeriodic);
  }
  if (iTimePeriodicSensor != oldTimePeriodicSensor) {
    vUpiTimePeriodicSensorEEPROM();
    EEPROM.get(getEepromMemory(5), iTimePeriodicSensor);
    Serial.print("3. iTimePeriodicSensor = ");
    Serial.println(iTimePeriodicSensor);
  }
  if (iJumlahSensor != oldJumlahSensor) {
    vUpiJumlahSensorEEPROM();
    EEPROM.get(getEepromMemory(57), iJumlahSensor);
    Serial.print("4. iJumlahSensor = ");
    Serial.println(iJumlahSensor);
  }
  if (fCalBatPusat != oldCalBatPusat) {
    vUpfCalBatPusatEEPROM();
    EEPROM.get(getEepromMemory(3), fCalBatPusat);
    Serial.print("5. fCalBatPusat = ");
    Serial.println(fCalBatPusat);
  }
  if (iTotalRepeater != oldTotalRepeater) {
    vUpiTotalRepeaterEEPROM();
    EEPROM.get(getEepromMemory(108), iTotalRepeater);
    Serial.print("6. iTotalRepeater = ");
    Serial.println(iTotalRepeater);
  }
  
  for (int i = 1; i <= iJumlahSensor; i++) {
    if (fCalBatS[i] != oldCalBatS[i]) {
      vUpfCalBatS_EEPROM(i);
    }
    if (fCalTempM[i] != oldCalTempM[i]) {
      vUpfCalTempM_EEPROM(i);
    }
    if (fCalTempB[i] != oldCalTempB[i]) {
      vUpfCalTempB_EEPROM(i);
    }
    if (fCalHumM[i] != oldCalHumM[i]) {
      vUpfCalHumM_EEPROM(i);
    }
    if (fCalHumB[i] != oldCalHumB[i]) {
      vUpfCalHumB_EEPROM(i);
    }
    if (fCalVeloM[i] != oldCalVeloM[i]) {
      vUpfCalVeloM_EEPROM(i);
    }
    if (fCalVeloB[i] != oldCalVeloB[i]) {
      vUpfCalVeloB_EEPROM(i);
    }
    if (fCalPresM[i] != oldCalPresM[i]) {
      vUpfCalPresM_EEPROM(i);
    }
    if (fCalPresB[i] != oldCalPresB[i]) {
      vUpfCalPresB_EEPROM(i);
    }
  }
  for (int i = 1; i <= iTotalRepeater; i++) {
    if (fCalBatR[i] != oldCalBatR[i]) {
      vUpfCalBatR_EEPROM(i);
    }
  }
  Serial.print("Old CRC32Web: "); Serial.print(oldCRC32Web);
  Serial.print(" -> New CRC32Web: "); Serial.println(CRC32Web);
  if (strcmp(CRC32Web, oldCRC32Web) != 0) {
    vUpCRC32WebEEPROM();
    EEPROM.get(getEepromMemory(6), CRC32Web);
    Serial.print("7. CRC32Web = ");
    Serial.println(CRC32Web);
  }

  Serial.printf("OLD_LAST_VERSION: %d, newVersion: %d\n", OLD_LAST_VERSION, iLastVersion); 
  if (iLastVersion != OLD_LAST_VERSION) {
    bOTAStart=1;
    OTAretry=0;
    Serial.println("UPDATEOTA");
  }

  oldTotalNode = iTotalNode;
  oldTimeReportPeriodic = iTimeReportPeriodic;
  oldTimePeriodicSensor = iTimePeriodicSensor;
  oldJumlahSensor = iJumlahSensor;
  oldCalBatPusat = fCalBatPusat;
  for (int i = 1; i <= iJumlahSensor; i++) {
    oldCalBatS[i] = fCalBatS[i];
    oldCalTempM[i] = fCalTempM[i];
    oldCalTempB[i] = fCalTempB[i];
    oldCalHumM[i] = fCalHumM[i];
    oldCalHumB[i] = fCalHumB[i];
  }
  strcpy(oldCRC32Web, CRC32Web);
  Serial.println("Selesai Update EEPROM");
}

void vParsingResponseWeb(String response){
  // Local variables to temporarily store parsed data
  int iLastVersionTemp, iTotalNodeTemp, iTotalRepeaterTemp, iTimeReportPeriodicTemp, iTimePeriodicSensorTemp, iJumlahSensorTemp;
  float fCalBatPusatTemp, fCalBatSTemp[4], fCalTempBTemp[4], fCalTempMTemp[4], fCalHumBTemp[4], fCalHumMTemp[4];
  char CRC32WebCharTemp[12];

  sscanf(response.c_str(), "%d,%d,%d,%f,%d,%d,%d,%8s,%f,%f,%f,%f,%f,%f,%f,%f,%f,%f,%f,%f,%f,%f,%f",
           &iLastVersionTemp, &iTotalNodeTemp, &iTotalRepeaterTemp, &fCalBatPusatTemp, &iTimeReportPeriodicTemp, &iTimePeriodicSensorTemp, &iJumlahSensorTemp, &CRC32WebCharTemp, 
           &fCalBatSTemp[1], &fCalHumBTemp[1], &fCalHumMTemp[1], &fCalTempBTemp[1], &fCalTempMTemp[1],
           &fCalBatSTemp[2], &fCalTempBTemp[2], &fCalTempMTemp[2], &fCalHumBTemp[2], &fCalHumMTemp[2], 
           &fCalBatSTemp[3], &fCalTempBTemp[3], &fCalTempMTemp[3], &fCalHumBTemp[3], &fCalHumMTemp[3]);

  // sscanf(response.c_str(),"%d,%d,%d,%f,%d,%d,%d,%s, %f,%f,%f,%f,%f, %f,%f,%f,%f,%f, %f,%f,%f,%f,%f,",&iLastVersion,&iTotalNode,&iTotalRepeater,&fCalBatPusat,&iTimeReportPeriodic,&iTimePeriodicSensor,&iJumlahSensor,&CRC32Web,&fCalBatS[1],&fCalTempB[1],&fCalTempM[1],&fCalHumB[1],&fCalHumM[1],&fCalTempB[1],
  // &fCalBatS[2],&fCalTempB[2],&fCalTempM[2],&fCalHumB[2],&fCalHumM[2],&fCalTempB[2],&fCalBatS[3],&fCalTempB[3],&fCalTempM[3],&fCalHumB[3],&fCalHumM[3],&fCalTempB[3]);
  // Print parsed values for debugging
  vSerialPrintResponse(iLastVersionTemp, iTotalNodeTemp, iTotalRepeaterTemp, fCalBatPusatTemp, iTimeReportPeriodicTemp, iTimePeriodicSensorTemp, iJumlahSensorTemp, CRC32WebCharTemp, 
                         fCalBatSTemp, fCalTempBTemp, fCalTempMTemp, fCalHumBTemp, fCalHumMTemp);
  // Assign parsed values to main variables
  iLastVersion = iLastVersionTemp;
  iTotalNode = iTotalNodeTemp;
  iTotalRepeater = iTotalRepeaterTemp;
  fCalBatPusat = fCalBatPusatTemp;
  iTimeReportPeriodic = iTimeReportPeriodicTemp;
  iTimePeriodicSensor = iTimePeriodicSensorTemp;
  iJumlahSensor = iJumlahSensorTemp;
  strcpy(CRC32Web, CRC32WebCharTemp);
  for (int i = 1; i <= 3; i++) {
    fCalBatS[i] = fCalBatSTemp[i];
    fCalTempB[i] = fCalTempBTemp[i];
    fCalTempM[i] = fCalTempMTemp[i];
    fCalHumB[i] = fCalHumBTemp[i];
    fCalHumM[i] = fCalHumMTemp[i];
  }
                  
  vSerialPrintResponse();
  vUpdateResponseToEEPROM();
}
void vParsingResponseWebV2(const char* jsonResponse){
  // Tentukan jumlah sensor dan repeater berdasarkan JSON
  const int jumlahSensor = 9;
  // const int jumlahRepeater = 8;


  // Deklarasi array untuk menyimpan data dari JSON sebagai float
  float calTempM[jumlahSensor + 1];
  float calHumB[jumlahSensor + 1];
  float calPresM[jumlahSensor + 1];
  float calVelM[jumlahSensor + 1];
  float calHumM[jumlahSensor + 1];
  float calVelB[jumlahSensor + 1];
  float calTempB[jumlahSensor + 1];
  float calPresB[jumlahSensor + 1];
  float calBat[jumlahSensor + 1];

  // Deklarasi array untuk repeater
  // float calBatRepeater[jumlahRepeater + 1];
 

  // Variabel untuk menyimpan data lainnya
  int lastVersion;
  int totalNode;
  int totalRepeater;
  float calBatPusat;
  int timeReportPeriodic;
  int timePeriodicSensor;
  int jumlahSensorParsed;
  String crc32web;

  // Parse JSON
  // DynamicJsonDocument doc(10000);
  StaticJsonDocument<10000> doc;
  DeserializationError error = deserializeJson(doc, jsonResponse);
  if (error) {
    Serial.print(F("Failed to parse JSON: "));
    Serial.println(error.f_str());
    return;
  }

  // Ambil data umum
  lastVersion = doc["lastVersion"].as<int>();
  totalNode = doc["totalNode"].as<int>();
  totalRepeater = doc["totalRepeater"].as<int>();
  calBatPusat = doc["calBatPusat"].as<float>();
  timeReportPeriodic = doc["timeReportPeriodic"].as<int>();
  timePeriodicSensor = doc["timePeriodicSensor"].as<int>();
  jumlahSensorParsed = doc["jumlahSensor"].as<int>();
  crc32web = doc["crc32web"].as<String>();
  
  // Ambil dan cetak data sensor
  Serial.println("Sensor Data:");
  JsonObject sensor = doc["sensor"];
  for (int i = 0; i < jumlahSensor; i++) {
    JsonObject sensorData = sensor[String(i)];
    calTempM[i + 1] = sensorData["calTempM"].as<float>();
    calHumB[i + 1] = sensorData["calHumB"].as<float>();
    calPresM[i + 1] = sensorData["calPresM"].as<float>();
    calVelM[i + 1] = sensorData["calVelM"].as<float>();
    calHumM[i + 1] = sensorData["calHumM"].as<float>();
    calVelB[i + 1] = sensorData["calVelB"].as<float>();
    calTempB[i + 1] = sensorData["calTempB"].as<float>();
    calPresB[i + 1] = sensorData["calPresB"].as<float>();
    calBat[i + 1] = sensorData["calBat"].as<float>();
  }

  // Ambil dan cetak data repeater
  Serial.println("Repeater Data:");
  float calBatRepeater[iTotalRepeater + 1];
  JsonObject repeater = doc["repeater"];
  for (int i = 0; i < iTotalRepeater; i++) {
    JsonObject repeaterData = repeater[String(i)];
    calBatRepeater[i + 1] = repeaterData["calBat"].as<float>();
  }

  // Output data umum
  // Serial.println("Data Umum:");
  // Serial.printf("lastVersion: %s\n", lastVersion);
  // Serial.printf("totalNode: %d\n", totalNode);
  // Serial.printf("totalRepeater: %d\n", totalRepeater);
  // Serial.printf("calBatPusat: %.3f\n", calBatPusat);
  // Serial.printf("timeReportPeriodic: %d\n", timeReportPeriodic);
  // Serial.printf("timePeriodicSensor: %d\n", timePeriodicSensor);
  // Serial.printf("jumlahSensor: %d\n", jumlahSensorParsed);
  Serial.printf("crc32web: %s\n", crc32web.c_str());

  iTotalNode = totalNode;
  iTotalRepeater = totalRepeater;
  iLastVersion = lastVersion;
  iJumlahSensor = jumlahSensorParsed;
  iTimeReportPeriodic = timeReportPeriodic;
  iTimePeriodicSensor = timePeriodicSensor;
  fCalBatPusat = calBatPusat;
  strcpy(CRC32Web, crc32web.c_str());

  if (iLastVersion > 0 ){
    bFeedbackWebReady = 1;
    Serial.print("bFeedbackWebReady: ");
    Serial.println(bFeedbackWebReady);
  }
  Serial.println("Update :");
  Serial.printf("lastVersion: %d\n", iLastVersion);
  Serial.printf("totalNode: %d\n", iTotalNode);
  Serial.printf("totalRepeater: %d\n", iTotalRepeater);
  Serial.printf("calBatPusat: %.3f\n", fCalBatPusat);
  Serial.printf("timeReportPeriodic: %d\n", iTimeReportPeriodic);
  Serial.printf("timePeriodicSensor: %d\n", iTimePeriodicSensor);
  Serial.printf("jumlahSensor: %d\n", iJumlahSensor);
  Serial.printf("Crc32web: %s\n", CRC32Web);

  
  // Output data sensor
  Serial.println("\nSensor Data:");
  for (int i = 1; i <= jumlahSensor; i++) {
    // Serial.printf("Sensor %d: calTempM=%.3f, calHumB=%.3f, calPresM=%.3f, calVelM=%.3f, calHumM=%.3f, calVelB=%.3f, calTempB=%.3f, calPresB=%.3f, calBat=%.3f\n",
    //               i, calTempM[i], calHumB[i], calPresM[i], calVelM[i], calHumM[i], calVelB[i], calTempB[i], calPresB[i], calBat[i]);
    fCalBatS[i] = calBat[i];
    fCalTempM[i] = calTempM[i];
    fCalTempB[i] = calTempB[i];
    fCalHumM[i] = calHumM[i];
    fCalHumB[i] = calHumB[i];
    fCalVeloM[i] = calVelM[i];
    fCalVeloB[i] = calVelB[i];
    fCalPresM[i] = calPresM[i];
    fCalPresB[i] = calPresB[i];
    Serial.printf("Sensor %d: fCalTempM=%.3f, fCalHumB=%.3f, fCalPresM=%.3f, fCalVelM=%.3f, fCalHumM=%.3f, fCalVelB=%.3f, fCalTempB=%.3f, fCalPresB=%.3f, fCalBat=%.3f\n",
                  i, fCalTempM[i], fCalHumB[i], fCalPresM[i], fCalVeloM[i], fCalHumM[i], fCalVeloB[i], fCalTempB[i], fCalPresB[i], fCalBatS[i]);
  }

  // Output data repeater
  Serial.print("\nRepeater Data: ");
  Serial.println(iTotalRepeater);
  for (int i = 1; i <= iTotalRepeater; i++) {
    // Serial.printf("Repeater %d: calBatRepeater=%.3f\n", i, calBatRepeater[i]);
    fCalBatR[i] = calBatRepeater[i];
    Serial.printf("Repeater %d: fCalBatR=%.3f\n", i, fCalBatR[i]);
  }
  vUpdateResponseToEEPROM();
  vSerialEEPROM("vUpdateResponseToEEPROM");
  EEPROM.get(getEepromMemory(0), xAddress);
  Serial.println(" ");
  Serial.print("xAddress = ");
  Serial.println(xAddress);
}

void parseAndPrintJson(const String &json) {
  // Alokasi memori untuk JSON
  const size_t capacity = JSON_OBJECT_SIZE(10) + JSON_ARRAY_SIZE(9) + 9 * JSON_OBJECT_SIZE(10) + JSON_ARRAY_SIZE(8) + 8 * JSON_OBJECT_SIZE(2) + 1024;
  DynamicJsonDocument doc(capacity);

  // Parse JSON
  DeserializationError error = deserializeJson(doc, json);
  if (error) {
      Serial.print(F("deserializeJson() failed: "));
      Serial.println(error.f_str());
      return;
  }

  // Ambil dan cetak data umum
  const char* lastVersion = doc["lastVersion"];
  int totalNode = doc["totalNode"].as<int>();
  int totalRepeater = doc["totalRepeater"].as<int>();
  float calBatPusat = doc["calBatPusat"].as<float>();
  int timeReportPeriodic = doc["timeReportPeriodic"].as<int>();
  int timePeriodicSensor = doc["timePeriodicSensor"].as<int>();
  int jumlahSensor = doc["jumlahSensor"].as<int>();
  const char* crc32web = doc["crc32web"];

  Serial.println("Data Umum:");
  Serial.print("lastVersion: "); Serial.println(lastVersion);
  Serial.print("totalNode: "); Serial.println(totalNode);
  Serial.print("totalRepeater: "); Serial.println(totalRepeater);
  Serial.print("calBatPusat: "); Serial.println(calBatPusat);
  Serial.print("timeReportPeriodic: "); Serial.println(timeReportPeriodic);
  Serial.print("timePeriodicSensor: "); Serial.println(timePeriodicSensor);
  Serial.print("jumlahSensor: "); Serial.println(jumlahSensor);
  Serial.print("crc32web: "); Serial.println(crc32web);
  Serial.println();

  // Ambil dan cetak data sensor, mulai dari 1 untuk variabel
  Serial.println("Sensor Data:");
  JsonObject sensor = doc["sensor"];
  for (int i = 0; i < jumlahSensor; i++) {
      int sensorNum = i + 1;  // Index untuk variabel dimulai dari 1
      String sensorIndex = String(i);  // Index di JSON mulai dari 0
      JsonObject sensorData = sensor[sensorIndex];
      Serial.print("Sensor "); Serial.print(sensorNum); Serial.print(": ");
      Serial.print("calTempM="); Serial.print(sensorData["calTempM"].as<float>()); Serial.print(", ");
      Serial.print("calHumB="); Serial.print(sensorData["calHumB"].as<float>()); Serial.print(", ");
      Serial.print("calPresM="); Serial.print(sensorData["calPresM"].as<float>()); Serial.print(", ");
      Serial.print("calVelM="); Serial.print(sensorData["calVelM"].as<float>()); Serial.print(", ");
      Serial.print("calHumM="); Serial.print(sensorData["calHumM"].as<float>()); Serial.print(", ");
      Serial.print("calVelB="); Serial.print(sensorData["calVelB"].as<float>()); Serial.print(", ");
      Serial.print("calTempB="); Serial.print(sensorData["calTempB"].as<float>()); Serial.print(", ");
      Serial.print("calPresB="); Serial.print(sensorData["calPresB"].as<float>()); Serial.print(", ");
      Serial.print("calBat="); Serial.println(sensorData["calBat"].as<float>());
  }
  Serial.println();

  // Ambil dan cetak data repeater, mulai dari 1 untuk variabel
  Serial.println("Repeater Data:");
  JsonObject repeater = doc["repeater"];
  for (int i = 0; i < totalRepeater; i++) {
      int repeaterNum = i + 1;  // Index untuk variabel dimulai dari 1
      String repeaterIndex = String(i);  // Index di JSON mulai dari 0
      JsonObject repeaterData = repeater[repeaterIndex];
      Serial.print("Repeater "); Serial.print(repeaterNum); Serial.print(": ");
      Serial.print("calBatRepeater="); Serial.println(repeaterData["calBat"].as<float>(), 4);
  }
}
int vPostDataPeriodic() {
  Serial.println("run POST");
  if (bWebSerialON) {
    WebSerial.println("run POST");
  }
  vPrepareID();
  Serial.println(MergedMacAddress);

  char postData[230];
  snprintf(postData, sizeof(postData), "Timestamp=%lu&Temp1=%.2f&Hum1=%.2f&Bat1=%.2f&Signal1=%d&Kondisi1=%s&Temp2=%.2f&Hum2=%.2f&Bat2=%.2f&Signal2=%d&Kondisi2=%s&Temp3=%.2f&Hum3=%.2f&Bat3=%.2f&Signal3=%d&Kondisi3=%s&CounterON=%d", TimeUpdate,suhu[1][1],kelembaban[1][1],baterai[1][1],signalrssi[1][1],Kondisi[1].c_str(),suhu[2][1],kelembaban[2][1],baterai[2][1],signalrssi[2][1],Kondisi[2].c_str(),suhu[3][1],kelembaban[3][1],baterai[3][1],signalrssi[3][1],Kondisi[3].c_str(),CounterON);
  Serial.println(postData);
  
  char resource[64];
  sprintf(resource,"/Tambang/periodic/%s",MergedMacAddress);
  Serial.println(resource);

  unsigned long time_out=millis();
  if (!modem.isGprsConnected()){
    modem.restart();
    modem.init();
    vCheckCREG();
    String modemInfo = modem.getModemInfo();
    Serial.print(F("Modem: "));
    Serial.println(modemInfo);
    Serial.print("Waiting for network...");
    if (!modem.waitForNetwork() && (millis() - time_out>25000)) {
      Serial.println(" Fail");
      return 0;
    }
    Serial.println(F("Network registration OK"));
    Serial.println(" Success");
    if (modem.isNetworkConnected()) { Serial.println("Network connected"); }
    int signalSIM800 = -1;
    while (signalSIM800 > 31 || signalSIM800 < 0) {
      signalSIM800 = modem.getSignalQuality();
      vTaskDelay(100);
    }
    Serial.print("Signal Strenght: ");
    Serial.println(signalSIM800);
    Serial.print(F("Connecting to "));
    Serial.print(apn);
    Serial.println("1");
    if (!modem.gprsConnect(apn, gprsUser, gprsPass)) {
      Serial.println(" fail");
      return 0;
    }
    Serial.println(" success");
    if (modem.isGprsConnected()) { Serial.println("GPRS connected"); }
    Serial.println(" success");
    Serial.println("GPRS connected");
  }
  else {
    Serial.println("GPRS connected");
  }

  //--------POST--------//
  const char contentType[64] = "application/x-www-form-urlencoded";
  http.connectionKeepAlive();// Currently, this is needed for HTTPS
  http.post(resource, contentType, postData);
  int statusCode = http.responseStatusCode();
  Serial.println(statusCode);
  if (statusCode!=200) {
    Serial.println("Fail");
    http.stop();
    SerialAT.println(F("AT+HTTPTERM"));
    modem.gprsDisconnect();
    modem.restart(); //6
    return statusCode;
  } else {
    Serial.println("Success POST");
  }
  String response = http.responseBody();
  Serial.print("Status code: ");
  Serial.println(statusCode);
  Serial.print("Response: ");
  Serial.println(response);
  if (bWebSerialON) {
    WebSerial.println("run POST");
  }
  // vParsingResponseWeb(response);
  http.stop();
  SerialAT.println(F("AT+HTTPTERM"));
  modem.gprsDisconnect();
  return statusCode;
}
// int vPostDataRuteLoRa() {
//   Serial.println("run POST");
//   vPrepareID();
//   Serial.println(MergedMacAddress);
//   char resource[65];
//   sprintf(resource,"/Tambang/periodic-mapping/%s",MergedMacAddress);
//   Serial.println(resource);

//   unsigned long time_out=millis();
//   digitalWrite(PIN_TRIG_SIM800l_BME,HIGH);
//   modem.init();

//   String modemInfo = modem.getModemInfo();
//   Serial.print(F("Modem: "));
//   Serial.println(modemInfo);

//   Serial.print("Waiting for network...");
//   if (!modem.waitForNetwork() && (millis()-time_out>25000)) {
//     Serial.println(" Fail");
//     // yield();
//     return 0;
//   }
//   Serial.println(" Success");
//   if (modem.isNetworkConnected()) { Serial.println("Network connected"); }


//   if (!modem.isNetworkConnected()) {
//     Serial.println(" Fail");
//     return 0;
//   }
//   Serial.println(" Success");
//   Serial.println("Network connected");

//   int signalSIM800 = -1;
//   while (signalSIM800 > 31 || signalSIM800 < 0) {
//     signalSIM800 = modem.getSignalQuality();
//     vTaskDelay(100);
//     // yield();
//   }
//   Serial.print("Signal Strenght: ");
//   Serial.println(signalSIM800);

//   // GPRS connection parameters are usually set after network registration
//   Serial.print(F("Connecting to "));
//   Serial.print(apn);
//    // GPRS connection parameters are usually set after network registration
//   Serial.print(F("Connecting to "));
//   Serial.print(apn);
//   // if (!gprsConnectNew(apn, gprsUser, gprsPass)) {
//   if (!modem.gprsConnect(apn, gprsUser, gprsPass)) {
//     Serial.println(" fail");
//     return 0;
//   }
//   Serial.println(" success");
//   if (modem.isGprsConnected()) { Serial.println("GPRS connected"); }


//   Serial.println(" success");
//   Serial.println("GPRS connected");

//   //--------POST--------//
//   const char contentType[64] = "application/json";
//   char postData[320];
//   strcpy(postData, vToJson().c_str());
//   Serial.print("Post Data: ");
//   Serial.println(postData);
//   http.connectionKeepAlive();// Currently, this is needed for HTTPS
//   http.post(resource, contentType, postData);
//   // read the status code and body of the response
//   int statusCode = http.responseStatusCode();
//   Serial.println(statusCode);
//   if (statusCode!=200) {
//     Serial.println("Fail");
//   } else {
//     Serial.println("Success POST");
//   }
//   String response = http.responseBody();
//   //--------///--------//

//   Serial.print("Status code: ");
//   Serial.println(statusCode);
//   Serial.print("Response: ");
//   Serial.println(response);
//   return statusCode;
// }
String vCheckCRCfile(const char *FileLoc, unsigned long timeoutMillis) {
  CRC32 crc;
  File dataFile = LittleFS.open(FileLoc, "r");
  if (!dataFile) {
    SerialMon.println(F("Error opening file"));
    return "00000000";  // CRC default jika gagal membuka file
  }
  SerialMon.println(F("File available"));
  unsigned long startTime = millis();  // Catat waktu mulai
  // char HeaderID[100];
  // snprintf(HeaderID, sizeof(HeaderID), "id,timeStamp,battery,temperature,humidity,velocity,pressure,power,signal\n");
  // for (int i=0; HeaderID[i] != '\n'; i++){
  //   crc.update(HeaderID[i]);
  // }
  // crc.update('\n');
  while (dataFile.available()) {
    // Periksa timeout
    if (millis() - startTime > timeoutMillis) {
      SerialMon.println(F("Timeout, exiting from vCheckCRCfile"));
      dataFile.close();
      return "00000000";  // CRC default jika timeout
    }
    uint8_t byteRead = dataFile.read();
    crc.update(byteRead);
  }
  uint32_t CRCResult = crc.finalize();
  char CRCResultChar[9];  // Menggunakan 9 karakter untuk nilai CRC32
  snprintf(CRCResultChar, sizeof(CRCResultChar), "%08x", CRCResult);  // Format hasil CRC menjadi string hexa 8 karakter
  SerialMon.print(F("Calculated CRC32: 0x"));
  SerialMon.println(CRCResultChar);
  dataFile.close();
  return String(CRCResultChar);
}

int vPostDataPeriodicCSV(const char *FileLoc, const char *FileName) {
  if(modemA7670RTC){
    Serial.println("vPostDataPeriodicCSV");
    Serial.print("FileLoc=");
    Serial.println(FileLoc);
    Serial.print("FileName=");
    Serial.println(FileName);
    vPrepareID();
    int codePost = -1;
    int httpCode = -1;
    String CRC32File = vCheckCRCfile(FileLoc,10000);
    char resourceID[60];
    sprintf(resourceID, "/Tambang/periodic-csv/%s?feedback=all", MergedMacAddress);
    // https://asia-east1-tambang-2b501.cloudfunctions.net/Tambang/periodic-csv/:id?feedback=1-2
    // if (!modem.isGprsConnected()) {
      setupModule();
    // }
    Serial.print("LINK URL : ");
    Serial.println(resourceID);
    Serial.print("2.FileLoc=");
    Serial.println(FileLoc);
    File file = LittleFS.open(FileLoc, "r");
    if (!file) {
      Serial.println(F("Failed to open file for reading"));
      return -1;
    }
    if (bWebSerialON) {
      WebSerial.println("run POST");
      WebSerial.print("CRC32File = ");
      WebSerial.println(CRC32File);
    }
    unsigned char tempBuffer[CHUNCK_SIZE];
    int sent_size;
    bool bFailSendData = 0;
    int x = 0;
    char tempHead[150];
    Serial.print(F("FileName:"));
    Serial.println(FileName);
    snprintf(tempHead, sizeof(tempHead), "--SNoveLab\r\nContent-Disposition: form-data; name=\"file\"; filename=\"%s\"\r\nContent-Type: text/csv\r\n\r\n", FileName);
    String head = String(tempHead);

    // char CSVHeader[150];
    // snprintf(CSVHeader, sizeof(CSVHeader), "id,timeStamp,battery,temperature,humidity,velocity,pressure,power,signal\n");
    // String sCSVHeader = String(CSVHeader);
    

    // uint32_t textLen = sCSVHeader.length() + file.size() + head.length() + strlen_P(tail) + CRC32File.length() + strlen_P(headData);
    uint32_t textLen = file.size() + head.length() + strlen_P(tail) + CRC32File.length() + strlen_P(headData);
    Serial.print(F("file.size():"));
    Serial.println(file.size());

    Serial.print(F("textLen:"));
    Serial.println(textLen);
    Serial.println(F("Sending HTTP POST request"));
    http.beginRequest();
    http.post(resourceID);
    Serial.println(resourceID);
    http.sendHeader("Content-Type: multipart/form-data; boundary=SNoveLab");
    Serial.println("Content-Type: multipart/form-data; boundary=SNoveLab");
    http.sendHeader("Content-Length", textLen);
    Serial.print("Content-Length: ");
    Serial.println(textLen);
    http.beginBody();
    http.print(head);
    Serial.println(head);
    // http.print(sCSVHeader);
    // http.write(tempBuffer, bytesRead);
    // http.flush();
    for (long i = 0; i < textLen && !bFailSendData; i += CHUNCK_SIZE) {
      size_t bytesToRead = std::min(static_cast<size_t>(CHUNCK_SIZE), static_cast<size_t>(textLen - i));
      
      // Serial.print(F("bytesToRead: "));
      // Serial.println(bytesToRead);

      size_t bytesRead = file.read(tempBuffer, bytesToRead);
      // Serial.print(F("Bytes read from SD card: "));
      // Serial.println(bytesRead);

      if (bytesRead == 0) {
          break; // End of file reached
      }
      sent_size = http.write(tempBuffer, bytesRead);
      Serial.write(tempBuffer, bytesRead);
      if (sent_size != bytesRead) {
        bFailSendData = true;
        Serial.println(F("Failed to send all data"));
        if (bWebSerialON) {
          WebSerial.println(F("Failed to send all data"));
        }
      }
    }
    http.flush();
    http.print(headData);
    Serial.print(headData);
    http.print(CRC32File);
    Serial.print(CRC32File);
    http.print(tail);
    Serial.print(tail);
    http.endRequest();

    http.flush();
    delay(5000);

    httpCode = http.responseStatusCode();
    Serial.println("7");
    codePost = httpCode;
    

    Serial.print("codePost: ");
    Serial.println(codePost);
    if(codePost != 200){
      file.close();
      http.stop();
      return codePost;
    }
    String response = http.responseBody();
    Serial.print("response: ");
    Serial.println(response);
    // size_t jsonSize = measureJson(response.c_str());
    // Serial.print("jsonSize =");
    // Serial.println(jsonSize);
    // DynamicJsonDocument doc(jsonSize * 1.1); // Berikan sedikit buffer lebih
    vParsingResponseWebV2(response.c_str());
    if (bWebSerialON) {
      WebSerial.print("codePost: ");
      WebSerial.println(codePost);
      // WebSerial.print("response: ");
      // WebSerial.println(response);
    }
    file.close();
    http.stop();
    SerialAT.println(F("AT+HTTPTERM"));
    // modem.gprsDisconnect();
    // modem.restart();
    return codePost;
  }
  else {
    Serial.println("vPostDataPeriodicCSV");
    Serial.print("FileLoc=");
    Serial.println(FileLoc);
    Serial.print("FileName=");
    Serial.println(FileName);
    vPrepareID();
    int codePost = -1;
    int httpCode = -1;
    String CRC32File = vCheckCRCfile(FileLoc,10000);
    char resourceID[60];
    sprintf(resourceID, "/Tambang/periodic-csv/%s?feedback=all", MergedMacAddress);
    // https://asia-east1-tambang-2b501.cloudfunctions.net/Tambang/periodic-csv/:id?feedback=1-2
    if (!modemSim800L.isGprsConnected()) {
      setupModule();
    }
    Serial.print("LINK URL : ");
    Serial.println(resourceID);
    Serial.print("2.FileLoc=");
    Serial.println(FileLoc);
    File file = LittleFS.open(FileLoc, "r");
    if (!file) {
      Serial.println(F("Failed to open file for reading"));
      return -1;
    }
    if (bWebSerialON) {
      WebSerial.println("run POST");
      WebSerial.print("CRC32File = ");
      WebSerial.println(CRC32File);
    }
    unsigned char tempBuffer[CHUNCK_SIZE];
    int sent_size;
    bool bFailSendData = 0;
    int x = 0;
    char tempHead[150];
    Serial.print(F("FileName:"));
    Serial.println(FileName);
    snprintf(tempHead, sizeof(tempHead), "--SNoveLab\r\nContent-Disposition: form-data; name=\"file\"; filename=\"%s\"\r\nContent-Type: text/csv\r\n\r\n", FileName);
    String head = String(tempHead);

    // char CSVHeader[150];
    // snprintf(CSVHeader, sizeof(CSVHeader), "id,timeStamp,battery,temperature,humidity,velocity,pressure,power,signal\n");
    // String sCSVHeader = String(CSVHeader);
  

    // uint32_t textLen = sCSVHeader.length() + file.size() + head.length() + strlen_P(tail) + CRC32File.length() + strlen_P(headData);
    uint32_t textLen = file.size() + head.length() + strlen_P(tail) + CRC32File.length() + strlen_P(headData);
    Serial.print(F("textLen:"));
    Serial.println(textLen);
    Serial.println(F("Sending HTTP POST request"));
    httpSim800L.beginRequest();
    httpSim800L.post(resourceID);
    httpSim800L.sendHeader("Content-Type: multipart/form-data; boundary=SNoveLab");
    httpSim800L.sendHeader("Content-Length", textLen);
    httpSim800L.beginBody();
    httpSim800L.print(head);
    // http.print(sCSVHeader);
    // http.write(tempBuffer, bytesRead);
    // http.flush();
    for (long i = 0; i < textLen && !bFailSendData; i += CHUNCK_SIZE) {
      size_t bytesToRead = std::min(static_cast<size_t>(CHUNCK_SIZE), static_cast<size_t>(textLen - i));
      Serial.print(F("bytesToRead: "));
      Serial.println(bytesToRead);
      size_t bytesRead = file.read(tempBuffer, bytesToRead);
      Serial.print(F("Bytes read from SD card: "));
      Serial.println(bytesRead);
      sent_size = httpSim800L.write(tempBuffer, bytesRead);
      if (sent_size != bytesRead) {
        bFailSendData = true;
        Serial.println(F("Failed to send all data"));
        if (bWebSerialON) {
          WebSerial.println(F("Failed to send all data"));
        }
      }
    }
    httpSim800L.flush();
    httpSim800L.print(headData);
    httpSim800L.print(CRC32File);
    httpSim800L.print(tail);
    httpSim800L.endRequest();

    httpCode = httpSim800L.responseStatusCode();
    codePost = httpCode;

    Serial.print("codePost: ");
    Serial.println(codePost);
    if(codePost != 200){
      file.close();
      http.stop();
      return codePost;
    }

    String response = httpSim800L.responseBody();
    Serial.print("response: ");
    Serial.println(response);
    // size_t jsonSize = measureJson(response.c_str());
    // Serial.print("jsonSize =");
    // Serial.println(jsonSize);
    // DynamicJsonDocument doc(jsonSize * 1.1); // Berikan sedikit buffer lebih
    vParsingResponseWebV2(response.c_str());
    if (bWebSerialON) {
      WebSerial.print("codePost: ");
      WebSerial.println(codePost);
      // WebSerial.print("response: ");
      // WebSerial.println(response);
    }
    file.close();
    httpSim800L.stop();
    SerialAT.println(F("AT+HTTPTERM"));
    // modemSim800L.gprsDisconnect();
    // modemSim800L.restart();
    return codePost;

  }
}