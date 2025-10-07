#include <TinyGPSPlus.h> // Download Library: https://github.com/mikalhart/TinyGPSPlus
#include <SoftwareSerial.h>

static const int RXPin = 16, TXPin = 05;
static const uint32_t GPSBaudRate = 9600;

// The TinyGPSPlus object
TinyGPSPlus gps;

// The serial connection to the GPS device
SoftwareSerial softSerial(RXPin, TXPin);

void setup()
{
  Serial.begin(115200);
  softSerial.begin(GPSBaudRate);
}

void loop()
{
  if(gps.location.isValid()){
    Serial.print("Lat: ");
    Serial.print(gps.location.lat(), 6);
    Serial.print("\tLong: ");
    Serial.println(gps.location.lng(), 6);
  }
  readData(1000);
  if (millis() > 5000 && gps.charsProcessed() < 10)
    Serial.println("Waiting for data...");
}


static void readData(unsigned long ms)
{
  unsigned long start = millis();
  do 
  {
    while (softSerial.available())
      gps.encode(softSerial.read());
  } while (millis() - start < ms);
}
