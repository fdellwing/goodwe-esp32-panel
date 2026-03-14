# GoodWe Panel fuer Elecrow CrowPanel 7.0 (ESP32-S3)

> Disclaimer: Dieses Projekt ist "vibecoded" und wurde iterativ mit KI-Unterstuetzung entwickelt. Bitte vor produktivem Einsatz eigenstaendig pruefen, testen und validieren.

Dieses Projekt zeigt GoodWe-Wechselrichterdaten (Modbus TCP) auf einem Elecrow CrowPanel 7.0 mit ESP32-S3 an.

## Funktionsumfang

- WLAN-Verbindung mit automatischem Reconnect
- GoodWe-Abfrage per fester IP (kein Discovery)
- Dashboard mit PV-, Haus-, Netz- und Batterie-Werten
- Zeitgesteuertes Display-An/Aus (NTP + Zeitzone)

## Hardware

- Elecrow CrowPanel 7.0 (ESP32-S3 N4R8)
- GoodWe-Wechselrichter im gleichen Netzwerk

## Voraussetzungen

- VS Code mit PlatformIO-Erweiterung
- Python 3 (falls PlatformIO per CLI verwendet wird)
- USB-Datenkabel

## Projektaufbau

- [platformio.ini](platformio.ini): Build-, Board- und Library-Konfiguration
- [boards/elecrow_crowpanel_70.json](boards/elecrow_crowpanel_70.json): Board-Definition (4MB Flash, 8MB OPI PSRAM)
- [include/config/UserConfigTemplate.h](include/config/UserConfigTemplate.h): Vorlage fuer benutzerspezifische Einstellungen
- [include/config/UserConfig.h](include/config/UserConfig.h): lokale, nicht versionierte Benutzerkonfiguration

## Erste Inbetriebnahme

1. Repository klonen und in VS Code oeffnen.
2. Benutzerkonfiguration anlegen:
	 - [include/config/UserConfigTemplate.h](include/config/UserConfigTemplate.h) nach [include/config/UserConfig.h](include/config/UserConfig.h) kopieren.
3. In [include/config/UserConfig.h](include/config/UserConfig.h) anpassen:
	 - WLAN: SSID, Passwort
	 - Wechselrichter: Modellname, feste IP, Modbus-Port
	 - UI: Label fuer PV-Strings
	 - Zeitschaltung: Zeitzone, NTP-Server, Ein/Aus-Zeiten
4. Firmware bauen:

```bash
python -m platformio run
```

5. Firmware hochladen:

```bash
python -m platformio run -t upload
```

6. Serielle Ausgabe oeffnen:

```bash
python -m platformio device monitor
```

## Wichtige Hinweise

- [include/config/UserConfig.h](include/config/UserConfig.h) ist in [.gitignore](.gitignore) enthalten, damit keine Zugangsdaten ins Repository gelangen.
- Die Inverter-Kommunikation nutzt eine feste IP. Stelle sicher, dass die IP in [include/config/UserConfig.h](include/config/UserConfig.h) korrekt ist.

## Display-Konfiguration

- Display-Timings und Bus-Pins sind in [include/hal/display/DisplayConfig.h](include/hal/display/DisplayConfig.h) hinterlegt.
- Board-Initialisierung liegt in [include/hal/board/BoardConfig.h](include/hal/board/BoardConfig.h).

## Troubleshooting

- Upload funktioniert nicht:
	- USB-Kabel/Port pruefen.
	- Board neu verbinden und erneut hochladen.
- Keine Werte vom Wechselrichter:
	- WLAN-Verbindung pruefen.
	- IP/Port in [include/config/UserConfig.h](include/config/UserConfig.h) pruefen.
	- Erreichbarkeit des Wechselrichters im LAN pruefen.
- Falsche Uhrzeit oder Schaltzeiten:
	- Zeitzone und NTP-Server in [include/config/UserConfig.h](include/config/UserConfig.h) pruefen.

## Verwendete Kern-Library

- LovyanGFX (ueber [platformio.ini](platformio.ini))
- WiFi ist bereits im Arduino-ESP32-Framework enthalten und wird daher nicht unter lib_deps aufgefuehrt.