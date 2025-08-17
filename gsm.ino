#include <SoftwareSerial.h>

SoftwareSerial SIM7670Serial(3, 2); // RX, TX

const int maxMessages = 3; // Maximum number of messages to send
int messagesSent = 0;      // Counter for messages sent

void sendATCommand(const char* cmd, const char* expectedResponse, unsigned long timeout) {
  SIM7670Serial.println(cmd);
  String response = "";
  unsigned long startTime = millis();
  bool responseOK = false;

  while (millis() - startTime < timeout) {
    while (SIM7670Serial.available() > 0) {
      char c = SIM7670Serial.read();
      response += c;
    }
    if (response.indexOf(expectedResponse) != -1) {
      responseOK = true;
      break; // Found the expected response
    }
  }
  Serial.println("AT Command Response: " + response);

  if (responseOK) {
    Serial.println("Response OK");
  } else {
    Serial.println("Timeout without expected response");
  }
}

void setup() {
  Serial.begin(115200);
  SIM7670Serial.begin(115200);

  // Check communication with the module
  sendATCommand("AT", "OK", 2000);

  // Set SMS format to text mode
  sendATCommand("AT+CMGF=1", "OK", 2000);

  // Configure the GSM module to notify when a new message is received
  sendATCommand("AT+CNMI=1,2,0,0,0", "OK", 2000);
}

void sendSMS(String number, String message) {
  String cmd = "AT+CMGS=\"" + number + "\"\r\n";
  SIM7670Serial.print(cmd);
  delay(1000);  // Wait for the prompt
  SIM7670Serial.print(message);
  delay(1000);
  SIM7670Serial.write(0x1A); // Send Ctrl+Z to send the message
  delay(5000); // Allow time for the message to be sent

  // Print confirmation to Serial Monitor
  Serial.println("Sent message: " + message); 
}

void loop() {
  if (messagesSent < maxMessages) {
    sendSMS("+91xxxxxxxxxx", "Hello from Arduino!");//Add your Phone number here
    messagesSent++;
    Serial.println("Message sent: " + String(messagesSent));
  } else {
    Serial.println("Max messages sent, stopping...");
    while (true); // Halt further execution
  }

  delay(3000); // Wait 3 seconds before sending the next message
}