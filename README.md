# Smart Solar Tracker & Telemetry Station

Proiect care vizează optimizarea captării energiei solare folosind un sistem de tracking pe o singură axă, echipat cu senzori digitali de înaltă precizie și o stație de telemetrie pentru monitorizarea randamentului în timp real.

---

## 🚀 Prezentare Generală
Sistemul utilizează un algoritm de calcul diferențial bazat pe intensitatea luminoasă (Lux) pentru a orienta un panou fotovoltaic perpendicular pe sursa de lumină. Spre deosebire de sistemele rudimentare cu fotorezistențe (LDR), acest prototip utilizează comunicare digitală I2C, eliminând erorile analogice și necesitatea calibrărilor manuale.

### 💡 Puncte Forte ale Proiectului:
* **Digital First:** Utilizarea senzorilor **BH1750** (Digital Ambient Light) pentru precizie de laborator.
* **Telemetrie Completă:** Monitorizarea instantanee a producției de energie (**INA219**).
* **Power Management:** Implementarea unui „Mod de Noapte” inteligent (software & hardware) pentru conservarea energiei acumulatorului prin oprirea ecranului OLED.
* **Independență Energetică:** Sistemul se auto-susține printr-un management eficient de încărcare/descărcare a bateriei Li-Ion.

---

## 🛠️ Tech Stack & Hardware

| Categorie | Componente Utilizate |
| :--- | :--- |
| **Microcontroler** | Arduino UNO (ATmega328P) |
| **Senzori Lumină** | 2x BH1750 (Digital I2C Light Sensor) |
| **Monitorizare Putere** | INA219 (Voltage/Current/Power Bi-directional Sensor) |
| **Afișaj** | OLED SSD1306 (128x64 px, I2C) |
| **Actuatori** | Servomotor SG90 |
| **Power Supply** | Panou Solar, Acumulator 18650, TP4056 (Charger), MT3608 (Step-Up) |

---

## 📸 Galerie & Vizualizare Proiect

![Imagine Ansamblu](./galerie/ansamblu1.jpeg)
![Imagine Ansamblu](./galerie/ansamblu2.jpeg)
![Imagine Ansamblu](./galerie/ansamblu3.jpeg)
