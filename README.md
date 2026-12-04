<a id="top"></a>
<div align="center">

# 🌤️ AllWeather

**Worldwide weather plugin for [TrafficMonitor](https://github.com/zhongyang219/TrafficMonitor) with dynamic day/night vector icons — no API keys required.**  
*Погодный плагин для TrafficMonitor с динамическими векторными иконками (день/ночь) и поиском по всему миру без API-ключей.*

[![Build AllWeather](https://github.com/Jl3v/AllWeather/actions/workflows/main.yml/badge.svg)](https://github.com/Jl3v/AllWeather/actions/workflows/main.yml)
[![Latest Release](https://img.shields.io/github/v/release/Jl3v/AllWeather?include_prereleases&color=brightgreen)](https://github.com/Jl3v/AllWeather/releases)
[![Platform](https://img.shields.io/badge/Platform-Windows%20x64%20%7C%20x86-0078D6?logo=windows)](https://github.com/Jl3v/AllWeather/releases)
[![C++17](https://img.shields.io/badge/C%2B%2B-17-00599C?logo=cplusplus)](CMakeLists.txt)
[![License: MIT](https://img.shields.io/badge/License-MIT-blue.svg)](LICENSE)

<br>

**🇬🇧 English:** [Features](#en-features) • [Icons](#en-icons) • [Installation](#en-install) • [Ready-to-Use Skin](#en-skin) • [Custom Skin](#en-custom-skin) • [Build](#en-build)  
**🇷🇺 Русский:** [Возможности](#ru-features) • [Иконки](#ru-icons) • [Установка](#ru-install) • [Готовый скин](#ru-skin) • [Свой скин](#ru-custom-skin) • [Сборка](#ru-build)

</div>

---

## 📸 Preview / Превью

<div align="center">
  <table>
    <tr>
      <td align="center"><b>Widget Preview / Виджет</b></td>
      <td align="center"><b>Settings Dialog / Настройки</b></td>
    </tr>
    <tr>
      <td align="center">
        <!-- Загрузи assets/widget_preview.png или вставь прямую ссылку GitHub -->
        <img src="assets/widget_preview.png" alt="AllWeather Widget Preview" width="220"/>
      </td>
      <td align="center">
        <!-- Загрузи assets/settings_dialog.png или вставь прямую ссылку GitHub -->
        <img src="assets/settings_dialog.png" alt="AllWeather Settings Dialog" width="420"/>
      </td>
    </tr>
  </table>
</div>

---

<a id="en"></a>
# 🇬🇧 English

<a id="en-features"></a>
## ✨ Features

- 🌍 **Worldwide Weather (Zero Setup):** Powered by [Open-Meteo](https://open-meteo.com/) with automatic weather model selection. No registration, no API keys, no rate-limit headaches.
- 🎨 **Dynamic GDI+ Vector Icons:** Crisp anti-aliased icons drawn natively with automatic day/night switching.
- 🔎 **Smart Global Search + 36 Capitals:** Pick from 36 built-in world capitals (instant load) or search any city on Earth in any language or case (e.g., `london`, `москва`, `tokio`, `北京`), with region & country disambiguation.
- 🌐 **7 UI Languages (Instant Switching):** English, Русский, Español, Português, Deutsch, Français, 简体中文 — auto-detected from Windows UI language on first launch.
- 🌡️ **Flexible Display:** Toggle **°C / °F**, optional `+` sign for positive temperatures, integer rounding, and configurable refresh interval (`10`, `15`, `30`, or `60` min).
- ⚡ **Lightweight & Standalone:** Pure native C++ DLL (`x64` & `x86`), statically linked (`/MT`) — no VC++ Redistributable or .NET runtime required.

<a id="en-icons"></a>
## 🎨 Dynamic Weather Icons

| Condition | Day | Night |
| :--- | :---: | :---: |
| **Clear sky** | <img src="assets/icons/clear_day.svg" width="28" alt="Clear day"/> | <img src="assets/icons/clear_night.svg" width="28" alt="Clear night"/> |
| **Partly cloudy** | <img src="assets/icons/partly_day.svg" width="28" alt="Partly cloudy day"/> | <img src="assets/icons/partly_night.svg" width="28" alt="Partly cloudy night"/> |
| **Overcast** | <img src="assets/icons/overcast_day.svg" width="28" alt="Overcast day"/> | <img src="assets/icons/overcast_night.svg" width="28" alt="Overcast night"/> |
| **Fog / Mist** | <img src="assets/icons/fog_day.svg" width="28" alt="Fog day"/> | <img src="assets/icons/fog_night.svg" width="28" alt="Fog night"/> |
| **Light rain** | <img src="assets/icons/light_rain_day.svg" width="28" alt="Light rain day"/> | <img src="assets/icons/light_rain_night.svg" width="28" alt="Light rain night"/> |
| **Heavy rain** | <img src="assets/icons/heavy_rain_day.svg" width="28" alt="Heavy rain day"/> | <img src="assets/icons/heavy_rain_night.svg" width="28" alt="Heavy rain night"/> |
| **Snow** | <img src="assets/icons/snow_day.svg" width="28" alt="Snow day"/> | <img src="assets/icons/snow_night.svg" width="28" alt="Snow night"/> |
| **Thunderstorm** | <img src="assets/icons/storm_day.svg" width="28" alt="Thunderstorm day"/> | <img src="assets/icons/storm_night.svg" width="28" alt="Thunderstorm night"/> |

<a id="en-install"></a>
## 📥 Installation

1. Download **`AllWeather-x64.zip`** (or **`AllWeather-x86.zip`** for 32-bit TrafficMonitor) from the [**Releases**](https://github.com/Jl3v/AllWeather/releases) page.
2. Close **TrafficMonitor** completely (Right-click → **Exit**).
3. Extract `AllWeather.dll` into your `TrafficMonitor\plugins\` folder.
4. Start **TrafficMonitor** → Right-click → **Other Functions** → **Plugin Management** → select **AllWeather** → **Options** to choose your language, city, and temperature format.

> Configuration is automatically saved to `AllWeather.ini` in TrafficMonitor's config directory.

<a id="en-skin"></a>
## 🖼️ Ready-to-Use Skin (`YuLu_Dark_AllWeather`)

Don't want to edit `skin.xml` manually? A pre-configured dark skin (matching the preview screenshot) is included right in this repository: [`YuLu_Dark_AllWeather/`](YuLu_Dark_AllWeather).

1. Download the `YuLu_Dark_AllWeather` folder (or **`YuLu_Dark_AllWeather_Skin.zip`** from [**Releases**](https://github.com/Jl3v/AllWeather/releases)).
2. Copy the `YuLu_Dark_AllWeather` folder into `TrafficMonitor\skins\`.
3. Right-click **TrafficMonitor** → **Change Skin** → select **`YuLu_Dark_AllWeather`**.

> **Note:** Based on the original skin by **yxw**. The bottom-left clock slot uses the standard `DateTime.dll` plugin (`ra1YX2g1`).

<a id="en-custom-skin"></a>
## 🧩 Custom Skin Integration (`skin.xml`)

To display temperature and the dynamic weather icon inside your own TrafficMonitor skin, map these two plugin item IDs in `skin.xml`:

```xml
<plugin_map>
  <weather>AllWeather_Temperature</weather>
  <weather_icon>AllWeather_Icon</weather_icon>
</plugin_map>
