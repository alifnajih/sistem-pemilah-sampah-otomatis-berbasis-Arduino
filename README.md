Program ini adalah sistem **pemilah sampah otomatis** berbasis Arduino yang menggunakan:

* **Sensor ultrasonik HC-SR04** → mendeteksi keberadaan sampah di depan alat,
* **Sensor proximity** → menentukan jenis sampah (organik atau anorganik),
* **Servo motor** → memutar mekanik pemilah untuk menjatuhkan sampah ke tong yang sesuai,
* **LCD I2C 4x16** → menampilkan status sistem.

---

### 🔹 **1. Inisialisasi Komponen**

Pada bagian `setup()`:

* Pin **trig** dan **echo** diatur untuk sensor ultrasonik.
* Pin **proximity** diatur sebagai input digital.
* Servo terhubung ke pin **D3**, dan mulai dari posisi **90° (netral)**.
* LCD diinisialisasi untuk menampilkan teks “Smart Trash Sorter”.
* Serial monitor diaktifkan untuk debugging.

---

### 🔹 **2. Deteksi Jarak dengan Ultrasonik**

Di bagian `loop()`:

```cpp
digitalWrite(trigPin, LOW);
delayMicroseconds(2);
digitalWrite(trigPin, HIGH);
delayMicroseconds(10);
digitalWrite(trigPin, LOW);
duration = pulseIn(echoPin, HIGH);
distance = duration * 0.034 / 2;
```

Kode di atas mengukur **jarak (cm)** antara sensor dan objek (sampah).
Jika **jarak < 10 cm**, berarti **ada sampah terdeteksi**.

---

### 🔹 **3. Deteksi Jenis Sampah**

Setelah sampah terdeteksi:

```cpp
if (digitalRead(proximityPin) == HIGH) {
   // Organik
} else {
   // Anorganik
}
```

* Jika **sensor proximity HIGH**, dianggap **sampah organik**.
* Jika **LOW**, dianggap **sampah anorganik**.

---

### 🔹 **4. Gerakan Servo**

* Jika **organik**, servo bergerak ke **0°** (buang ke kanan).
* Jika **anorganik**, servo bergerak ke **180°** (buang ke kiri).
* Setelah 2 detik, servo kembali ke posisi **90° (netral)**.

---

### 🔹 **5. LCD dan Serial Monitor**

LCD menampilkan status:

* “Menunggu Sampah”
* “Sampah terdeteksi!”
* “Sampah Organik / Anorganik”

Serial monitor menampilkan teks debug yang sama untuk memudahkan pemantauan sistem.

---

## 🔌 **Wiring / Skematik Koneksi**

| Komponen                                            | Pin Arduino | Keterangan                                                   |
| --------------------------------------------------- | ----------- | ------------------------------------------------------------ |
| **Sensor Ultrasonik HC-SR04**                       | 9 (Trig)    | Trigger (output dari Arduino)                                |
|                                                     | 10 (Echo)   | Echo (input ke Arduino)                                      |
|                                                     | 5V & GND    | Daya sensor                                                  |
| **Sensor Proximity (Infrared/Induktif/Capacitive)** | 2           | Output digital sensor                                        |
|                                                     | 5V & GND    | Daya sensor                                                  |
| **Servo Motor (SG90 / MG90S)**                      | 3           | Sinyal kontrol servo                                         |
|                                                     | 5V & GND    | Daya servo (disarankan ambil daya eksternal jika servo kuat) |
| **LCD I2C 4x16**                                    | SDA → A4    | Jalur data I2C                                               |
|                                                     | SCL → A5    | Jalur clock I2C                                              |
|                                                     | 5V & GND    | Daya LCD                                                     |

---

### ⚙️ **Catatan Penting**

1. **Servo membutuhkan arus besar** — gunakan **power eksternal 5V** jika servo tidak kuat atau reset Arduino sering terjadi.
2. Pastikan alamat **I2C LCD (0x27)** sesuai dengan modul LCD kamu.
3. Jarak sensor ultrasonik bisa diatur — misalnya <15 cm jika kamu ingin deteksi lebih jauh.
4. Sensor proximity harus disesuaikan dengan bahan sampah (logam, plastik, organik, dll).
