#include <SoftwareSerial.h>

// Define GSM module pins
#define GSM_TX_PIN 7
#define GSM_RX_PIN 8

// Replace with your phone number
#define DESTINATION_NUMBER "+759926933"

// Create a SoftwareSerial object to communicate with the GSM module
SoftwareSerial gsmSerial(GSM_TX_PIN, GSM_RX_PIN);

void setup() {
  // Start serial communication
  Serial.begin(9600);
  gsmSerial.begin(9600);

  Serial.println("Initializing GSM module...");

  // Enable the GSM module to send location information
  gsmSerial.println("AT+SAPBR=3,1,\"CONTYPE\",\"GPRS\"");
  delay(1000);
  gsmSerial.println("AT+SAPBR=3,1,\"APN\",\"your_apn_here\"");
  delay(1000);
  gsmSerial.println("AT+SAPBR=1,1");
  delay(3000);
}

void loop() {
  // Check if data is available from the GSM module
  if (gsmSerial.available()) {
    String response = gsmSerial.readStringUntil('\n');
    Serial.println(response);

    // Check if the response contains the location information
    if (response.startsWith("+CIPGSMLOC:")) {
      // Extract and send the location information via SMS
      String location = response.substring(12);
      sendLocationSMS(location);
    }
  }
}

void sendLocationSMS(String location) {
  // Format the SMS message with the location
  String smsMessage = "Location: " + location;

  // Send SMS
  gsmSerial.println("AT+CMGF=1"); // Set SMS mode to text
  delay(1000);
  gsmSerial.print("AT+CMGS=\"");
  gsmSerial.print(DESTINATION_NUMBER);
  gsmSerial.println("\"");
  delay(1000);
  gsmSerial.print(smsMessage);
  delay(1000);
  gsmSerial.write(26); // End the SMS message with Ctrl+Z
  delay(1000);

  Serial.println("Location SMS sent.");
}