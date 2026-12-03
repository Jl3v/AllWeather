#pragma once

#include <string>
#include <vector>

struct GeoCandidate
{
    std::wstring name;
    std::wstring display_name;
    double lat = 0.0;
    double lon = 0.0;
};

struct CapitalPreset
{
    const wchar_t* name_en;
    const wchar_t* name_ru;
    double lat;
    double lon;
};

struct WeatherResult
{
    bool ok = false;
    double temperature_c = 0.0;
    int weather_code = 0;
    bool is_day = true;
    std::wstring error;
};

namespace WeatherClient
{
    const std::vector<CapitalPreset>& GetPopularCapitals();

    bool SearchCities(const std::wstring& query,
                      const std::wstring& lang,
                      std::vector<GeoCandidate>& out_results,
                      std::wstring& out_error);

    WeatherResult FetchCurrentTemperature(double lat, double lon);

    std::wstring Trim(const std::wstring& s);
    std::string WideToUtf8(const std::wstring& wstr);
    std::wstring Utf8ToWide(const std::string& str);
}
