char sizeOfByteEachListEepromMemory[119] = {
  sizeof(xAddress),               //0
  sizeof(iLastVersion),           //1
  sizeof(iTotalNode),             //2
  sizeof(fCalBatPusat),           //3
  sizeof(iTimeReportPeriodic),    //4
  sizeof(iTimePeriodicSensor),    //5
  sizeof(CRC32Web),               //6
  //Cal Bat Sensor
  sizeof(fCalBatS[1]),            //7
  sizeof(fCalBatS[2]),            //8
  sizeof(fCalBatS[3]),            //9
  sizeof(fCalBatS[4]),            //10
  sizeof(fCalBatS[5]),            //11
  sizeof(fCalBatS[6]),            //12
  sizeof(fCalBatS[7]),            //13
  sizeof(fCalBatS[8]),            //14
  sizeof(fCalBatS[9]),            //15
  sizeof(fCalBatS[10]),           //16
  //Cal Temperature M
  sizeof(fCalTempM[1]),           //17
  sizeof(fCalTempM[2]),           //18
  sizeof(fCalTempM[3]),           //19
  sizeof(fCalTempM[3]),           //20
  sizeof(fCalTempM[4]),           //21
  sizeof(fCalTempM[5]),           //22 
  sizeof(fCalTempM[6]),           //23
  sizeof(fCalTempM[7]),           //24
  sizeof(fCalTempM[9]),           //25
  sizeof(fCalTempM[10]),          //26
 //Cal Temperature B
  sizeof(fCalTempB[1]),           //27
  sizeof(fCalTempB[2]),           //28
  sizeof(fCalTempB[3]),           //29
  sizeof(fCalTempB[3]),           //30
  sizeof(fCalTempB[4]),           //31
  sizeof(fCalTempB[5]),           //32 
  sizeof(fCalTempB[6]),           //33
  sizeof(fCalTempB[7]),           //34
  sizeof(fCalTempB[9]),           //35
  sizeof(fCalTempB[10]),          //36
  //Cal Humidity M
  sizeof(fCalHumM[1]),            //37
  sizeof(fCalHumM[2]),            //38
  sizeof(fCalHumM[3]),            //39
  sizeof(fCalHumM[4]),            //40
  sizeof(fCalHumM[5]),            //41
  sizeof(fCalHumM[6]),            //42
  sizeof(fCalHumM[7]),            //43
  sizeof(fCalHumM[8]),            //44
  sizeof(fCalHumM[9]),            //45
  sizeof(fCalHumM[10]),           //46
  //Cal Humidity B
  sizeof(fCalHumB[1]),            //47
  sizeof(fCalHumB[2]),            //48
  sizeof(fCalHumB[3]),            //49
  sizeof(fCalHumB[4]),            //50
  sizeof(fCalHumB[5]),            //51
  sizeof(fCalHumB[6]),            //52
  sizeof(fCalHumB[7]),            //53
  sizeof(fCalHumB[8]),            //54
  sizeof(fCalHumB[9]),            //55
  sizeof(fCalHumB[10]),           //56
  sizeof(iJumlahSensor),          //57
  //Cal Bat Repeater
  sizeof(fCalBatR[1]),            //58
  sizeof(fCalBatR[2]),            //59
  sizeof(fCalBatR[3]),            //60
  sizeof(fCalBatR[4]),            //61
  sizeof(fCalBatR[5]),            //62
  sizeof(fCalBatR[6]),            //63
  sizeof(fCalBatR[7]),            //64
  sizeof(fCalBatR[8]),            //65
  sizeof(fCalBatR[9]),            //66
  sizeof(fCalBatR[10]),           //67
  //Cal Velocity M
  sizeof(fCalVeloM[1]),           //68
  sizeof(fCalVeloM[2]),           //69
  sizeof(fCalVeloM[3]),           //70
  sizeof(fCalVeloM[3]),           //71
  sizeof(fCalVeloM[4]),           //72
  sizeof(fCalVeloM[5]),           //73 
  sizeof(fCalVeloM[6]),           //74
  sizeof(fCalVeloM[7]),           //75
  sizeof(fCalVeloM[9]),           //76
  sizeof(fCalVeloM[10]),          //77
  //Cal Velocity B
  sizeof(fCalVeloB[1]),           //78
  sizeof(fCalVeloB[2]),           //79
  sizeof(fCalVeloB[3]),           //80
  sizeof(fCalVeloB[3]),           //81
  sizeof(fCalVeloB[4]),           //82
  sizeof(fCalVeloB[5]),           //83
  sizeof(fCalVeloB[6]),           //84
  sizeof(fCalVeloB[7]),           //85
  sizeof(fCalVeloB[9]),           //86
  sizeof(fCalVeloB[10]),          //87
  //Cal Pressure M
  sizeof(fCalPresM[1]),            //88
  sizeof(fCalPresM[2]),            //89
  sizeof(fCalPresM[3]),            //90
  sizeof(fCalPresM[4]),            //91
  sizeof(fCalPresM[5]),            //92
  sizeof(fCalPresM[6]),            //93
  sizeof(fCalPresM[7]),            //94
  sizeof(fCalPresM[8]),            //95
  sizeof(fCalPresM[9]),            //96
  sizeof(fCalPresM[10]),           //97
  //Cal Pressure B
  sizeof(fCalPresB[1]),           //98
  sizeof(fCalPresB[2]),           //99
  sizeof(fCalPresB[3]),           //100
  sizeof(fCalPresB[4]),           //101
  sizeof(fCalPresB[5]),           //102
  sizeof(fCalPresB[6]),           //103
  sizeof(fCalPresB[7]),           //104
  sizeof(fCalPresB[8]),           //105
  sizeof(fCalPresB[9]),           //106
  sizeof(fCalPresB[10]),           //107
  sizeof(iTotalRepeater),            //108

  sizeof(fCalBatR[11]),            //109
  sizeof(fCalBatR[12]),            //110
  sizeof(fCalBatR[13]),            //111
  sizeof(fCalBatR[14]),            //112
  sizeof(fCalBatR[15]),            //113
  sizeof(fCalBatR[16]),            //114
  sizeof(fCalBatR[17]),            //115
  sizeof(fCalBatR[18]),            //116
  sizeof(fCalBatR[19]),            //117
  sizeof(fCalBatR[20])           //118
};
int getEepromMemory(int addressNum) {
  int memoryPoint = 0;
  for (int i = 0; i < addressNum; i++) {
    memoryPoint += sizeOfByteEachListEepromMemory[i];
  }
  // Serial.print("memoryPoint = ");
  // Serial.println(memoryPoint);
  return memoryPoint;
}
// void clearEEPROM() {
//   EEPROM.begin(EEPROM_SIZE); // Mulai EEPROM dengan ukuran yang sesuai
//   for (int i = 0; i < EEPROM_SIZE; i++) {
//     EEPROM.write(i, 0xFF); // Menulis nilai 0xFF ke setiap alamat (atau 0x00 jika Anda ingin mengatur ke 0)
//   }
//   EEPROM.commit(); // Simpan perubahan ke EEPROM
//   Serial.println("EEPROM cleared!");
// }
void vEEPROMRead() {
  Serial.print("EEPROM_SIZE = ");
  Serial.println(EEPROM_SIZE);
  EEPROM.begin(EEPROM_SIZE);
  EEPROM.get(getEepromMemory(0), xAddress);
  Serial.print("xAddress = ");
  Serial.println(xAddress);
  if (xAddress != 125) {
    // clearEEPROM();
    Serial.println("xAddress != 125 ");
    xAddress = 125;
    EEPROM.put(getEepromMemory(0), xAddress);
    EEPROM.commit();
    EEPROM.get(getEepromMemory(0), xAddress);
    Serial.print("xAddress = ");
    Serial.println(xAddress);
    iLastVersion = 0;
    iTotalNode = 6;
    iTimeReportPeriodic = 5;
    iTimePeriodicSensor = 5;
    fCalBatPusat = 1.029;
    for (int i=0; i<12; i++){
      fCalBatS[i] = 1;
      // fCalBatR[i] = 1;
      fCalTempM[i] = 1;
      fCalTempB[i] = 0;
      fCalHumM[i] = 1;
      fCalHumB[i] = 0;
      fCalVeloM[i] = 1;
      fCalVeloB[i] = 0;
      fCalPresM[i] = 1;
      fCalPresB[i] = 0;
    }
    strcpy(CRC32Web,"ABCDEFGH");
    iJumlahSensor = 9;
    iTotalRepeater = 8;
    
    for (int i=0; i<iTotalRepeater; i++){
      fCalBatR[i] = 1;
    }
    vUpxAddressEEPROM();
    vUpiLastVersionEEPROM();
    vUpiTotalNodeEEPROM();
    vUpfCalBatPusatEEPROM();
    vUpiTimeReportPeriodicEEPROM();
    vUpiTimePeriodicSensorEEPROM();
    vUpCRC32WebEEPROM();
    vUpiJumlahSensorEEPROM();
    vUpiTotalRepeaterEEPROM();
    vUpfCalBatSEEPROM();
    vUpfCalBatREEPROM();
    vUpfCalTempMEEPROM();
    vUpfCalTempBEEPROM();
    vUpfCalHumMEEPROM();
    vUpfCalHumBEEPROM();
    vUpfCalVeloMEEPROM();
    vUpfCalVeloBEEPROM();
    vUpfCalPresMEEPROM();
    vUpfCalPresBEEPROM();
  }
  else {
    Serial.println("xAddress == 125 ");
    EEPROM.get(getEepromMemory(0), xAddress);
    EEPROM.get(getEepromMemory(1), iLastVersion);
    EEPROM.get(getEepromMemory(2), iTotalNode);
    EEPROM.get(getEepromMemory(3), fCalBatPusat);
    EEPROM.get(getEepromMemory(4), iTimeReportPeriodic);
    EEPROM.get(getEepromMemory(5), iTimePeriodicSensor);
    EEPROM.get(getEepromMemory(6), CRC32Web);
    EEPROM.get(getEepromMemory(57), iJumlahSensor);
    EEPROM.get(getEepromMemory(108), iTotalRepeater);
    for (int i=0; i<10; i++){
      EEPROM.get(getEepromMemory(7+i), fCalBatS[i+1]);
      EEPROM.get(getEepromMemory(17+i), fCalTempM[i+1]);
      EEPROM.get(getEepromMemory(27+i), fCalTempB[i+1]);
      EEPROM.get(getEepromMemory(37+i), fCalHumM[i+1]);
      EEPROM.get(getEepromMemory(47+i), fCalHumB[i+1]);
      EEPROM.get(getEepromMemory(58+i), fCalBatS[i+1]);
      EEPROM.get(getEepromMemory(68+i), fCalVeloM[i+1]);
      EEPROM.get(getEepromMemory(78+i), fCalVeloB[i+1]);
      EEPROM.get(getEepromMemory(88+i), fCalPresM[i+1]);
      EEPROM.get(getEepromMemory(98+i), fCalPresB[i+1]);
    }
    Serial.print("iTotalRepeater =");
    Serial.println(iTotalRepeater);
    for (int i=0; i< iTotalRepeater; i++ ){
      if (i < 11){
        EEPROM.get(getEepromMemory(i+58), fCalBatR[i+1]);
      }
      else if (i > 10){
        EEPROM.get(getEepromMemory(i+109), fCalBatR[i+1]);
      }
    }
  }
  vUpdateOldData();
  vSerialEEPROM("vEEPROMRead");
}
void vUpdateOldData1(){
  //Update oldData
  Serial.println("Updating old values with new values:");
  Serial.print("Old iTotalNode: "); Serial.print(oldTotalNode);
  Serial.print(" -> New iTotalNode: "); Serial.println(iTotalNode);
  oldTotalNode = iTotalNode;
  Serial.print("Old iTimeReportPeriodic: "); Serial.print(oldTimeReportPeriodic);
  Serial.print(" -> New iTimeReportPeriodic: "); Serial.println(iTimeReportPeriodic);
  oldTimeReportPeriodic = iTimeReportPeriodic;
  Serial.print("Old iTimePeriodicSensor: "); Serial.print(oldTimePeriodicSensor);
  Serial.print(" -> New iTimePeriodicSensor: "); Serial.println(iTimePeriodicSensor);
  oldTimePeriodicSensor = iTimePeriodicSensor;
  Serial.print("Old iJumlahSensor: "); Serial.print(oldJumlahSensor);
  Serial.print(" -> New iJumlahSensor: "); Serial.println(iJumlahSensor);
  oldJumlahSensor = iJumlahSensor;
  Serial.print("Old iTotalRepeater: "); Serial.print(oldTotalRepeater);
  Serial.print(" -> New iTotalRepeater: "); Serial.println(iTotalRepeater);
  oldTotalRepeater = iTotalRepeater;
  Serial.print("Old fCalBatPusat: "); Serial.print(oldCalBatPusat, 4);
  Serial.print(" -> New fCalBatPusat: "); Serial.println(fCalBatPusat, 4);
  oldCalBatPusat = fCalBatPusat;
  for (int i = 1; i <= iJumlahSensor; i++) {
    Serial.print("Sensor "); Serial.println(i);
    Serial.print("  Old fCalBatS: "); Serial.print(oldCalBatS[i], 4);
    Serial.print(" -> New fCalBatS: "); Serial.println(fCalBatS[i], 4);
    oldCalBatS[i] = fCalBatS[i];
    Serial.print("  Old fCalTempM: "); Serial.print(oldCalTempM[i], 4);
    Serial.print(" -> New fCalTempM: "); Serial.println(fCalTempM[i], 4);
    oldCalTempM[i] = fCalTempM[i];
    Serial.print("  Old fCalTempB: "); Serial.print(oldCalTempB[i], 4);
    Serial.print(" -> New fCalTempB: "); Serial.println(fCalTempB[i], 4);
    oldCalTempB[i] = fCalTempB[i];
    Serial.print("  Old fCalHumM: "); Serial.print(oldCalHumM[i], 4);
    Serial.print(" -> New fCalHumM: "); Serial.println(fCalHumM[i], 4);
    oldCalHumM[i] = fCalHumM[i];
    Serial.print("  Old fCalHumB: "); Serial.print(oldCalHumB[i], 4);
    Serial.print(" -> New fCalHumB: "); Serial.println(fCalHumB[i], 4);
    oldCalHumB[i] = fCalHumB[i];
    Serial.print("  Old fCalVeloM: "); Serial.print(oldCalVeloM[i], 4);
    Serial.print(" -> New fCalVeloM: "); Serial.println(fCalVeloM[i], 4);
    oldCalVeloM[i] = fCalVeloM[i];
    Serial.print("  Old fCalVeloB: "); Serial.print(oldCalVeloB[i], 4);
    Serial.print(" -> New fCalVeloB: "); Serial.println(fCalVeloB[i], 4);
    oldCalVeloB[i] = fCalVeloB[i];
    Serial.print("  Old fCalPresM: "); Serial.print(oldCalPresM[i], 4);
    Serial.print(" -> New fCalPresM: "); Serial.println(fCalPresM[i], 4);
    oldCalPresM[i] = fCalPresM[i];
    Serial.print("  Old fCalPresB: "); Serial.print(oldCalPresB[i], 4);
    Serial.print(" -> New fCalPresB: "); Serial.println(fCalPresB[i], 4);
    oldCalPresB[i] = fCalPresB[i];
  }
  for (int i = 1; i <= iTotalRepeater; i++){
    Serial.print("  Old fCalBatR: "); Serial.print(oldCalBatR[i], 4);
    Serial.print(" -> New fCalBatR: "); Serial.println(fCalBatR[i], 4);
    oldCalBatR[i] = fCalBatR[i];
  }
  Serial.print("Old CRC32Web: "); Serial.print(oldCRC32Web);
  Serial.print(" -> New CRC32Web: "); Serial.println(CRC32Web);
  strcpy(oldCRC32Web, CRC32Web);
}
void vUpdateOldData(){
  oldTotalNode = iTotalNode;
  oldTimeReportPeriodic = iTimeReportPeriodic;
  oldTimePeriodicSensor = iTimePeriodicSensor;
  oldJumlahSensor = iJumlahSensor;
  oldTotalRepeater = iTotalRepeater;
  oldCalBatPusat = fCalBatPusat;
  for (int i = 1; i <= iJumlahSensor; i++) {
    oldCalBatS[i] = fCalBatS[i];
    oldCalTempM[i] = fCalTempM[i];
    oldCalTempB[i] = fCalTempB[i];
    oldCalHumM[i] = fCalHumM[i];
    oldCalHumB[i] = fCalHumB[i];
    oldCalVeloM[i] = fCalVeloM[i];
    oldCalVeloB[i] = fCalVeloB[i];
    oldCalPresM[i] = fCalPresM[i];
    oldCalPresB[i] = fCalPresB[i];
  }
  for (int i = 1; i <= iTotalRepeater; i++){
    oldCalBatR[i] = fCalBatR[i];
  }
  strcpy(oldCRC32Web, CRC32Web);
}
void vUpxAddressEEPROM() {
  EEPROM.put(getEepromMemory(0), xAddress);
  EEPROM.commit();
}
void vUpiLastVersionEEPROM() {
  EEPROM.put(getEepromMemory(1), iLastVersion);
  EEPROM.commit();
}
void vUpiTotalNodeEEPROM() {
  EEPROM.put(getEepromMemory(2), iTotalNode);
  EEPROM.commit();
}
void vUpfCalBatPusatEEPROM() {
  EEPROM.put(getEepromMemory(3), fCalBatPusat);
  EEPROM.commit();
}
void vUpiTimeReportPeriodicEEPROM() {
  EEPROM.put(getEepromMemory(4), iTimeReportPeriodic);
  EEPROM.commit();
}
void vUpiTimePeriodicSensorEEPROM() {
  EEPROM.put(getEepromMemory(5), iTimePeriodicSensor);
  EEPROM.commit();
}
void vUpCRC32WebEEPROM() {
  EEPROM.put(getEepromMemory(6), CRC32Web);
  EEPROM.commit();
}
void vUpiJumlahSensorEEPROM() {
  EEPROM.put(getEepromMemory(57), iJumlahSensor);
  EEPROM.commit();
}
void vUpiTotalRepeaterEEPROM() {
  EEPROM.put(getEepromMemory(108), iTotalRepeater);
  EEPROM.commit();
}
//FullUpdate Semua
void vUpfCalBatSEEPROM(){
  for (int i=0; i<10; i++){
    EEPROM.put(getEepromMemory(7+i), fCalBatS[i+1]);
    EEPROM.commit();
  }
}
void vUpfCalTempMEEPROM(){
  for (int i=0; i<10; i++){
    EEPROM.put(getEepromMemory(17+i), fCalTempM[i+1]);
    EEPROM.commit();
  }
}
void vUpfCalTempBEEPROM(){
  for (int i=0; i<10; i++){
    EEPROM.put(getEepromMemory(27+i), fCalTempB[i+1]);
    EEPROM.commit();
  }
}
void vUpfCalHumMEEPROM(){
  for (int i=0; i<10; i++){
    EEPROM.put(getEepromMemory(37+i), fCalHumM[i+1]);
    EEPROM.commit();
  }
}
void vUpfCalHumBEEPROM(){
  for (int i=0; i<10; i++){
    EEPROM.put(getEepromMemory(47+i), fCalHumB[i+1]);
    EEPROM.commit();
  }
}
void vUpfCalBatREEPROM(){
  for (int i=0; i<iTotalRepeater; i++){
    if (i < 11){
      EEPROM.put(getEepromMemory(i+58), fCalBatR[i+1]);
    }
    else if (i > 10){
      EEPROM.put(getEepromMemory(i+109), fCalBatR[i+1]);
    }
    EEPROM.commit();
  }
}
void vUpfCalVeloMEEPROM(){
  for (int i=0; i<10; i++){
    EEPROM.put(getEepromMemory(68+i), fCalVeloM[i+1]);
    EEPROM.commit();
  }
}
void vUpfCalVeloBEEPROM(){
  for (int i=0; i<10; i++){
    EEPROM.put(getEepromMemory(78+i), fCalVeloB[i+1]);
    EEPROM.commit();
  }
}
void vUpfCalPresMEEPROM(){
  for (int i=0; i<10; i++){
    EEPROM.put(getEepromMemory(88+i), fCalPresM[i+1]);
    EEPROM.commit();
  }
}
void vUpfCalPresBEEPROM(){
  for (int i=0; i<10; i++){
    EEPROM.put(getEepromMemory(98+i), fCalPresB[i+1]);
    EEPROM.commit();
  }
}
//Update satu persatu sesuai array
void vUpfCalBatS_EEPROM(int Address){ // input data array
  EEPROM.put(getEepromMemory(Address+7), fCalBatS[Address]);
  EEPROM.commit();
}
void vUpfCalTempM_EEPROM(int Address){ // input data array
  EEPROM.put(getEepromMemory(Address+17), fCalTempM[Address]);
  EEPROM.commit();
}
void vUpfCalTempB_EEPROM(int Address){ // input data array
  EEPROM.put(getEepromMemory(Address+27), fCalTempB[Address]);
  EEPROM.commit();
}
void vUpfCalHumM_EEPROM(int Address){ // input data array
  EEPROM.put(getEepromMemory(Address+37), fCalHumM[Address]);
  EEPROM.commit();
}
void vUpfCalHumB_EEPROM(int Address){ // input data array
  EEPROM.put(getEepromMemory(Address+47), fCalHumB[Address]);
  EEPROM.commit();
}


void vUpfCalBatR_EEPROM(int Address){ // input data array
  if (Address < 11){
    EEPROM.put(getEepromMemory(Address+58), fCalBatR[Address]);
  }
  else if (Address > 10){
    EEPROM.put(getEepromMemory(Address+109), fCalBatR[Address]);
  }
  EEPROM.commit();
}
void vUpfCalVeloM_EEPROM(int Address){ // input data array
  EEPROM.put(getEepromMemory(Address+68), fCalVeloM[Address]);
  EEPROM.commit();
}
void vUpfCalVeloB_EEPROM(int Address){ // input data array
  EEPROM.put(getEepromMemory(Address+78), fCalVeloB[Address]);
  EEPROM.commit();
}
void vUpfCalPresM_EEPROM(int Address){ // input data array
  EEPROM.put(getEepromMemory(Address+88), fCalPresM[Address]);
  EEPROM.commit();
}
void vUpfCalPresB_EEPROM(int Address){ // input data array
  EEPROM.put(getEepromMemory(Address+98), fCalPresB[Address]);
  EEPROM.commit();
}

void vSerialEEPROM(const char *Posisi){
  Serial.println(Posisi);
  Serial.print("xAddress : ");
  Serial.print(xAddress);
  Serial.print(", iTotalNode : ");
  Serial.print(iTotalNode);
  Serial.print(", iLastVersion : ");
  Serial.println(iLastVersion);
  Serial.print("fCalBatPusat : ");
  Serial.print(fCalBatPusat,3);
  Serial.print(", iTimeReportPeriodic : ");
  Serial.print(iTimeReportPeriodic);
  Serial.print(", iTimePeriodicSensor : ");
  Serial.print(iTimePeriodicSensor);
  Serial.print(", CRC32Web : ");
  Serial.print(CRC32Web);
  Serial.print(", iJumlahSensor : ");
  Serial.print(iJumlahSensor);
  Serial.print(", iTotalRepeater : ");
  Serial.println(iTotalRepeater);

  Serial.print("fCalBatS : ");
  for (int i = 1; i <= iJumlahSensor; i++){
    Serial.print(fCalBatS[i],3);
    Serial.print(",");
  }
  Serial.println(" ");
  Serial.print("fCalTempM : ");
  for (int i = 1; i <= iJumlahSensor; i++){
    Serial.print(fCalTempM[i],3);
    Serial.print(",");
  }
  Serial.println(" ");
  Serial.print("fCalTempB : ");
  for (int i = 1; i <= iJumlahSensor; i++){
    Serial.print(fCalTempB[i],3);
    Serial.print(",");
  }
  Serial.println(" ");
  Serial.print("fCalHumM : ");
  for (int i = 1; i <= iJumlahSensor; i++){
    Serial.print(fCalHumM[i],3);
    Serial.print(",");
  }
  Serial.println(" ");
  Serial.print("fCalHumB : ");
  for (int i = 1; i <= iJumlahSensor; i++){
    Serial.print(fCalHumB[i],3);
    Serial.print(",");
  }
  Serial.println(" ");
  Serial.print("fCalBatR : ");
  for (int i = 1; i <= iTotalRepeater; i++){
    Serial.print(fCalBatR[i],3);
    Serial.print(",");
  }
  Serial.println(" ");
  Serial.print("fCalVeloM : ");
  for (int i = 1; i <= iJumlahSensor; i++){
    Serial.print(fCalVeloM[i],3);
    Serial.print(",");
  }
  Serial.println(" ");
  Serial.print("fCalVeloB : ");
  for (int i = 1; i <= iJumlahSensor; i++){
    Serial.print(fCalVeloB[i],3);
    Serial.print(",");
  }
  Serial.println(" ");
  Serial.print("fCalPresM : ");
  for (int i = 1; i <= iJumlahSensor; i++){
    Serial.print(fCalPresM[i],3);
    Serial.print(",");
  }
  Serial.println(" ");
  Serial.print("fCalPresB : ");
  for (int i = 1; i <= iJumlahSensor; i++){
    Serial.print(fCalPresB[i],3);
    Serial.print(",");
  }
  Serial.println(" ");
}