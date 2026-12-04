<a id="top"></a>
<div align="center">

# 🌤️ AllWeather

**Worldwide weather plugin for [TrafficMonitor](https://github.com/zhongyang219/TrafficMonitor) with dynamic sunrise/sunset vector icons — no API keys required.**  
*Погодный плагин для TrafficMonitor с динамическими векторными иконками (смена дня и ночи по реальному восходу и закату) и поиском по всему миру без API-ключей.*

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
        <img src="assets/icons/widget_preview.png" alt="AllWeather Widget Preview" width="220"/>
      </td>
      <td align="center">
        <img src="assets/icons/settings_dialog.png" alt="AllWeather Settings Dialog" width="420"/>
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
- 🎨 **Dynamic GDI+ Vector Icons:** Crisp anti-aliased icons drawn natively with automatic day/night switching based on real sunrise and sunset times for your selected city (powered by Open-Meteo `is_day` — adapting naturally to summer and winter daylight hours instead of a fixed clock schedule).
- 🔎 **Smart Global Search + 36 Capitals:** Pick from 36 built-in world capitals (instant load) or search any city on Earth in any language or case (e.g., `london`, `москва`, `tokio`, `北京`), with region & country disambiguation.
- 🌐 **7 UI Languages (Instant Switching):** English, Русский, Español, Português, Deutsch, Français, 简体中文 — auto-detected from Windows UI language on first launch.
- 🌡️ **Flexible Display:** Toggle **°C / °F**, optional `+` sign for positive temperatures, integer rounding, and configurable refresh interval (`10`, `15`, `30`, or `60` min).
- ⚡ **Lightweight & Standalone:** Pure native C++ DLL (`x64` & `x86`), statically linked (`/MT`) — no VC++ Redistributable or .NET runtime required.

<a id="en-icons"></a>
## 🎨 Dynamic Weather Icons

Icons automatically switch between daytime (sun) and nighttime (crescent moon) according to the actual astronomical sunrise and sunset at the selected city's coordinates:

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

> > **Note:** Based on the [original YuLu skin](https://github.com/zhongyang219/TrafficMonitorSkin/blob/master/%E7%9A%AE%E8%82%A4%E4%B8%8B%E8%BD%BD.md#yulu) by **yxw**. The bottom-left clock slot uses the standard `DateTime.dll` plugin (`ra1YX2g1`).

<a id="en-custom-skin"></a>
## 🧩 Custom Skin Integration (`skin.xml`)

To display temperature and the dynamic weather icon inside your own TrafficMonitor skin, map these two plugin item IDs in `skin.xml`:

```xml
<plugin_map>
  <weather>AllWeather_Temperature</weather>
  <weather_icon>AllWeather_Icon</weather_icon>
</plugin_map>
```

Example layout entries inside `<layout_l>`:

```xml
<weather_icon x="91.75" y="143.50" width="32.87" align="0" show="1"/>
<weather x="126.50" y="147.69" width="52.00" align="0" show="1"/>
```

> **Tip:** If you use Fahrenheit (`°F`) without integer rounding (e.g., `+102.4 °F`), set the `<weather>` width to at least `52` px so the trailing `F` is never clipped.

<a id="en-build"></a>
## 🛠️ Building from Source

Requires **Visual Studio 2019/2022** (Desktop development with C++) and **CMake 3.16+**:

```bash
cmake -B build -A x64
cmake --build build --config Release
```

The compiled binary will be at `build/Release/AllWeather.dll`. To build the 32-bit version, replace `-A x64` with `-A Win32`.

<p align="right"><a href="#top">↑ Back to top</a></p>

---

<a id="ru"></a>
# 🇷🇺 Русский

<a id="ru-features"></a>
## ✨ Возможности

- 🌍 **Погода по всему миру без API-ключей:** работает через [Open-Meteo](https://open-meteo.com/) с автоматическим выбором точной метеомодели. Не требует регистрации, ключей и подписок.
- 🎨 **Динамические векторные иконки (GDI+):** чёткая нативная векторная отрисовка со сглаживанием и автоматическим переключением день/ночь по реальному времени восхода и заката солнца в выбранном городе (через параметр Open-Meteo `is_day` — без жёсткой привязки к часам, поэтому летом иконка дольше остаётся дневной, а зимой раньше переходит на ночную).
- 🔎 **Умный глобальный поиск + 36 столиц:** 36 популярных мировых столиц встроены для мгновенного выбора, а поиск находит любой город мира на любом языке и в любом регистре (например, `москва`, `london`, `tokio`, `北京`) с указанием региона и страны.
- 🌐 **7 языков интерфейса (переключение на лету):** Русский, English, Español, Português, Deutsch, Français, 简体中文 — язык определяется автоматически по системе при первом запуске.
- 🌡️ **Гибкое отображение:** переключение **°C / °F**, знак `+` для плюсовых температур, округление до целого градуса и настройка интервала обновления (`10`, `15`, `30` или `60` мин).
- ⚡ **Лёгкий и автономный:** чистый нативный C++ (`x64` и `x86`) со статической линковкой (`/MT`) — работает из коробки без установки VC++ Redistributable и .NET.

<a id="ru-icons"></a>
## 🎨 Динамические погодные иконки

Смена дневных (солнце) и ночных (полумесяц) иконок происходит по фактическому астрономическому восходу и закату солнца для координат выбранного города:

| Погодное условие | День | Ночь |
| :--- | :---: | :---: |
| **Ясно** | <img src="assets/icons/clear_day.svg" width="28" alt="Ясно (день)"/> | <img src="assets/icons/clear_night.svg" width="28" alt="Ясно (ночь)"/> |
| **Переменная облачность** | <img src="assets/icons/partly_day.svg" width="28" alt="Переменная облачность (день)"/> | <img src="assets/icons/partly_night.svg" width="28" alt="Переменная облачность (ночь)"/> |
| **Пасмурно** | <img src="assets/icons/overcast_day.svg" width="28" alt="Пасмурно (день)"/> | <img src="assets/icons/overcast_night.svg" width="28" alt="Пасмурно (ночь)"/> |
| **Туман / Дымка** | <img src="assets/icons/fog_day.svg" width="28" alt="Туман (день)"/> | <img src="assets/icons/fog_night.svg" width="28" alt="Туман (ночь)"/> |
| **Слабый дождь** | <img src="assets/icons/light_rain_day.svg" width="28" alt="Слабый дождь (день)"/> | <img src="assets/icons/light_rain_night.svg" width="28" alt="Слабый дождь (ночь)"/> |
| **Сильный дождь** | <img src="assets/icons/heavy_rain_day.svg" width="28" alt="Сильный дождь (день)"/> | <img src="assets/icons/heavy_rain_night.svg" width="28" alt="Сильный дождь (ночь)"/> |
| **Снег** | <img src="assets/icons/snow_day.svg" width="28" alt="Снег (день)"/> | <img src="assets/icons/snow_night.svg" width="28" alt="Снег (ночь)"/> |
| **Гроза** | <img src="assets/icons/storm_day.svg" width="28" alt="Гроза (день)"/> | <img src="assets/icons/storm_night.svg" width="28" alt="Гроза (ночь)"/> |

<a id="ru-install"></a>
## 📥 Установка

1. Скачайте **`AllWeather-x64.zip`** (или **`AllWeather-x86.zip`** для 32-битного TrafficMonitor) со страницы [**Releases**](https://github.com/Jl3v/AllWeather/releases).
2. Полностью закройте **TrafficMonitor** (ПКМ → **Выход**).
3. Распакуйте `AllWeather.dll` в папку `TrafficMonitor\plugins\`.
4. Запустите **TrafficMonitor** → ПКМ → **Другие функции** → **Управление плагинами** → выберите **AllWeather** → **Опции**, чтобы указать язык, город и формат температуры.

> Настройки автоматически сохраняются в файл `AllWeather.ini` в папке конфигурации TrafficMonitor.

<a id="ru-skin"></a>
## 🖼️ Готовый скин (`YuLu_Dark_AllWeather`)

Не хотите править `skin.xml` вручную? Готовый тёмный скин со скриншота уже лежит в репозитории: [`YuLu_Dark_AllWeather/`](YuLu_Dark_AllWeather).

1. Скачайте папку `YuLu_Dark_AllWeather` (или архив **`YuLu_Dark_AllWeather_Skin.zip`** из раздела [**Releases**](https://github.com/Jl3v/AllWeather/releases)).
2. Скопируйте папку `YuLu_Dark_AllWeather` в `TrafficMonitor\skins\`.
3. ПКМ по **TrafficMonitor** → **Сменить скин** → выберите **`YuLu_Dark_AllWeather`**.

> > **Примечание:** Скин адаптирован на базе [оригинального скина YuLu](https://github.com/zhongyang219/TrafficMonitorSkin/blob/master/%E7%9A%AE%E8%82%A4%E4%B8%8B%E8%BD%BD.md#yulu) от **yxw**. Для отображения часов в левом нижнем углу используется стандартный плагин `DateTime.dll` (`ra1YX2g1`).

<a id="ru-custom-skin"></a>
## 🧩 Подключение в свой скин (`skin.xml`)

Чтобы вывести температуру и динамическую иконку погоды в собственном скине TrafficMonitor, добавьте ID элементов плагина в секцию `<plugin_map>` файла `skin.xml`:

```xml
<plugin_map>
  <weather>AllWeather_Temperature</weather>
  <weather_icon>AllWeather_Icon</weather_icon>
</plugin_map>
```

Пример расположения элементов внутри `<layout_l>`:

```xml
<weather_icon x="91.75" y="143.50" width="32.87" align="0" show="1"/>
<weather x="126.50" y="147.69" width="52.00" align="0" show="1"/>
```

> **Совет:** Если вы используете Фаренгейты (`°F`) без округления (например, `+102.4 °F`), задайте ширину поля `<weather>` не меньше `52` px, чтобы крайняя буква `F` не обрезалась.

<a id="ru-build"></a>
## 🛠️ Сборка из исходников

Потребуются **Visual Studio 2019/2022** (разработка классических приложений на C++) и **CMake 3.16+**:

```bash
cmake -B build -A x64
cmake --build build --config Release
```

Готовый файл появится по пути `build/Release/AllWeather.dll`. Для 32-битной сборки замените `-A x64` на `-A Win32`.

<p align="right"><a href="#top">↑ Наверх</a></p>

---

## 📄 License / Лицензия

Distributed under the **MIT License**. See [LICENSE](LICENSE) for more information.  
Weather data provided by [Open-Meteo.com](https://open-meteo.com/).
