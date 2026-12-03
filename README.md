# AllWeather — TrafficMonitor Plugin

[![Build AllWeather](https://github.com/Jl3v/AllWeather/actions/workflows/main.yml/badge.svg)](https://github.com/Jl3v/AllWeather/actions/workflows/main.yml)
[![License: MIT](https://img.shields.io/badge/License-MIT-blue.svg)](LICENSE)

Lightweight worldwide weather plugin for [TrafficMonitor](https://github.com/zhongyang219/TrafficMonitor) with dynamic day/night vector icons and zero API key setup.

*Русская версия инструкции ниже / Russian guide below.*

---

## Features

- **Worldwide coverage (no API key required):** powered by [Open-Meteo](https://open-meteo.com/) with automatic model selection.
- **Dynamic GDI+ weather icons:** clear sun / grey crescent moon, partly cloudy, overcast, fog, light & heavy rain, snow, and thunderstorm.
- **Smart city search + 36 popular capitals:** type any city in any language or case (e.g. `london`, `москва`, `tokio`, `北京`), pick the exact match with country/region.
- **7 UI languages (instant switching):** English, Русский, Español, Português, Deutsch, Français, 简体中文 (auto-detected on first launch).
- **Flexible display:** °C / °F toggle, optional `+` sign, integer rounding, configurable refresh interval (10–60 min).
- **Zero dependencies:** statically linked native C++ DLL (`x64` & `x86`).

## Installation

1. Download `AllWeather-x64.zip` (or `x86` for 32-bit TrafficMonitor) from [Releases](https://github.com/Jl3v/AllWeather/releases) or **Actions → Artifacts**.
2. Close **TrafficMonitor**.
3. Extract `AllWeather.dll` into `TrafficMonitor\plugins\`.
4. Launch **TrafficMonitor** → Right-click → **Plugin Manager** → select **AllWeather** → **Options** to choose your language and city.

## Skin Integration (`skin.xml`)

To place the temperature and dynamic icon inside a custom TrafficMonitor skin, map the following plugin item IDs in your `skin.xml`:

```xml
<plugin_map>
  <AllWeather_Temperature>AllWeather_Temperature</AllWeather_Temperature>
  <AllWeather_Icon>AllWeather_Icon</AllWeather_Icon>
</plugin_map>
```

> **Tip:** If you use Fahrenheit (`°F`) with decimal precision (e.g. `+102.4 °F`), make sure the temperature slot in your skin has a few extra pixels of width.

---

## Возможности (RU)

- **Погода по всему миру без API-ключей:** работает через [Open-Meteo](https://open-meteo.com/).
- **Динамические векторные иконки (день/ночь):** солнце, серый полумесяц, облачность, туман, слабый и сильный дождь, снег, гроза.
- **Удобный поиск любого города + 36 популярных столиц:** понимает ввод на русском, английском и других языках в любом регистре, показывает страну и регион для городов-тёзок.
- **7 языков интерфейса (переключение на лету):** Русский, English, Español, Português, Deutsch, Français, 简体中文.
- **Гибкое отображение:** переключение **°C / °F**, знак `+`, округление до целого, интервал обновления 10–60 мин.

### Установка (RU)

1. Скачайте `AllWeather-x64.zip` из раздела **Releases** (или из **Actions → Artifacts**).
2. Закройте **TrafficMonitor**.
3. Скопируйте `AllWeather.dll` в папку `TrafficMonitor\plugins\` (если ранее стоял `WeatherRU.dll` — удалите его).
4. Запустите **TrafficMonitor** → ПКМ → **Управление плагинами** → **AllWeather** → **Опции**.

---

## Building from Source

```bash
cmake -B build -A x64
cmake --build build --config Release
```

The compiled `AllWeather.dll` will be located in `build/Release/AllWeather.dll`.

## License

[MIT](LICENSE)
