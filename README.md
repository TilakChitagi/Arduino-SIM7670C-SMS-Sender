# Arduino GSM A7670C SMS Sender

This project demonstrates how to send SMS messages using an **Arduino Uno** and a **GSM A7670C GSM module**.  
It sends a fixed number of SMS messages to a predefined phone number using **AT commands**.

---

## Features
- Initializes communication with the GSM A7670C module via SoftwareSerial.  
- Configures the GSM module in **Text SMS mode**.  
- Sends up to **3 SMS messages** automatically.  
- Stops execution after reaching the maximum message count.  
- Prints **AT command responses** on the Serial Monitor for debugging.  

---

## Hardware Requirements
- Arduino Uno (or compatible board)  
- GSM A7670C GSM Module  
- SIM card with active SMS service  
- Jumper wires  
- Power supply for GSM module (recommended 12V/2A)  

---

## Circuit Connections

| GSM A7670C Pin | Arduino Pin |
|--------------|-------------|
| TX           | D3 (SoftwareSerial RX) |
| RX           | D2 (SoftwareSerial TX) |
| GND          | GND |
| VCC          | 12V (external recommended) |

> The GSM A7670C requires stable 12V and sufficient current (up to 2A).  
> Connect the GSM module ground to Arduino ground.

---

## Software Requirements
- Arduino IDE  
- Arduino `SoftwareSerial` library (included by default)

---

## Code Explanation
1. **AT Communication Setup**  
   - `AT` checks module response.  
   - `AT+CMGF=1` sets SMS to text mode.  
   - `AT+CNMI=1,2,0,0,0` configures new SMS notifications.  

2. **Sending SMS**  
   - `AT+CMGS="+91xxxxxxxxxx"` sets recipient number.  
   - Message text is written.  
   - `Ctrl+Z (0x1A)` sends the message.  

3. **Message Limit**  
   - By default, the sketch sends **3 messages** and then halts.  
   - Adjust `maxMessages` to increase or decrease this limit.  

---

## Usage
1. Open Arduino IDE and upload the code to your Arduino Uno.  
2. Replace the phone number in the code:  
   ```cpp
   sendSMS("+91xxxxxxxxxx", "Hello from Arduino!");

---

Watch the full step-by-step tutorial here:  
[Send SMS with Arduino Uno and SIM7670C GSM Module](https://youtu.be/PPnYhkwZN1o)
