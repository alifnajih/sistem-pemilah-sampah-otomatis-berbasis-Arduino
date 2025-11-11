#include <Servo.h>
#include <LiquidCrystal_I2C.h>

// Inisialisasi LCD I2C 4x16
LiquidCrystal_I2C lcd(0x27, 16, 4);

// Inisialisasi Servo
Servo servoMotor;

// Pin untuk sensor ultrasonik
const int trigPin = 9;
const int echoPin = 10;

// Pin untuk sensor proximity
const int proximityPin = 2;

// Variabel jarak
long duration;
int distance;

void setup() {
  // Inisialisasi pin
  pinMode(trigPin, OUTPUT);
  pinMode(echoPin, INPUT);
  pinMode(proximityPin, INPUT);

  // Inisialisasi servo
  servoMotor.attach(3);
  servoMotor.write(90); // Posisi netral

  // Inisialisasi LCD
  lcd.init();
  lcd.backlight();
  lcd.setCursor(0, 0);
  lcd.print("Smart Trash Sorter");
  delay(2000);
  lcd.clear();

  // Inisialisasi Serial Monitor
  Serial.begin(9600);
  Serial.println("Smart Trash Sorter Initialized");
}

void loop() {
  // Mengukur jarak menggunakan sensor ultrasonik
  digitalWrite(trigPin, LOW);
  delayMicroseconds(2);
  digitalWrite(trigPin, HIGH);
  delayMicroseconds(10);
  digitalWrite(trigPin, LOW);
  duration = pulseIn(echoPin, HIGH);
  distance = duration * 0.034 / 2;

  // Menampilkan jarak di Serial Monitor
  Serial.print("Jarak: ");
  Serial.print(distance);
  Serial.println(" cm");

  if (distance < 10) { // Jika ada sampah dalam jarak 10 cm
    lcd.clear();
    lcd.setCursor(0, 0);
    lcd.print("Sampah terdeteksi!");
    Serial.println("Sampah terdeteksi!");

    delay(1000); // Tunggu sebentar untuk deteksi proximity

    // Deteksi organik atau anorganik
    if (digitalRead(proximityPin) == HIGH) { // Sampah organik
      lcd.clear();
      lcd.setCursor(0, 0);
      lcd.print("Sampah Organik");
      Serial.println("Jenis Sampah: Organik");
      servoMotor.write(0); // Putar ke kanan
    } else { // Sampah anorganik
      lcd.clear();
      lcd.setCursor(0, 0);
      lcd.print("Sampah Anorganik");
      Serial.println("Jenis Sampah: Anorganik");
      servoMotor.write(180); // Putar ke kiri
    }
    
    delay(2000); // Tunggu 2 detik untuk pembuangan sampah
    servoMotor.write(90); // Kembali ke posisi netral
  } else {
    lcd.clear();
    lcd.setCursor(0, 0);
    lcd.print("Menunggu Sampah");
    Serial.println("Menunggu sampah...");
  }

  delay(500); // Delay untuk menghindari pengulangan cepat
}
