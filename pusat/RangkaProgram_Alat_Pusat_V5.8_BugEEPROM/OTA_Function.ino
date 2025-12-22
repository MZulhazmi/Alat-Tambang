void printPercent(uint32_t readLength, uint32_t contentLength) {
  // If we know the total length
  if (contentLength != -1) {
    SerialMon.print("\r ");
    SerialMon.print((100.0 * readLength) / contentLength);
    SerialMon.print('%');
  } else {
    SerialMon.println(readLength);
  }
}
void updateFromFS(uint32_t contentLength){
  File updateBin = SPIFFS.open("/update.bin", "r");
  if (updateBin)
  {
    size_t updateSize = updateBin.size();
    if (contentLength == updateSize) {
      if (updateSize > 0) {
        Serial.println(F("start of updating"));
        performUpdate(updateBin, updateSize);
      } else {
        Serial.println(F("Error, file is empty"));
      }
    } else {
      Serial.println(F("Error, file is corrupted"));
    }
    updateBin.close();
    // whe finished remove the binary from sd card to indicate end of the process
    // fs.remove("/update.bin");
  }
  else
  {
    Serial.println("can't_open_update.bin");
  }
}
void performUpdate(Stream &updateSource, size_t updateSize) {
  if (Update.begin(updateSize)) {
    size_t written = Update.writeStream(updateSource);
    if (written == updateSize) {
      Serial.print(F("writings : ")); Serial.print(written); Serial.println(F(" successfully")); //19
    } else {
      Serial.println(F("only writing : "));Serial.print(written); Serial.println("/"); Serial.print(updateSize);Serial.println(" Retry?");
    }
    if (Update.end()) {
      Serial.println(F("OTA accomplished!"));
      if (Update.isFinished()) {
        Serial.println(F("OTA ended. restarting!"));
        // bProgramUpdated = 1;
        // vUpdateProgramUpdatedEEPROM();
        ESP.restart();
      } else {
        Serial.println(F("OTA didn't finish? something went wrong!"));
      }
    } else {
      Serial.print(F("Error occured #: "));
      Serial.println(Update.getError());
    }
  } else {
    Serial.println(F("without enough space to do OTA"));
  }
}
void vUpdateOTA() {
  uint32_t contentLength = 0;
  bool errorDownload = 1;
  bool bSPIFFSUsed = 1;
  for (int xj = 0; xj < 3 && errorDownload; xj++) {
    bool SPIFFSSucceeds = 0;
    if (bSPIFFSUsed) {
      Serial.println(F("SPIFFS Format..."));
      for (int xi = 0; xi < 3 && !SPIFFS.format(); xi++) {
        Serial.println(F("Format Failed..."));
      }
      for (int xi = 0; xi < 3 && !SPIFFSSucceeds; xi++) {
        SPIFFSSucceeds = SPIFFS.begin();
        if (!SPIFFSSucceeds) {
          Serial.println(F("SPIFFS Mount Failed"));
          Serial.println(F("SPIFFS Format..."));
          for (int xk = 0; xk < 3 && !SPIFFS.format(); xk++) {
            Serial.println(F("Format Failed..."));
          }
        }
      }
      if (!SPIFFSSucceeds) {
        return;
      }
    }
    bSPIFFSUsed = 0;
    errorDownload = 0;
    Serial.print(F("Waiting for network..."));
    int i;
    for (i = 0; i < 3 && !modem.waitForNetwork(60000L, false); i++) {
      Serial.println(F("Restarting modem..."));
      modem.restart();    //1
    }
    if (i == 3) {
      Serial.println(F("Network failed and cancel update OTA"));
      errorDownload = 1;
      xj = 3;
    } else {
      Serial.println(F(" Network OK"));
      Serial.print(F("Connecting to "));
      Serial.print(apn);
      if (!gprsConnectNew(apn, gprsUser, gprsPass)) {
        Serial.println(F(" GPRS Connection failed"));
        errorDownload = 1;
      } else {
        Serial.println(F("GPRS connected"));
        Serial.print(F("Connecting to "));
        Serial.print(serverUpdateOTA);
        if (!client.connect(serverUpdateOTA, port)) {
          Serial.println(F(" Server connection failed"));
          errorDownload = 1;
        } else {
          Serial.println(F(" Server Connected "));
          char httpRequest[255];  // Sesuaikan ukuran array sesuai kebutuhan
          snprintf(httpRequest, sizeof(httpRequest), "GET %s HTTP/1.1\r\nHost: %s\r\nConnection: keep-alive\r\n\r\n", resourceUpdateOTA, serverUpdateOTA);
          client.print(httpRequest);

          long timeout = millis();
          while (client.available() == 0 && !errorDownload) {
            if (millis() - timeout > 5000L) {
              Serial.println(F(">>> Client Timeout !"));
              errorDownload = 1;
            }
            delay(1);
          }
          if (!errorDownload) {
            Serial.println(F("Reading response header"));
            while (client.available()) {
              String line = client.readStringUntil('\n');
              line.trim();
              Serial.println(line);  // Uncomment this to show response header
              line.toLowerCase();
              if (line.startsWith("content-length:")) {
                contentLength = line.substring(line.lastIndexOf(':') + 1).toInt();
              } else if (line.length() == 0) {
                break;
              }
            }
            if (contentLength > 0) {
              Serial.println(F("Reading response data"));
              timeout = millis();
              CRC32 crc;
              uint32_t readLength = 0;

              unsigned long timeElapsed = millis();
              printPercent(readLength, contentLength);
              File file = SPIFFS.open("/update.bin", "w+");
              while (readLength < contentLength && client.connected() && !errorDownload /*&& millis() - timeout < 10000L*/) {
                int i = 0;
                while (client.available() && !errorDownload) {
                  uint8_t c = client.read();
                  //                  Serial.print((char)c);       // Uncomment this to show data
                  if (!file.print(char(c))) {
                    Serial.println(F("error writing character to SPIFFS"));
                    errorDownload = 1;
                  }
                  crc.update(c);
                  readLength++;
                  if (readLength % (contentLength / 13) == 0) {
                    printPercent(readLength, contentLength);
                  }
                }
              }
              bSPIFFSUsed = 1;
              printPercent(readLength, contentLength);
              if (readLength < contentLength) {
                errorDownload = 1;
                Serial.println(F("File Downloaded not Complete..."));
              } else {
                strcpy(CRC32Web, "5f940229");
                uint32_t CRCResult = crc.finalize();
                char CRCResultChar[12];
                String tempString = String(CRCResult, HEX);
                tempString.toCharArray(CRCResultChar, 12);
                //                sprintf(CRCResultChar, "%X%08", CRCResult);

                Serial.print(F("Calc.CRC32: toCharArray 0x"));
                Serial.println(CRCResultChar);
                if (strcmp(CRCResultChar, CRC32Web) == 0) {  //return 0 if strings are equal
                  timeElapsed = millis() - timeElapsed;
                  float duration = float(timeElapsed) / 1000;
                  Serial.println();
                  Serial.print(F("Content-Length: "));
                  Serial.println(contentLength);
                  Serial.print(F("Actually read:  "));
                  Serial.println(readLength);
                  Serial.print(F("Duration:       "));
                  Serial.print(duration);
                  Serial.println(F("s"));
                } else {
                  errorDownload = 1;
                  Serial.println(F("CRC32 Failed..."));
                }
              }
              file.close();
            } else {
              errorDownload = 1;
            }
          }
        }
        // Shutdown
        client.stop();
        Serial.println(F("Server disconnected"));
      }
      modem.gprsDisconnect();
      Serial.println(F("GPRS disconnected"));
    }
  }
  if (!errorDownload) {
    Serial.println(F("starting Update"));
    updateFromFS(contentLength);
  } else {
    // vDeepSleepPerodic();
    // vDeepSleepSaveData();
  }
}


// void writeFile(const char *path, const char *message) {
//   // Serial.printf("Writing file: %s\n", path);
//   File file = SD.open(path, FILE_WRITE);
//   if (!file) {
//     Serial.println("Failed to open file for writing");
//     // vSDCard_TrigOff();
//     // delay(100);
//     // vSDCard_TrigOn();
//     // vInitSDCard();
//     return;
//   }
//   if (file.print(message)) {
//     // Serial.println("File written");
//   } else {
//     // Serial.println("Write failed");
//   }
//   file.close();
// }

// int writeFile(fs::FS &fs, const char * path, const char * message){
//     Serial.printf("Writing file: %s\n", path);

//     File file = fs.open(path, FILE_WRITE);
//     if(!file){
//         Serial.println("Failed to open file for writing");
//         return 0;
//     }
//     if(file.print(message)){
//         Serial.println("File written");
//     } else {
//         Serial.println("Write failed");
//     }
//     file.close();
//     return 1;
// }
// int appendFile(fs::FS &fs, const char * path, const char * message){
//     Serial.printf("Appending to file: %s\n", path);

//     File file = fs.open(path, FILE_APPEND);
//     if(!file){
//         Serial.println("Failed to open file for appending");
//         return 0;
//     }
//     if(file.print(message)){
//         Serial.println("Message appended");
//     } else {
//         Serial.println("Append failed");
//     }
//     file.close();
//     return 1;
// }
// int readFile(fs::FS &fs, const char * path){
//     Serial.printf("Reading file: %s\n", path);

//     File file = fs.open(path);
//     if(!file){
//         Serial.println("Failed to open file for reading");
//         return 0;
//     }
//     file.close();
//     return 1;
// }
// void vTurnOffSD() {
//   digitalWrite(SD_Trigger,LOW);
//   digitalWrite(SDCS, HIGH);
// }
