# Sistem de alarmă cu senzor PIR și NodeMCU ESP8266

*Motion sensor alarm system using an HC-SR501 PIR sensor and a NodeMCU ESP8266. Semester project, documentation in Romanian.*

Proiect de semestru la disciplina Microprocesoare, structuri și aplicații II. Senzorul PIR detectează mișcarea, iar placa aprinde un LED și pornește un buzzer. Un buton armează și dezarmează sistemul.

**[Simularea interactivă și videoclipurile](https://ahmedaljafari.github.io/motion-sensor-alarm/)** | Lucrarea: [română](Lucrare/Lucrare_Alarma_PIR_RO.pdf), [engleză](Lucrare/Lucrare_Alarma_PIR_EN.pdf)

![Vederea explodată](Imagini/Vedere_explodata.png)

## Conexiuni

| Pin NodeMCU | Conectat la |
|---|---|
| D1 (GPIO5) | ieșirea senzorului PIR |
| D2 (GPIO4) | buton spre GND, cu pull-up intern |
| D5 (GPIO14) | LED, prin R2 = 220 Ω |
| D6 (GPIO12) | baza tranzistorului BC547, prin R1 = 1 kΩ; R3 = 4,7 kΩ la masă |
| VIN | +5 V pentru senzor și buzzer |

> **Rev 1.1:** R3 este 4,7 kΩ în loc de 10 kΩ, deoarece cu valoarea inițială buzzerul putea suna scurt la pornirea plăcii. Dioda D2 (1N4148) este în paralel cu buzzerul, cu catodul la +5 V. Calculele sunt în lucrare, secțiunile 4.4 și 6.3. Imaginile din Cirkit Designer și videoclipurile arată încă varianta inițială.

![Schema electrică, Rev 1.1](Imagini/Schema_electrica.png)

## Conținut

| Folder | Ce conține |
|---|---|
| `Cod/alarma_pir/` | programul Arduino, versiunea 2 (cea recomandată) |
| `Cod/Motion_Sensor_Alarm/` | programul Arduino, versiunea 1 (inițială) |
| `PCB/` | schema și placa KiCad (rotundă, 100 mm, 2 straturi) și fișierele Gerber |
| `Simulare/` | simularea programului, versiunea 1 (Node.js) și a etajului de ieșire (ngspice) |
| `Cirkit/` | schema de cablare și simularea din Cirkit Designer (cu ESP32, deoarece platforma nu simulează ESP8266) |
| `Lucrare/` | lucrarea în română și în engleză |
| `docs/` | pagina cu simularea interactivă și cele trei videoclipuri |
| `Imagini/` | schema, PCB-ul și ansamblul 3D |

![PCB](Imagini/PCB_3D.png)

## Încărcarea programului

1. În Arduino IDE, instalează pachetul `esp8266` (testat la compilare cu versiunea 3.1.2).
2. Alege placa **NodeMCU 1.0 (ESP-12E Module)**.
3. Deschide `Cod/alarma_pir/alarma_pir.ino` (`logica.h` trebuie să fie în același folder) și apasă Upload.
4. Deschide Serial Monitor la 115200 baud. Senzorul se stabilizează în primele 60 s.

Față de versiunea 1, versiunea 2 lasă 15 s pentru plecare după rearmare, oprește sirena după 3 minute de alarmă continuă și arată fiecare stare printr-un semnal diferit al LED-ului.

## Rularea simulărilor

```
node Simulare/simulare_firmware.js
python Simulare/simulare_spice.py
```

Simularea electrică folosește ngspice din KiCad 10, pe Windows.

## Stadiu

- Ambele versiuni ale programului se compilează pentru ESP8266 și trec testele de pe calculator. Simulările din acest repo și pagina interactivă folosesc versiunea 1.
- Schema și placa (Rev 1.1) trec verificările KiCad fără erori, dar placa nu a fost fabricată. Pe placă nu există cupru sub antena Wi-Fi.
- Montajul fizic nu a fost încă testat.
- Videoclipul „conceptul inițial” folosește alți pini, altă carcasă și alt PCB decât varianta finală.

## Modele 3D folosite

Fișierele SolidWorks și modelele 3D ale componentelor nu sunt incluse, deoarece conțin modele ale altor autori:

- [IoT Smart Smoke & Gas Detector Enclosure](https://grabcad.com/library/iot-smart-smoke-gas-detector-enclosure-1), John Cholen Makigod: carcasa inițială, breadboardul și placa din ansamblu
- [HC-SR501 sensor](https://grabcad.com/library/hc-sr501-sensor-1), Laith Al Sadi
- [Buzzer 12mm Contínuo](https://grabcad.com/library/buzzer-12mm-continuo-1), Rafael Horn
- [NodeMCU ESP8266 V3 for PCB (CH340)](https://grabcad.com/library/nodemcu-esp8266-v3-for-pcb-ch340-1), MSZ98: placa din imaginile PCB-ului

Fișierul KiCad se deschide și fără aceste modele, dar placa NodeMCU și senzorul nu apar în vizualizarea 3D.
