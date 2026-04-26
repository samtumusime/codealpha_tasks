#include <WiFi.h>
#include <HTTPClient.h>

// --- NETWORK SETTINGS ---
const char* ssid = "QUANTUM 2873"; 
const char* password = "12345678"; 
const char* serverUrl = "http://   192.168.137.1/security/post_data.php"; 

const int ledRed = 25; const int ledGreen = 17; const int ledBlue = 16;
const int trigPin = 12; const int echoPin = 13;
const int buzzer = 33;

void setup() {
  Serial.begin(115200); 
  pinMode(trigPin, OUTPUT); pinMode(echoPin, INPUT);
  pinMode(ledRed, OUTPUT); pinMode(ledGreen, OUTPUT); pinMode(ledBlue, OUTPUT);
  pinMode(buzzer, OUTPUT);

  WiFi.begin(ssid, password);
  Serial.print("Connecting to WiFi");
  while (WiFi.status() != WL_CONNECTED) { delay(500); Serial.print("."); }
  Serial.println("\nSystem Online! IP: " + WiFi.localIP().toString());
}

void loop() {
  long duration; int distance;
  digitalWrite(trigPin, LOW); delayMicroseconds(2);
  digitalWrite(trigPin, HIGH); delayMicroseconds(10);
  digitalWrite(trigPin, LOW);
  duration = pulseIn(echoPin, HIGH);
  distance = duration * 0.034 / 2;

  // Added serial print to see distance in real-time
  Serial.print("Distance: "); Serial.print(distance); Serial.println(" cm");

  if (distance > 0 && distance <= 10) {
    sendData("RED", distance, "ACTIVE");
    digitalWrite(ledRed, HIGH); digitalWrite(buzzer, HIGH); 
    delay(350);
    digitalWrite(ledRed, LOW); digitalWrite(buzzer, LOW); 
    delay(250);
  } 
  else if (distance > 10 && distance <= 20) {
    sendData("GREEN", distance, "ACTIVE");
    digitalWrite(ledGreen, HIGH); digitalWrite(buzzer, HIGH);
    delay(400);
    digitalWrite(ledGreen, LOW); digitalWrite(buzzer, LOW);
    delay(300);
  } 
  else if (distance > 20 && distance <= 30) {
    sendData("BLUE", distance, "ACTIVE");
    digitalWrite(ledBlue, HIGH); digitalWrite(buzzer, HIGH);
    delay(450);
    digitalWrite(ledBlue, LOW); digitalWrite(buzzer, LOW);
    delay(350);
  }
}

void sendData(String led, int dist, String bz) {
  if(WiFi.status() == WL_CONNECTED) {
    HTTPClient http;
    String url = String(serverUrl) + "?led=" + led + "&dist=" + String(dist) + "&buzzer=" + bz;
    
    Serial.println("Attempting to send to: " + url);
    
    http.begin(url);
    int httpResponseCode = http.GET();
    
    if (httpResponseCode > 0) {
      Serial.print("HTTP Response code: ");
      Serial.println(httpResponseCode); // 200 means success
    } else {
      Serial.print("Error code: ");
      Serial.println(httpResponseCode); // -1 means connection failed
    }
    http.end();
  } else {
    Serial.println("WiFi Disconnected!");
  }
}