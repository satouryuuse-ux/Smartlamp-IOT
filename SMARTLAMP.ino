#include <Arduino.h>
#include <WiFi.h> //library wifi untuk esp32
#include <FirebaseESP32.h>  //library firebase
int led = 2;
int relay = 4;


// Harus diisi
#define FIREBASE_HOST "https://smartlamp-c2d53-default-rtdb.firebaseio.com/"  //firebase host
#define FIREBASE_AUTH "QgsgjC82P9uLpcHjDsPT5G02wYcaG7fHBDzOYesb"  //firebase auth
#define ssid "MonsterchipRP"  //wifi
#define password "170845G718"  //password wifi
String value;  //variable untuk data (on/off) dari apk ke esp32

// mendeklarasikan objek data dari FirebaseESP8266
FirebaseData firebaseData;

// Timer variables untuk mengirim data ke firebase(1 detik) 
unsigned long lastTime = 0;
unsigned long timerDelay = 1000;

void setup() {
  Serial.begin(9600);
  WiFi.mode(WIFI_STA);  //Set wifi sebagai Station
  Firebase.begin(FIREBASE_HOST, FIREBASE_AUTH);
  pinMode(led, OUTPUT);
  pinMode(relay, OUTPUT);
}

void loop() {
  // Menerima data dari Firebase
if (Firebase.getInt(firebaseData, "/Hasil_Pembacaan/Lampu")) {
        if (firebaseData.dataType() == "string") {
            value = firebaseData.stringData();
            Serial.println("Data dari apk: ");
            Serial.println(value);
        }
}

            if (value == "2"){
              digitalWrite(relay, LOW);
            }
            else if (value == "1"){
              digitalWrite(relay, HIGH);
            }

// Kirim data ke firebase
if ((millis() - lastTime) > timerDelay) {
  // Connect or reconnect to WiFi
    if(WiFi.status() != WL_CONNECTED){
      Serial.print("Connecting to wifi");
      while(WiFi.status() != WL_CONNECTED){
        WiFi.begin(ssid, password); 
        digitalWrite(led, LOW);
        delay(300);
        digitalWrite(led, HIGH);
        delay(300);     
      } 
  Serial.println(WiFi.localIP());
  digitalWrite(led, HIGH);
  delay(100);
  digitalWrite(led, LOW);
  delay(100);
  digitalWrite(led, HIGH);
  delay(100);
  digitalWrite(led, LOW);
  delay(100);
  digitalWrite(led, HIGH);
  delay(100);
  digitalWrite(led, LOW);
  delay(250);
  digitalWrite(led, HIGH);

    }
    
    /*if (Firebase.setFloat(firebaseData, "/Hasil_Pembacaan/Relay", led)){
      Serial.println("Jarak terkirim");
    } else{
      Serial.println("Jarak tidak terkirim");
      Serial.println("Karena: " + firebaseData.errorReason());
    }*/

    
  lastTime = millis();
}
}
