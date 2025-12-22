
char sizeOfByteEachListEepromMemory[15] = {
  sizeof(xAddress),               //0
  sizeof(iTotalNode),             //1
  sizeof(fCalBat),                //2
  sizeof(iTimePeriodicSensor),    //3
  sizeof(fCalTempM),           //4
  sizeof(fCalTempB),           //5
  sizeof(fCalHumM),            //6
  sizeof(fCalHumB),            //7
  sizeof(iServerAddress),       //8
  sizeof(fCalVelM),           //9
  sizeof(fCalVelB),           //10
  sizeof(fCalPresM),           //11
  sizeof(fCalPresB)           //12
};
char getEepromMemory(char addressNum) {
  char memoryPoint = 0;
  for (int i = 0; i < addressNum; i++) {
    memoryPoint += sizeOfByteEachListEepromMemory[i];
  }
  return memoryPoint;
}
void vUpdateAllEEPROM(){
  vUpiTotalNodeEEPROM();
  vUpfCalBatEEPROM();
  vUpiTimePeriodicSensorEEPROM();
  vUpfCalTempMEEPROM();
  vUpfCalTempBEEPROM();
  vUpfCalHumMEEPROM();
  vUpfCalHumBEEPROM();
  vUpfCalVelMEEPROM();
  vUpfCalVelBEEPROM();
  vUpfCalPresMEEPROM();
  vUpfCalPresBEEPROM();
}
void vUpxAddressEEPROM() {
  EEPROM.put(getEepromMemory(0), xAddress);
  EEPROM.commit();
}
void vUpiTotalNodeEEPROM() {
  EEPROM.put(getEepromMemory(1), iTotalNode);
  EEPROM.commit();
}
void vUpfCalBatEEPROM() {
  EEPROM.put(getEepromMemory(2), fCalBat);
  EEPROM.commit();
}
void vUpiTimePeriodicSensorEEPROM() {
  EEPROM.put(getEepromMemory(3), iTimePeriodicSensor);
  EEPROM.commit();
}
void vUpfCalTempMEEPROM(){
  EEPROM.put(getEepromMemory(4), fCalTempM);
  EEPROM.commit();
}
void vUpfCalTempBEEPROM(){
  EEPROM.put(getEepromMemory(5), fCalTempB);
  EEPROM.commit();
}
void vUpfCalHumMEEPROM(){
  EEPROM.put(getEepromMemory(6), fCalHumM);
  EEPROM.commit();
}
void vUpfCalHumBEEPROM(){
  EEPROM.put(getEepromMemory(7), fCalHumB);
  EEPROM.commit();
}
void vUpiServerAddressEEPROM(){
  EEPROM.put(getEepromMemory(8), iServerAddress);
  EEPROM.commit();
}
void vUpfCalVelMEEPROM(){
  EEPROM.put(getEepromMemory(9), fCalVelM);
  EEPROM.commit();
}
void vUpfCalVelBEEPROM(){
  EEPROM.put(getEepromMemory(10), fCalVelB);
  EEPROM.commit();
}
void vUpfCalPresMEEPROM(){
  EEPROM.put(getEepromMemory(11), fCalPresM);
  EEPROM.commit();
}
void vUpfCalPresBEEPROM(){
  EEPROM.put(getEepromMemory(12), fCalPresB);
  EEPROM.commit();
}
void vSerialEEPROM(const char *Posisi){
  Serial.println(Posisi);
  Serial.print("xAddress : ");
  Serial.print(xAddress);
  Serial.print(", iServerAddress : ");
  Serial.print(iServerAddress);
  Serial.print(", iTotalNode : ");
  Serial.print(iTotalNode);
  Serial.print(", fCalBat : ");
  Serial.print(fCalBat);
  Serial.print(", iTimePeriodicSensor : ");
  Serial.print(iTimePeriodicSensor);
  Serial.println(" ");
  Serial.print("fCalTempM : ");
  Serial.print(fCalTempM);
  Serial.print(", fCalTempB : ");
  Serial.print(fCalTempB);
  Serial.print(", fCalHumM : ");
  Serial.print(fCalHumM);
  Serial.print("fCalHumB : ");
  Serial.print(fCalHumB);
  Serial.println(" ");
}
void vEEPROMRead() {
  EEPROM.begin(EEPROM_SIZE);
  EEPROM.get(getEepromMemory(0), xAddress);
  if (xAddress != 150) {
    xAddress = 150;
    iTotalNode = 4;
    iTimePeriodicSensor = 5;
    fCalBat = 1;
    fCalTempM = 1;
    fCalTempB = 0;
    fCalHumM = 1;
    fCalHumB = 0;
    iServerAddress = 6; // 2,3,4
    fCalVelM = 1;
    fCalVelB = 0;
    fCalPresM = 1;
    fCalPresB = 0;
    vUpxAddressEEPROM();
    vUpiTotalNodeEEPROM();
    vUpfCalBatEEPROM();
    vUpiTimePeriodicSensorEEPROM();
    vUpfCalTempMEEPROM();
    vUpfCalTempBEEPROM();
    vUpfCalHumMEEPROM();
    vUpfCalHumBEEPROM();
    vUpiServerAddressEEPROM();
    vUpfCalVelMEEPROM();
    vUpfCalVelBEEPROM();
    vUpfCalPresMEEPROM();
    vUpfCalPresBEEPROM();
  }
  else {
    EEPROM.get(getEepromMemory(0), xAddress);
    EEPROM.get(getEepromMemory(1), iTotalNode);
    EEPROM.get(getEepromMemory(2), fCalBat);
    EEPROM.get(getEepromMemory(3), iTimePeriodicSensor);
    EEPROM.get(getEepromMemory(4), fCalTempM);
    EEPROM.get(getEepromMemory(5), fCalTempB);
    EEPROM.get(getEepromMemory(6), fCalHumM);
    EEPROM.get(getEepromMemory(7), fCalHumB);
    EEPROM.get(getEepromMemory(8), iServerAddress);
    EEPROM.get(getEepromMemory(9), fCalVelM);
    EEPROM.get(getEepromMemory(10), fCalVelB);
    EEPROM.get(getEepromMemory(11), fCalPresM);
    EEPROM.get(getEepromMemory(12), fCalPresB);
  }
  vSerialEEPROM("vEEPROMRead");
}

void vInitSDCard() {
  vSDCard_On();
  vSDCard_TrigOn();
  vTaskDelay(10);
  if (!SD.begin(PIN_CS_SDCARD)) {
    Serial.println("Card Mount Failed");
    return;
  }
  uint8_t cardType = SD.cardType();

  if(cardType == CARD_NONE){
    Serial.println("No SD card attached");
    return;
  }

  Serial.print("SD Card Type: ");
  if(cardType == CARD_MMC){
      Serial.println("MMC");
  } else if(cardType == CARD_SD){
      Serial.println("SDSC");
  } else if(cardType == CARD_SDHC){
      Serial.println("SDHC");
  } else {
      Serial.println("UNKNOWN");
  }

  uint64_t cardSize = SD.cardSize() / (1024 * 1024);
  Serial.printf("SD Card Size: %lluMB\n", cardSize);
  // vCheckFolderData();
}
int appendFile(fs::FS &fs, const char * path, const char * message){
  Serial.printf("Appending to file: %s\n", path);

  File file = fs.open(path, FILE_APPEND);
  if(!file){
      Serial.println("Failed to open file for appending");
      return 0;
  }
  if(file.print(message)){
      Serial.println("Message appended");
  } else {
      Serial.println("Append failed");
  }
  file.close();
  return 1;
}
int readFile(fs::FS &fs, const char * path){
  Serial.printf("Reading file: %s\n", path);

  File file = fs.open(path);
  if(!file){
      Serial.println("Failed to open file for reading");
      return 0;
  }
  file.close();
  return 1;
}
