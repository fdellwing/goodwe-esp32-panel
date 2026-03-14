#pragma once

namespace ui {
namespace strings {

constexpr const char* kHeaderTitle = "PV Dashboard";
constexpr const char* kHeaderSubtitle = "GoodWe Energie-Monitor";
constexpr const char* kHeaderDateTimeUnavailable = "Datum: --.--.----  Zeit: --:--";

constexpr const char* kWifiConnected = "WLAN verbunden";
constexpr const char* kWifiConnecting = "WLAN verbindet...";
constexpr const char* kWifiDisconnected = "WLAN getrennt";
constexpr const char* kWifiIpPrefix = "IP: ";

constexpr const char* kGridStateImport = "Bezug";
constexpr const char* kGridStateExport = "Einspeisung";
constexpr const char* kGridStateIdle = "Leerlauf";

constexpr const char* kBatteryStateDischarge = "Entladung";
constexpr const char* kBatteryStateCharge = "Ladung";
constexpr const char* kBatteryStateIdle = "Ruhe";

constexpr const char* kLabelSolarPower = "Solarleistung";
constexpr const char* kLabelEnergyToday = "Heute erzeugt:";
constexpr const char* kLabelEnergyTotal = "Gesamt erzeugt:";
constexpr const char* kLabelPvCoverage = "PV-Deckung jetzt:";
constexpr const char* kLabelLastUpdate = "Letzte Aktualisierung:";
constexpr const char* kLabelNoData = "Keine Daten";
constexpr const char* kLabelAgoSec = " Sek.";
constexpr const char* kLabelAgoMin = " Min.";

constexpr const char* kNodeSun = "Sonne";
constexpr const char* kNodeHouse = "Haus";
constexpr const char* kNodeGrid = "Netz";
constexpr const char* kNodeBattery = "Batterie";

constexpr const char* kCardHouseConsumption = "Hausverbrauch";
constexpr const char* kCardGrid = "Netz";
constexpr const char* kCardBattery = "Batterie";

constexpr const char* kStatusUpdating = "WR-Daten werden aktualisiert ...";
constexpr const char* kStatusDisconnected = "Keine Verbindung zum Wechselrichter";
constexpr const char* kStatusNoValidData = "Noch keine gueltigen WR-Daten";

}  // namespace strings
}  // namespace ui
