void vInitSDCard() {
  vSDCard_On();
  vSDCard_TrigOn();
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
  vCheckFolderData();
}
void vSetupLittleFS_Backup(){
  // Format LittleFS
  if (!LittleFS.begin(true)) {
    Serial.println("Failed to mount LittleFS, trying to format...");
    if (!LittleFS.format()) {
      Serial.println("Failed to format LittleFS");
      return;
    }
    if (!LittleFS.begin()) {
      Serial.println("Failed to mount LittleFS after formatting");
      return;
    }
  } 
  Serial.println("LittleFS mounted successfully");
  // Memeriksa kapasitas dan penggunaan LittleFS
  // Function to prevent LittleFS from overusing memory
  uint32_t totalSpace = LittleFS.totalBytes();
  uint32_t usedSpace = LittleFS.usedBytes();
  uint32_t freeSpace = totalSpace - usedSpace;
  float totalSpaceKB = static_cast<float>(totalSpace) / 1024;
  float usedSpaceKB = static_cast<float>(usedSpace) / 1024;
  float freeSpaceKB = static_cast<float>(freeSpace) / 1024;
  // SerialMon.print("Total space: "); SerialMon.println(totalSpaceKB);
  // SerialMon.print("Used space: "); SerialMon.println(usedSpaceKB);
  // SerialMon.print("Free space: "); SerialMon.println(freeSpaceKB);
  while (usedSpaceKB > MAX_SPIFFS) {
    deleteOldestFile();
    usedSpace = LittleFS.usedBytes();
    usedSpaceKB = static_cast<float>(usedSpace) / 1024;
    SerialMon.print("Used space: "); SerialMon.println(usedSpaceKB);
  }

  // while (usedSpaceKB > MAX_SPIFFS){
  //   deleteOldestFile("/FileLog");
  //   // SPIFFS.info(fs_info);
  //   usedSpace = LittleFS.usedBytes;
  //   usedSpaceKB = static_cast<float>(usedSpace) / 1024;
  //   Serial.print("Used space: "); Serial.println(usedSpaceKB);
  // }
}
void vSetupLittleFS(){
  // Format LittleFS
  if (!LittleFS.begin(true)) {
    Serial.println("Failed to mount LittleFS, trying to format...");
    if (!LittleFS.format()) {
      Serial.println("Failed to format LittleFS");
      return;
    }
    if (!LittleFS.begin()) {
      Serial.println("Failed to mount LittleFS after formatting");
      return;
    }
  } 
  Serial.println("LittleFS mounted successfully");
}
void vCheckFolderData() {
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
// void deleteData(const char *FileLoc) {
//   if (LittleFS.exists(FileLoc)) {
//     LittleFS.remove(FileLoc);
//   }
//   // // Format LittleFS, this will delete all files
//   // Serial.println("Formatting LittleFS...");
//   // if (LittleFS.format()) {
//   //   Serial.println("LittleFS formatted successfully");
//   // } else {
//   //   Serial.println("Failed to format LittleFS");
//   // }
//   // // After formatting, mount again
//   // if (LittleFS.begin()) {
//   //   Serial.println("LittleFS mounted after format");
//   // } else {
//   //   Serial.println("Failed to mount LittleFS after format");
//   // }
// }
void deleteData(const char *FileLoc) {
  Serial.println("deleteData");
  // Cek apakah file ada
  if (LittleFS.exists(FileLoc)) {
    Serial.print("File ");
    Serial.print(FileLoc);
    Serial.println(" exists, deleting...");
    
    // Hapus file
    if (LittleFS.remove(FileLoc)) {
      Serial.println("File deleted successfully");
    } else {
      Serial.println("Failed to delete file");
    }
  } else {
    Serial.print("File ");
    Serial.print(FileLoc);
    Serial.println(" does not exist");
  }
}

int writeFile(fs::FS &fs, const char * path, const char * message){
    Serial.printf("Writing file: %s\n", path);

    File file = fs.open(path, FILE_WRITE);
    if(!file){
        Serial.println("Failed to open file for writing");
        return 0;
    }
    if(file.print(message)){
        Serial.println("File written");
    } else {
        Serial.println("Write failed");
    }
    file.close();
    return 1;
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

// void vTurnOffSD() {
//   digitalWrite(SD_Trigger,LOW);
//   digitalWrite(SDCS, HIGH);
// }
