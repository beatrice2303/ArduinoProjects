#include <WiFi.h>
#include <ThingSpeak.h>

// WiFi credentials - Replace with your network details
const char* ssid = "iPhone";
const char* password = "berich2303";

// ThingSpeak settings - Replace with your API key and channel ID
unsigned long myChannelNumber = 2867261;  // Replace with your channel number
const char* myWriteAPIKey = "X4IQO454AC7EPBU0";  // Replace with your Write API Key

// WiFi client
WiFiClient client;

// Variables to store sensor data
float turbidityValue = 0;
float pHValue = 0;
float tdsValue = 0;

// Timing variables
unsigned long lastTime = 0;
unsigned long timerDelay = 20000;  // Send data every 20 seconds (ThingSpeak free account limit)

void setup() {
  // Initialize serial communications
  Serial.begin(115200);  // For debugging
  Serial0.begin(115200); // Hardware Serial for Arduino communication (RX0/TX0)
  
  // Connect to WiFi
  WiFi.begin(ssid, password);
  Serial.print("Connecting to WiFi");
  
  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }
  
  Serial.println();
  Serial.println("WiFi connected!");
  Serial.print("IP address: ");
  Serial.println(WiFi.localIP());
  
  // Initialize ThingSpeak
  ThingSpeak.begin(client);
  
  Serial.println("ESP32 ready to receive data from Arduino and send to ThingSpeak");
}

void loop() {
  // Read data from Arduino via Serial0 (RX0/TX0)
  if (Serial0.available()) {
    String receivedData = Serial0.readStringUntil('\n');
    receivedData.trim(); // Remove any whitespace
    
    // Parse the received data
    if (parseArduinoData(receivedData)) {
      // Print parsed data for debugging
      Serial.println("Received from Arduino:");
      Serial.println("Turbidity: " + String(turbidityValue));
      Serial.println("pH: " + String(pHValue, 2));
      Serial.println("TDS: " + String(tdsValue, 0) + " ppm");
      Serial.println("---");
    }
  }
  
  // Send data to ThingSpeak every timerDelay milliseconds
  if ((millis() - lastTime) > timerDelay) {
    // Check WiFi connection status
    if (WiFi.status() == WL_CONNECTED) {
      sendToThingSpeak();
    } else {
      Serial.println("WiFi Disconnected! Attempting to reconnect...");
      WiFi.begin(ssid, password);
    }
    
    lastTime = millis();
  }
}

bool parseArduinoData(String data) {
  // Expected format: "Turbidity: 123, pH: 7.45, TDS: 456 ppm"
  
  // Find turbidity value
  int turbidityIndex = data.indexOf("Turbidity: ");
  if (turbidityIndex == -1) return false;
  
  int turbidityStart = turbidityIndex + 11; // Length of "Turbidity: "
  int turbidityEnd = data.indexOf(",", turbidityStart);
  if (turbidityEnd == -1) return false;
  
  String turbidityStr = data.substring(turbidityStart, turbidityEnd);
  turbidityValue = turbidityStr.toFloat();
  
  // Find pH value
  int pHIndex = data.indexOf("pH: ");
  if (pHIndex == -1) return false;
  
  int pHStart = pHIndex + 4; // Length of "pH: "
  int pHEnd = data.indexOf(",", pHStart);
  if (pHEnd == -1) return false;
  
  String pHStr = data.substring(pHStart, pHEnd);
  pHValue = pHStr.toFloat();
  
  // Find TDS value
  int tdsIndex = data.indexOf("TDS: ");
  if (tdsIndex == -1) return false;
  
  int tdsStart = tdsIndex + 5; // Length of "TDS: "
  int tdsEnd = data.indexOf(" ppm", tdsStart);
  if (tdsEnd == -1) return false;
  
  String tdsStr = data.substring(tdsStart, tdsEnd);
  tdsValue = tdsStr.toFloat();
  
  return true;
}

void sendToThingSpeak() {
  // Set the fields with sensor data
  ThingSpeak.setField(1, turbidityValue);  // Field 1: Turbidity
  ThingSpeak.setField(2, pHValue);         // Field 2: pH
  ThingSpeak.setField(3, tdsValue);        // Field 3: TDS
  
  // Write to ThingSpeak
  int x = ThingSpeak.writeFields(myChannelNumber, myWriteAPIKey);
  
  if (x == 200) {
    Serial.println("Channel update successful.");
  } else {
    Serial.println("Problem updating channel. HTTP error code " + String(x));
  }
  
  // Print what was sent
  Serial.println("Data sent to ThingSpeak:");
  Serial.println("Field 1 (Turbidity): " + String(turbidityValue));
  Serial.println("Field 2 (pH): " + String(pHValue, 2));
  Serial.println("Field 3 (TDS): " + String(tdsValue, 0));
  Serial.println("========================");
}

// Function to check WiFi connection and reconnect if needed
void checkWiFiConnection() {
  if (WiFi.status() != WL_CONNECTED) {
    Serial.println("WiFi connection lost. Reconnecting...");
    WiFi.begin(ssid, password);
    
    int attempts = 0;
    while (WiFi.status() != WL_CONNECTED && attempts < 20) {
      delay(500);
      Serial.print(".");
      attempts++;
    }
    
    if (WiFi.status() == WL_CONNECTED) {
      Serial.println("\nWiFi reconnected!");
    } else {
      Serial.println("\nFailed to reconnect to WiFi");
    }
  }
}