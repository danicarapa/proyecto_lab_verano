#include <Wire.h>
#include <Adafruit_INA219.h>
#include "max6675.h"

#include <SPI.h>
#include "Adafruit_MAX31855.h"

Adafruit_INA219 ina219;

#define MAXDO   3
#define MAXCS   4
#define MAXCLK  5

Adafruit_MAX31855 thermocouple(MAXCLK, MAXCS, MAXDO);

void setup(void) 
{
  Serial.begin(9600);
  while (!Serial) delay(1); // wait for Serial on Leonardo/Zero, etc
  
  // Initialize the INA219.
  // By default the initialization will use the largest range (32V, 2A).  However
  // you can call a setCalibration function to change this range (see comments).
  if (! ina219.begin()) {
    Serial.println("Failed to find INA219 chip");
    while (1) { delay(10); }
  }
  // To use a slightly lower 32V, 1A range (higher precision on amps):
  //ina219.setCalibration_32V_1A();
  // Or to use a lower 16V, 400mA range (higher precision on volts and amps):
  ina219.setCalibration_16V_400mA();

  //Initialize MAX31855
  //Serial.println("MAX31855 test");
  // wait for MAX chip to stabilize
  delay(500);
  //Serial.print("Initializing sensor...");
  if (!thermocouple.begin()) {
    Serial.println("ERROR.");
    while (1) delay(10);
  }
  //Serial.println("DONE.");
}

void loop(void) 
{
  float busvoltage = 0;
  float current_mA = 0;
  float resistence = 0;
  double temp_C = 0;
  String error = "-";

  busvoltage = ina219.getBusVoltage_V();
  current_mA = ina219.getCurrent_mA();

  resistence = busvoltage*1000/current_mA;

  double c = thermocouple.readCelsius();
  if (isnan(c)) {
    //A continuación se comentan los errores para que no sean impresos en Excel. Si hay error, el programa directamente no imprime nad
    //Para escanear la fuente del error, se pueden descomentar las siguientes lineas
    //Serial.println("Thermocouple fault(s) detected!");
    uint8_t e = thermocouple.readError();
    //if (e & MAX31855_FAULT_OPEN) Serial.print("FAULT: Thermocouple is open - no connections.");
    //if (e & MAX31855_FAULT_SHORT_GND) error = "FAULT: Thermocouple is short-circuited to GND.";
    //if (e & MAX31855_FAULT_SHORT_VCC) error = "FAULT: Thermocouple is short-circuited to VCC.";
  }else{
    temp_C = c+273.15;
    Serial.print(temp_C); Serial.print(","); Serial.print(current_mA); Serial.print(","); Serial.print(busvoltage); Serial.print(","); Serial.print(resistence); Serial.print("\n"); 
  }

  //delay lee en ms, por lo tanto se toman datos cada 15 segundos
  delay(15000);
}
