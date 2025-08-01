#include <EEPROM.h>

// Pin Definitions
const int turbidityPin = A2;  // Analog input pin for turbidity sensor
const int pHSensorPin = A1;   // Analog input pin for pH sensor
#define TdsSensorPin A0       // Analog input pin for TDS sensor

// TDS Sensor Parameters (from first code)
#define VREF 5.0              // analog reference voltage(Volt) of the ADC
#define SCOUNT  30            // sum of sample point

int analogBuffer[SCOUNT];     // store the analog value in the array, read from ADC
int analogBufferTemp[SCOUNT];
int analogBufferIndex = 0;
int copyIndex = 0;

float averageVoltage = 0;
float tdsValue = 0;
float temperature = 25.0;     // current temperature for compensation

// Calibration parameters for pH sensor
float neutralVoltage = 2.5;   // Voltage at pH 7.0
float acidFactor = -5.61;     // Slope from calibration

// Timing variables
unsigned long lastSendTime = 0;
const unsigned long sendInterval = 2000; // Send data every 2 seconds

// Median filtering algorithm for TDS sensor
int getMedianNum(int bArray[], int iFilterLen){
  int bTab[iFilterLen];
  for (byte i = 0; i<iFilterLen; i++)
  bTab[i] = bArray[i];
  int i, j, bTemp;
  for (j = 0; j < iFilterLen - 1; j++) {
    for (i = 0; i < iFilterLen - j - 1; i++) {
      if (bTab[i] > bTab[i + 1]) {
        bTemp = bTab[i];
        bTab[i] = bTab[i + 1];
        bTab[i + 1] = bTemp;
      }
    }
  }
  if ((iFilterLen & 1) > 0){
    bTemp = bTab[(iFilterLen - 1) / 2];
  }
  else {
    bTemp = (bTab[iFilterLen / 2] + bTab[iFilterLen / 2 - 1]) / 2;
  }
  return bTemp;
}

// Function to get the average of multiple analog readings for a stable result
float averageAnalogRead(int pin, int samples = 10) {
  long sum = 0;
  for (int i = 0; i < samples; i++) {
    sum += analogRead(pin);
    delay(10); // Small delay between readings to reduce noise
  }
  return (float)sum / samples;
}

void setup() {
  Serial.begin(115200);  // Hardware Serial for ESP32 communication
  pinMode(TdsSensorPin, INPUT);
}

void loop() {
  // TDS Sensor sampling (continuous background sampling)
  static unsigned long analogSampleTimepoint = millis();
  if(millis()-analogSampleTimepoint > 40U){     //every 40 milliseconds,read the analog value from the ADC
    analogSampleTimepoint = millis();
    analogBuffer[analogBufferIndex] = analogRead(TdsSensorPin);    //read the analog value and store into the buffer
    analogBufferIndex++;
    if(analogBufferIndex == SCOUNT){ 
      analogBufferIndex = 0;
    }
  }   
  
  // Read all sensors and process data every 1 second
  static unsigned long printTimepoint = millis();
  if(millis()-printTimepoint > 1000U){
    printTimepoint = millis();
    
    // Process TDS sensor data
    for(copyIndex=0; copyIndex<SCOUNT; copyIndex++){
      analogBufferTemp[copyIndex] = analogBuffer[copyIndex];
    }
    
    // Read the analog value more stable by the median filtering algorithm, and convert to voltage value
    averageVoltage = getMedianNum(analogBufferTemp,SCOUNT) * (float)VREF / 1024.0;
    
    //temperature compensation formula: fFinalResult(25^C) = fFinalResult(current)/(1.0+0.02*(fTP-25.0)); 
    float compensationCoefficient = 1.0+0.02*(temperature-25.0);
    //temperature compensation
    float compensationVoltage=averageVoltage/compensationCoefficient;
    
    //convert voltage value to tds value
    tdsValue=(133.42*compensationVoltage*compensationVoltage*compensationVoltage - 255.86*compensationVoltage*compensationVoltage + 857.39*compensationVoltage)*0.5;
    
    // Read Turbidity Sensor (raw analog value)
    int turbidityValue = analogRead(turbidityPin);

    // Read pH Sensor
    float pHVoltage = averageAnalogRead(pHSensorPin) * (5.0 / 1023.0);
    float pHValue = acidFactor * (pHVoltage - neutralVoltage) + 7.0;

    // Send data to ESP32 every sendInterval milliseconds
    if (millis() - lastSendTime >= sendInterval) {
      sendDataToESP32(turbidityValue, pHValue, tdsValue);
      lastSendTime = millis();
    }
  }
}

void sendDataToESP32(int turbidity, float pH, float tds) {
  // Send data in the format that ESP32 expects
  Serial.print("Turbidity: ");
  Serial.print(turbidity);
  Serial.print(", pH: ");
  Serial.print(pH, 2);
  Serial.print(", TDS: ");
  Serial.print(tds, 0);
  Serial.println(" ppm");
}