#include <Arduino.h>
#include <ESP8266WiFi.h>
#include <Firebase_ESP_Client.h>


//Provide the token generation process info.
#include "addons/TokenHelper.h"
//Provide the RTDB payload printing info and other helper functions.
#include "addons/RTDBHelper.h"

#define WIFI_SSID "dgoat"
#define WIFI_PASSWORD "hahahahaha"

#define API_KEY "AIzaSyCeKw51vw3B3U_I3hUH2Hul4pCLBsS52Zo"
#define DATABASE_URL "https://balanedelosreyes-default-rtdb.asia-southeast1.firebasedatabase.app/direction" 

//Define Firebase Data object
FirebaseData fbdo;

FirebaseAuth auth;
FirebaseConfig config;

unsigned long sendDataPrevMillis = 0;

bool signupOK = false;

int PWM1=5; 
int PWM2=4;
int m1=0; 
int m2=2;

void setup(){
  Serial.begin(115200);
  WiFi.begin(WIFI_SSID, WIFI_PASSWORD);
  Serial.print("Connecting to Wi-Fi");
  while (WiFi.status() != WL_CONNECTED){
    Serial.print(".");
    delay(300);
  }
  Serial.println();
  Serial.print("Connected with IP: ");
  Serial.println(WiFi.localIP());
  Serial.println();

  /* Assign the api key (required) */
  config.api_key = API_KEY;
  /* Assign the RTDB URL (required) */
  config.database_url = DATABASE_URL;

  /* Sign up */
  if (Firebase.signUp(&config, &auth, "", "")){
    Serial.println("ok");
    signupOK = true;
  }
  else{
    Serial.printf("%s\n", config.signer.signupError.message.c_str());
  }

  /* Assign the callback function for the long running token generation task */
  config.token_status_callback = tokenStatusCallback; //see addons/TokenHelper.h
  
  Firebase.begin(&config, &auth);
  Firebase.reconnectWiFi(true);

  

  pinMode(PWM1, OUTPUT); 
  pinMode(PWM2, OUTPUT); 
  pinMode(m1, OUTPUT); 
  pinMode(m2, OUTPUT); 
}

void loop() {
  if (Firebase.ready() && signupOK && (millis() - sendDataPrevMillis > 10 || sendDataPrevMillis == 0)) {
    sendDataPrevMillis = millis();
    int leftSpeed = 180; // Set left speed to 100
    int rightSpeed = 180; // Set right speed to 100

    // Backward movement
    if (Firebase.RTDB.getInt(&fbdo, "direction/backward/state")) {
      while (fbdo.intData() == 1) {
        Serial.print("Left Speed: ");
        Serial.println(leftSpeed);
        Serial.print("Right Speed: ");
        Serial.println(rightSpeed);

        analogWrite(PWM1, rightSpeed); 
        digitalWrite(m1, LOW); 
    
        analogWrite(PWM2, leftSpeed); 
        digitalWrite(m2, LOW); 

        Firebase.RTDB.getInt(&fbdo, "direction/backward/state");
      }
      digitalWrite(PWM2, LOW); 
      digitalWrite(m1, LOW); 
      digitalWrite(PWM2, LOW); 
      digitalWrite(m2, LOW); 
    } else {
      Serial.println("BACKWARD FAILED");
      Serial.println("REASON: " + fbdo.errorReason());
    }

    // Forward movement
    if (Firebase.RTDB.getInt(&fbdo, "direction/forward/state")) {
      while (fbdo.intData() == 1) {
        Serial.print("Left Speed: ");
        Serial.println(leftSpeed);
        Serial.print("Right Speed: ");
        Serial.println(rightSpeed);

        analogWrite(PWM1, rightSpeed); 
        digitalWrite(m1, HIGH); 
    
        analogWrite(PWM2, leftSpeed); 
        digitalWrite(m2, HIGH); 

        Firebase.RTDB.getInt(&fbdo, "direction/forward/state");
      }
      digitalWrite(PWM1, HIGH); 
      digitalWrite(m1, LOW); 
      digitalWrite(PWM2, LOW); 
      digitalWrite(m2, LOW);
    } else {
      Serial.println("FORWARD FAILED");
      Serial.println("REASON: " + fbdo.errorReason());
    }

    // Left movement
    if (Firebase.RTDB.getInt(&fbdo, "direction/left/state")) {
      while (fbdo.intData() == 1) {
        Serial.print("Left Speed: ");
        Serial.println(leftSpeed);
        Serial.print("Right Speed: ");
        Serial.println(rightSpeed);

        analogWrite(PWM1, 95); 
        digitalWrite(m1, LOW); 

        analogWrite(PWM2, HIGH); 
        digitalWrite(m2, HIGH); 



        Firebase.RTDB.getInt(&fbdo, "direction/left/state");
      }
      digitalWrite(PWM1, LOW); 
      digitalWrite(m1, LOW); 
      digitalWrite(PWM2, LOW); 
      digitalWrite(m2, LOW);
    } else {
      Serial.println("LEFT FAILED");
      Serial.println("REASON: " + fbdo.errorReason());
    }

    // Right movement
    if (Firebase.RTDB.getInt(&fbdo, "direction/right/state")) {
      while (fbdo.intData() == 1) {
        Serial.print("Left Speed: ");
        Serial.println(leftSpeed);
        Serial.print("Right Speed: ");
        Serial.println(rightSpeed);

        analogWrite(PWM2, 95); 
        digitalWrite(m2, LOW); 

        analogWrite(PWM1, HIGH); 
        digitalWrite(m1, HIGH); 

        Firebase.RTDB.getInt(&fbdo, "direction/right/state");
      }
      digitalWrite(PWM1, LOW); 
      digitalWrite(m1, LOW); 
      digitalWrite(PWM2, LOW); 
      digitalWrite(m2, LOW);
    } else {
      Serial.println("RIGHT FAILED");
      Serial.println("REASON: " + fbdo.errorReason());
    }
  }
}

