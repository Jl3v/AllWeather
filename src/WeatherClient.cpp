#include "WeatherClient.h"

#include <windows.h>
#include <winhttp.h>
#include <algorithm>
#include <cstdio>
#include <cstdlib>

#pragma comment(lib, "winhttp.lib")

namespace WeatherClient
{

const std::vector<CapitalPreset>& GetPopularCapitals()
{
    static const std::vector<CapitalPreset> kCapitals = {
        { L"Moscow, Russia",            L"Москва, Россия",                55.7558,   37.6173 },
        { L"London, United Kingdom",    L"Лондон, Великобритания",        51.5074,   -0.1278 },
        { L"Washington, D.C., USA",     L"Вашингтон, США",                38.9072,  -77.0369 },
        { L"Paris, France",             L"Париж, Франция",                48.8566,    2.3522 },
        { L"Berlin, Germany",           L"Берлин, Германия",              52.5200,   13.4050 },
        { L"Madrid, Spain",             L"Мадрид, Испания",               40.4168,   -3.7038 },
        { L"Lisbon, Portugal",          L"Лиссабон, Португалия",          38.7223,   -9.1393 },
        { L"Beijing, China",            L"Пекин, Китай",                  39.9042,  116.4074 },
        { L"Tokyo, Japan",              L"Токио, Япония",                 35.6762,  139.6503 },
        { L"Rome, Italy",               L"Рим, Италия",                   41.9028,   12.4964 },
        { L"Ottawa, Canada",            L"Оттава, Канада",                45.4215,  -75.6972 },
        { L"Brasilia, Brazil",          L"Бразилиа, Бразилия",           -15.7975,  -47.8919 },
        { L"Buenos Aires, Argentina",   L"Буэнос-Айрес, Аргентина",      -34.6037,  -58.3816 },
        { L"Mexico City, Mexico",       L"Мехико, Мексика",               19.4326,  -99.1332 },
        { L"Canberra, Australia",       L"Канберра, Австралия",          -35.2809,  149.1300 },
        { L"Seoul, South Korea",        L"Сеул, Южная Корея",             37.5665,  126.9780 },
        { L"New Delhi, India",          L"Нью-Дели, Индия",               28.6139,   77.2090 },
        { L"Ankara, Turkey",            L"Анкара, Турция",                39.9334,   32.8597 },
        { L"Cairo, Egypt",              L"Каир, Египет",                  30.0444,   31.2357 },
        { L"Warsaw, Poland",            L"Варшава, Польша",               52.2297,   21.0122 },
        { L"Prague, Czechia",           L"Прага, Чехия",                  50.0755,   14.4378 },
        { L"Vienna, Austria",           L"Вена, Австрия",                 48.2082,   16.3738 },
        { L"Bern, Switzerland",         L"Берн, Швейцария",               46.9480,    7.4474 },
        { L"Amsterdam, Netherlands",    L"Амстердам, Нидерланды",         52.3676,    4.9041 },
        { L"Brussels, Belgium",         L"Брюссель, Бельгия",             50.8503,    4.3517 },
        { L"Stockholm, Sweden",         L"Стокгольм, Швеция",             59.3293,   18.0686 },
        { L"Oslo, Norway",              L"Осло, Норвегия",                59.9139,   10.7522 },
        { L"Helsinki, Finland",         L"Хельсинки, Финляндия",          60.1699,   24.9384 },
        { L"Athens, Greece",            L"Афины, Греция",                 37.9838,   23.7275 },
        { L"Minsk, Belarus",            L"Минск, Беларусь",               53.9006,   27.5590 },
        { L"Astana, Kazakhstan",        L"Астана, Казахстан",             51.1694,   71.4491 },
        { L"Tbilisi, Georgia",          L"Тбилиси, Грузия",               41.7151,   44.8271 },
        { L"Yerevan, Armenia",          L"Ереван, Армения",               40.1792,   44.4991 },
        { L"Bangkok, Thailand",         L"Бангкок, Таиланд",              13.7563,  100.5018 },
        { L"Singapore, Singapore",      L"Сингапур",                       1.3521,  103.8198 },
        { L"Abu Dhabi, UAE",            L"Абу-Даби, ОАЭ",                 24.4539,   54.3773 }
    };
    return kCapitals;
}

std::wstring Trim(const std::wstring& s)
{
    size_t start = 0;
    while (start < s.size() && (s[start] == L' ' || s[start] == L'\t' || s[start] == L'\r' || s[start] == L'\n'))
        ++start;
    size_t end = s.size();
    while (end > start && (s[end - 1] == L' ' || s[end - 1] == L'\t' || s[end - 1] == L'\r' || s[end - 1] == L'\n'))
        --end;
    return s.substr(start, end - start);
}

std::string WideToUtf8(const std::wstring& wstr)
{
    if (wstr.empty()) return {};
    int len = WideCharToMultiByte(CP_UTF8, 0, wstr.c_str(), (int)wstr.size(), nullptr, 0, nullptr, nullptr);
    if (len <= 0) return {};
    std::string out(len, '\0');
    WideCharToMultiByte(CP_UTF8, 0, wstr.c_str(), (int)wstr.size(), &out[0], len, nullptr, nullptr);
    return out;
}

std::wstring Utf8ToWide(const std::string& str)
{
    if (str.empty()) return {};
    int len = MultiByteToWideChar(CP_UTF8, 0, str.c_str(), (int)str.size(), nullptr, 0);
    if (len <= 0) return {};
    std::wstring out(len, L'\0');
    MultiByteToWideChar(CP_UTF8, 0, str.c_str(), (int)str.size(), &out[0], len);
    return out;
}

static std::string UrlEncodeUtf8(const std::string& s)
{
    static const char* hex = "0123456789ABCDEF";
    std::string out;
    for (unsigned char c : s)
    {
        if ((c >= 'A' && c <= 'Z') || (c >= 'a' && c <= 'z') ||
            (c >= '0' && c <= '9') || c == '-' || c == '_' || c == '.' || c == '~')
        {
            out.push_back((char)c);
        }
        else
        {
            out.push_back('%');
            out.push_back(hex[(c >> 4) & 0xF]);
            out.push_back(hex[c & 0xF]);
        }
    }
    return out;
}

static bool HttpGetHttps(const std::wstring& host, const std::wstring& path, std::string& out_body, std::wstring& out_error)
{
    out_body.clear();
    HINTERNET hSession = WinHttpOpen(L"AllWeather-TrafficMonitor/1.0",
                                     WINHTTP_ACCESS_TYPE_AUTOMATIC_PROXY,
                                     WINHTTP_NO_PROXY_NAME,
                                     WINHTTP_NO_PROXY_BYPASS, 0);
    if (!hSession)
    {
        out_error = L"WinHttpOpen failed";
        return false;
    }

    WinHttpSetTimeouts(hSession, 5000, 5000, 5000, 8000);

    HINTERNET hConnect = WinHttpConnect(hSession, host.c_str(), INTERNET_DEFAULT_HTTPS_PORT, 0);
    if (!hConnect)
    {
        WinHttpCloseHandle(hSession);
        out_error = L"Connection failed";
        return false;
    }

    HINTERNET hRequest = WinHttpOpenRequest(hConnect, L"GET", path.c_str(),
                                            nullptr, WINHTTP_NO_REFERER,
                                            WINHTTP_DEFAULT_ACCEPT_TYPES,
                                            WINHTTP_FLAG_SECURE);
    if (!hRequest)
    {
        WinHttpCloseHandle(hConnect);
        WinHttpCloseHandle(hSession);
        out_error = L"OpenRequest failed";
        return false;
    }

    BOOL ok = WinHttpSendRequest(hRequest, WINHTTP_NO_ADDITIONAL_HEADERS, 0,
                                 WINHTTP_NO_REQUEST_DATA, 0, 0, 0);
    if (ok) ok = WinHttpReceiveResponse(hRequest, nullptr);

    if (!ok)
    {
        WinHttpCloseHandle(hRequest);
        WinHttpCloseHandle(hConnect);
        WinHttpCloseHandle(hSession);
        out_error = L"Network error";
        return false;
    }

    DWORD status_code = 0;
    DWORD status_size = sizeof(status_code);
    WinHttpQueryHeaders(hRequest, WINHTTP_QUERY_STATUS_CODE | WINHTTP_QUERY_FLAG_NUMBER,
                        WINHTTP_HEADER_NAME_BY_INDEX, &status_code, &status_size, WINHTTP_NO_HEADER_INDEX);

    DWORD avail = 0;
    while (WinHttpQueryDataAvailable(hRequest, &avail) && avail > 0)
    {
        std::string chunk(avail, '\0');
        DWORD read = 0;
        if (WinHttpReadData(hRequest, &chunk[0], avail, &read) && read > 0)
        {
            chunk.resize(read);
            out_body += chunk;
        }
        else break;
    }

    WinHttpCloseHandle(hRequest);
    WinHttpCloseHandle(hConnect);
    WinHttpCloseHandle(hSession);

    if (status_code != 200)
    {
        out_error = L"HTTP " + std::to_wstring(status_code);
        return false;
    }
    return true;
}

static bool ExtractJsonNumber(const std::string& json, const std::string& key, double& out_val)
{
    std::string pattern = "\"" + key + "\"";
    size_t pos = json.find(pattern);
    if (pos == std::string::npos) return false;
    pos = json.find(':', pos + pattern.size());
    if (pos == std::string::npos) return false;
    ++pos;
    while (pos < json.size() && (json[pos] == ' ' || json[pos] == '\t')) ++pos;
    if (pos >= json.size()) return false;

    char* end_ptr = nullptr;
    double val = std::strtod(json.c_str() + pos, &end_ptr);
    if (end_ptr == json.c_str() + pos) return false;
    out_val = val;
    return true;
}

static void AppendUtf8CodePoint(std::string& out, unsigned int cp)
{
    if (cp <= 0x7F)
    {
        out.push_back((char)cp);
    }
    else if (cp <= 0x7FF)
    {
        out.push_back((char)(0xC0 | ((cp >> 6) & 0x1F)));
        out.push_back((char)(0x80 | (cp & 0x3F)));
    }
    else if (cp <= 0xFFFF)
    {
        out.push_back((char)(0xE0 | ((cp >> 12) & 0x0F)));
        out.push_back((char)(0x80 | ((cp >> 6) & 0x3F)));
        out.push_back((char)(0x80 | (cp & 0x3F)));
    }
    else
    {
        out.push_back((char)(0xF0 | ((cp >> 18) & 0x07)));
        out.push_back((char)(0x80 | ((cp >> 12) & 0x3F)));
        out.push_back((char)(0x80 | ((cp >> 6) & 0x3F)));
        out.push_back((char)(0x80 | (cp & 0x3F)));
    }
}

static bool ExtractJsonString(const std::string& json, const std::string& key, std::string& out_val)
{
    std::string pattern = "\"" + key + "\"";
    size_t pos = json.find(pattern);
    if (pos == std::string::npos) return false;
    pos = json.find(':', pos + pattern.size());
    if (pos == std::string::npos) return false;
    ++pos;
    while (pos < json.size() && (json[pos] == ' ' || json[pos] == '\t')) ++pos;
    if (pos >= json.size() || json[pos] != '\"') return false;
    ++pos;

    std::string res;
    while (pos < json.size())
    {
        char c = json[pos++];
        if (c == '\\' && pos < json.size())
        {
            char esc = json[pos++];
            if (esc == '\"' || esc == '\\' || esc == '/') res.push_back(esc);
            else if (esc == 'n' || esc == 'r' || esc == 't') res.push_back(' ');
            else if (esc == 'u' && pos + 4 <= json.size())
            {
                std::string hex = json.substr(pos, 4);
                unsigned int cp = (unsigned int)std::strtoul(hex.c_str(), nullptr, 16);
                pos += 4;
                AppendUtf8CodePoint(res, cp);
            }
            else res.push_back(esc);
        }
        else if (c == '\"')
        {
            out_val = res;
            return true;
        }
        else
        {
            res.push_back(c);
        }
    }
    return false;
}

static bool HasCjkChar(const std::wstring& s)
{
    for (wchar_t ch : s)
    {
        if (ch >= 0x4E00 && ch <= 0x9FFF)
            return true;
    }
    return false;
}

static std::string NormalizeApiLang(const std::wstring& lang)
{
    if (lang == L"ru" || lang == L"en" || lang == L"es" ||
        lang == L"pt" || lang == L"de" || lang == L"fr" || lang == L"zh")
    {
        return WideToUtf8(lang);
    }
    return "en";
}

bool SearchCities(const std::wstring& query,
                  const std::wstring& lang,
                  std::vector<GeoCandidate>& out_results,
                  std::wstring& out_error)
{
    out_results.clear();
    out_error.clear();

    std::wstring trimmed = Trim(query);
    if (trimmed.empty())
    {
        out_error = L"EMPTY_QUERY";
        return false;
    }

    // Open-Meteo requires at least 2 characters for Latin/Cyrillic; allow 1+ for CJK
    if (trimmed.size() < 2 && !HasCjkChar(trimmed))
    {
        out_error = L"SHORT_QUERY";
        return false;
    }

    // If user typed "City, Country", strip everything after comma for broader matching
    // while still keeping full query if it's already clean
    std::wstring search_term = trimmed;
    size_t comma = search_term.find(L',');
    if (comma != std::wstring::npos && comma >= 2)
    {
        search_term = Trim(search_term.substr(0, comma));
    }

    std::string q_utf8 = WideToUtf8(search_term);
    std::string lang_utf8 = NormalizeApiLang(lang);
    std::string path_utf8 = "/v1/search?name=" + UrlEncodeUtf8(q_utf8) +
                            "&count=10&language=" + lang_utf8 + "&format=json";

    std::string body;
    if (!HttpGetHttps(L"geocoding-api.open-meteo.com", Utf8ToWide(path_utf8), body, out_error))
    {
        return false;
    }

    size_t arr_pos = body.find("\"results\":[");
    if (arr_pos == std::string::npos)
    {
        out_error = L"NOT_FOUND";
        return false;
    }

    size_t pos = body.find('[', arr_pos);
    while (pos != std::string::npos && out_results.size() < 10)
    {
        size_t obj_start = body.find('{', pos);
        if (obj_start == std::string::npos) break;

        int depth = 0;
        bool in_str = false;
        size_t obj_end = std::string::npos;
        for (size_t i = obj_start; i < body.size(); ++i)
        {
            char c = body[i];
            if (c == '\"' && (i == 0 || body[i - 1] != '\\')) in_str = !in_str;
            else if (!in_str)
            {
                if (c == '{') ++depth;
                else if (c == '}')
                {
                    --depth;
                    if (depth == 0)
                    {
                        obj_end = i;
                        break;
                    }
                }
            }
        }
        if (obj_end == std::string::npos) break;

        std::string obj = body.substr(obj_start, obj_end - obj_start + 1);
        pos = obj_end + 1;

        std::string name_s, admin1_s, country_s;
        double lat = 0.0, lon = 0.0;
        if (ExtractJsonString(obj, "name", name_s) &&
            ExtractJsonNumber(obj, "latitude", lat) &&
            ExtractJsonNumber(obj, "longitude", lon))
        {
            ExtractJsonString(obj, "admin1", admin1_s);
            ExtractJsonString(obj, "country", country_s);

            GeoCandidate cand;
            cand.name = Utf8ToWide(name_s);
            cand.lat = lat;
            cand.lon = lon;

            std::wstring disp = cand.name;
            std::wstring adm = Utf8ToWide(admin1_s);
            std::wstring ctr = Utf8ToWide(country_s);
            if (!adm.empty() && adm != cand.name) disp += L", " + adm;
            if (!ctr.empty()) disp += L", " + ctr;
            cand.display_name = disp;

            out_results.push_back(cand);
        }
    }

    if (out_results.empty())
    {
        out_error = L"NOT_FOUND";
        return false;
    }
    return true;
}

WeatherResult FetchCurrentTemperature(double lat, double lon)
{
    WeatherResult res;

    char lat_buf[32], lon_buf[32];
    std::snprintf(lat_buf, sizeof(lat_buf), "%.4f", lat);
    std::snprintf(lon_buf, sizeof(lon_buf), "%.4f", lon);

    std::string lat_s(lat_buf), lon_s(lon_buf);
    std::replace(lat_s.begin(), lat_s.end(), ',', '.');
    std::replace(lon_s.begin(), lon_s.end(), ',', '.');

    std::string path_utf8 = "/v1/forecast?latitude=" + lat_s + "&longitude=" + lon_s +
                            "&current=temperature_2m,weather_code,is_day&timezone=auto";

    std::string body;
    if (!HttpGetHttps(L"api.open-meteo.com", Utf8ToWide(path_utf8), body, res.error))
    {
        return res;
    }

    size_t cur_pos = body.find("\"current\":{");
    if (cur_pos == std::string::npos)
        cur_pos = body.find("\"current\" :");
    if (cur_pos == std::string::npos)
    {
        res.error = L"Invalid API response";
        return res;
    }

    std::string sub = body.substr(cur_pos);
    if (!ExtractJsonNumber(sub, "temperature_2m", res.temperature_c))
    {
        res.error = L"No temperature field";
        return res;
    }

    double wmo = 0.0;
    if (ExtractJsonNumber(sub, "weather_code", wmo))
        res.weather_code = static_cast<int>(wmo + 0.5);

    double day_flag = 1.0;
    if (ExtractJsonNumber(sub, "is_day", day_flag))
        res.is_day = (day_flag > 0.5);

    res.ok = true;
    return res;
}

} // namespace WeatherClient
