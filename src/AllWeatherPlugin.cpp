#include "AllWeatherPlugin.h"
#include "WeatherClient.h"
#include "resource.h"

#include <objidl.h>
#include <shellapi.h>
#include <algorithm>
#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <vector>

using std::min;
using std::max;
#include <gdiplus.h>

#pragma comment(lib, "shell32.lib")
#pragma comment(lib, "gdi32.lib")
#pragma comment(lib, "gdiplus.lib")

HMODULE CAllWeatherPlugin::s_hModule = nullptr;

static ULONG_PTR g_gdiplusToken = 0;
static void EnsureGdiPlus()
{
    if (g_gdiplusToken == 0)
    {
        Gdiplus::GdiplusStartupInput input;
        Gdiplus::GdiplusStartup(&g_gdiplusToken, &input, nullptr);
    }
}

// ================= Localization (7 languages) =================

struct UiStrings
{
    const wchar_t* code;
    const wchar_t* native_name;
    const wchar_t* title;
    const wchar_t* lbl_lang;
    const wchar_t* lbl_city;
    const wchar_t* btn_search;
    const wchar_t* lbl_interval;
    const wchar_t* min_fmt;
    const wchar_t* chk_fahrenheit;
    const wchar_t* chk_plus;
    const wchar_t* chk_round;
    const wchar_t* lbl_source;
    const wchar_t* btn_ok;
    const wchar_t* btn_cancel;
    const wchar_t* st_city;
    const wchar_t* st_error;
    const wchar_t* st_updated;
    const wchar_t* st_waiting;
    const wchar_t* st_searching;
    const wchar_t* st_resolving;
    const wchar_t* st_selected;
    const wchar_t* st_found;
    const wchar_t* st_now;
    const wchar_t* st_day;
    const wchar_t* st_night;
    const wchar_t* err_empty;
    const wchar_t* err_short;
    const wchar_t* err_not_found;
};

static const UiStrings kLanguages[] = {
    {
        L"ru", L"Русский",
        L"Настройки AllWeather",
        L"Язык / Language:",
        L"Город (выберите столицу или введите любой город и нажмите «Найти»):",
        L"Найти",
        L"Интервал обновления:",
        L"%d мин",
        L"Температура в Фаренгейтах (°F)",
        L"Показывать знак «+» для плюсовой температуры (+5 °C)",
        L"Округлять температуру до целого градуса",
        L"Источник: Open-Meteo",
        L"ОК", L"Отмена",
        L"Город: ", L"Ошибка: ", L"Обновлено в ", L"Ожидание первого обновления...",
        L"Поиск городов...", L"Определение координат города...",
        L"Выбран: ", L"Найдено", L"Сейчас: ", L" (день)", L" (ночь)",
        L"Укажите название города.", L"Введите минимум 2 символа.", L"Город не найден."
    },
    {
        L"en", L"English",
        L"AllWeather Settings",
        L"Language:",
        L"City (pick a capital or type any city and click Search):",
        L"Search",
        L"Update interval:",
        L"%d min",
        L"Use Fahrenheit (°F)",
        L"Show '+' sign for positive temperature (+5 °C)",
        L"Round temperature to nearest integer",
        L"Source: Open-Meteo",
        L"OK", L"Cancel",
        L"City: ", L"Error: ", L"Updated at ", L"Waiting for first update...",
        L"Searching cities...", L"Resolving city coordinates...",
        L"Selected: ", L"Found", L"Now: ", L" (day)", L" (night)",
        L"Please enter a city name.", L"Please enter at least 2 characters.", L"City not found."
    },
    {
        L"es", L"Español",
        L"Configuración de AllWeather",
        L"Idioma:",
        L"Ciudad (elige una capital o escribe cualquier ciudad y pulsa Buscar):",
        L"Buscar",
        L"Intervalo de actualización:",
        L"%d min",
        L"Usar Fahrenheit (°F)",
        L"Mostrar signo '+' para temperaturas positivas (+5 °C)",
        L"Redondear temperatura al entero más cercano",
        L"Fuente: Open-Meteo",
        L"Aceptar", L"Cancelar",
        L"Ciudad: ", L"Error: ", L"Actualizado a las ", L"Esperando primera actualización...",
        L"Buscando ciudades...", L"Resolviendo coordenadas...",
        L"Seleccionado: ", L"Encontrado", L"Ahora: ", L" (día)", L" (noche)",
        L"Introduce el nombre de una ciudad.", L"Introduce al menos 2 caracteres.", L"Ciudad no encontrada."
    },
    {
        L"pt", L"Português",
        L"Configurações do AllWeather",
        L"Idioma:",
        L"Cidade (escolha uma capital ou digite qualquer cidade e clique em Buscar):",
        L"Buscar",
        L"Intervalo de atualização:",
        L"%d min",
        L"Usar Fahrenheit (°F)",
        L"Mostrar sinal '+' para temperatura positiva (+5 °C)",
        L"Arredondar temperatura para número inteiro",
        L"Fonte: Open-Meteo",
        L"OK", L"Cancelar",
        L"Cidade: ", L"Erro: ", L"Atualizado às ", L"Aguardando primeira atualização...",
        L"Buscando cidades...", L"Obtendo coordenadas...",
        L"Selecionado: ", L"Encontrado", L"Agora: ", L" (dia)", L" (noite)",
        L"Digite o nome de uma cidade.", L"Digite pelo menos 2 caracteres.", L"Cidade não encontrada."
    },
    {
        L"de", L"Deutsch",
        L"AllWeather-Einstellungen",
        L"Sprache:",
        L"Stadt (Hauptstadt wählen oder beliebige Stadt eingeben und Suchen klicken):",
        L"Suchen",
        L"Aktualisierungsintervall:",
        L"%d Min.",
        L"Fahrenheit verwenden (°F)",
        L"Pluszeichen '+' für positive Temperaturen anzeigen (+5 °C)",
        L"Temperatur auf ganze Zahl runden",
        L"Quelle: Open-Meteo",
        L"OK", L"Abbrechen",
        L"Stadt: ", L"Fehler: ", L"Aktualisiert um ", L"Warte auf erste Aktualisierung...",
        L"Suche Städte...", L"Koordinaten werden ermittelt...",
        L"Ausgewählt: ", L"Gefunden", L"Jetzt: ", L" (Tag)", L" (Nacht)",
        L"Bitte geben Sie eine Stadt ein.", L"Bitte mindestens 2 Zeichen eingeben.", L"Stadt nicht gefunden."
    },
    {
        L"fr", L"Français",
        L"Paramètres AllWeather",
        L"Langue :",
        L"Ville (choisissez une capitale ou saisissez une ville puis cliquez sur Chercher) :",
        L"Chercher",
        L"Intervalle de mise à jour :",
        L"%d min",
        L"Utiliser Fahrenheit (°F)",
        L"Afficher le signe '+' pour les températures positives (+5 °C)",
        L"Arrondir la température à l'entier le plus proche",
        L"Source : Open-Meteo",
        L"OK", L"Annuler",
        L"Ville : ", L"Erreur : ", L"Mis à jour à ", L"En attente de la première mise à jour...",
        L"Recherche de villes...", L"Résolution des coordonnées...",
        L"Sélectionné : ", L"Trouvé", L"Actuellement : ", L" (jour)", L" (nuit)",
        L"Veuillez saisir un nom de ville.", L"Veuillez saisir au moins 2 caractères.", L"Ville introuvable."
    },
    {
        L"zh", L"简体中文",
        L"AllWeather 设置",
        L"语言 / Language:",
        L"城市（选择首都或输入任意城市并点击搜索）：",
        L"搜索",
        L"更新间隔：",
        L"%d 分钟",
        L"使用华氏度 (°F)",
        L"正温度显示 '+' 号 (+5 °C)",
        L"温度四舍五入为整数",
        L"数据来源：Open-Meteo",
        L"确定", L"取消",
        L"城市：", L"错误：", L"更新于 ", L"等待首次更新...",
        L"正在搜索城市...", L"正在获取城市坐标...",
        L"已选择：", L"已找到", L"当前：", L"（白天）", L"（夜间）",
        L"请输入城市名称。", L"请至少输入 2 个字符。", L"未找到该城市。"
    }
};

static constexpr int kLangCount = (int)(sizeof(kLanguages) / sizeof(kLanguages[0]));

static int FindLangIndex(const std::wstring& code)
{
    for (int i = 0; i < kLangCount; ++i)
    {
        if (code == kLanguages[i].code)
            return i;
    }
    return 1; // English default
}

static const UiStrings& GetStrings(const std::wstring& code)
{
    return kLanguages[FindLangIndex(code)];
}

static std::wstring LocalizeSearchError(const std::wstring& err_code, const UiStrings& tr)
{
    if (err_code == L"EMPTY_QUERY") return tr.err_empty;
    if (err_code == L"SHORT_QUERY") return tr.err_short;
    if (err_code == L"NOT_FOUND") return tr.err_not_found;
    return err_code;
}

// ================= CAllWeatherTempItem =================

const wchar_t* CAllWeatherTempItem::GetItemName() const
{
    return L"AllWeather (Temperature)";
}

const wchar_t* CAllWeatherTempItem::GetItemId() const
{
    return L"AllWeather_Temperature";
}

const wchar_t* CAllWeatherTempItem::GetItemLableText() const
{
    return L"";
}

const wchar_t* CAllWeatherTempItem::GetItemValueText() const
{
    return m_value_buf;
}

const wchar_t* CAllWeatherTempItem::GetItemValueSampleText() const
{
    return L"+102.4 °F";
}

void CAllWeatherTempItem::SetValueText(const wchar_t* text)
{
    if (!text) return;
    size_t i = 0;
    for (; i < 31 && text[i] != L'\0'; ++i)
        m_value_buf[i] = text[i];
    m_value_buf[i] = L'\0';
}

// ================= CAllWeatherIconItem =================

const wchar_t* CAllWeatherIconItem::GetItemName() const
{
    return L"AllWeather (Icon)";
}

const wchar_t* CAllWeatherIconItem::GetItemId() const
{
    return L"AllWeather_Icon";
}

const wchar_t* CAllWeatherIconItem::GetItemLableText() const
{
    return L"";
}

const wchar_t* CAllWeatherIconItem::GetItemValueText() const
{
    return L"";
}

const wchar_t* CAllWeatherIconItem::GetItemValueSampleText() const
{
    return L"";
}

void CAllWeatherIconItem::SetWeatherState(int wmo_code, bool is_day, bool has_data)
{
    m_wmo_code = wmo_code;
    m_is_day = is_day;
    m_has_data = has_data;
}

static void DrawSun(Gdiplus::Graphics& g, float cx, float cy, float r, bool with_rays)
{
    Gdiplus::Color outlineCol(255, 32, 34, 44);
    Gdiplus::Color sunFill(255, 255, 198, 56);
    Gdiplus::Color sunRay(255, 255, 174, 42);

    if (with_rays)
    {
        Gdiplus::Pen rayPen(sunRay, max(1.3f, r * 0.24f));
        rayPen.SetStartCap(Gdiplus::LineCapRound);
        rayPen.SetEndCap(Gdiplus::LineCapRound);
        for (int i = 0; i < 8; ++i)
        {
            float ang = i * 3.14159265f / 4.0f;
            float r1 = r * 1.25f;
            float r2 = r * 1.65f;
            g.DrawLine(&rayPen, cx + std::cos(ang) * r1, cy + std::sin(ang) * r1,
                                cx + std::cos(ang) * r2, cy + std::sin(ang) * r2);
        }
    }

    float stroke = max(1.2f, r * 0.18f);
    Gdiplus::SolidBrush outBrush(outlineCol);
    Gdiplus::SolidBrush fillBrush(sunFill);
    g.FillEllipse(&outBrush, cx - r - stroke, cy - r - stroke, (r + stroke) * 2.0f, (r + stroke) * 2.0f);
    g.FillEllipse(&fillBrush, cx - r, cy - r, r * 2.0f, r * 2.0f);
}

static void DrawGreyMoon(Gdiplus::Graphics& g, float cx, float cy, float r)
{
    Gdiplus::Color moonFill(255, 192, 200, 214);
    Gdiplus::Color outlineCol(255, 32, 34, 44);

    const float deg2rad = 3.14159265f / 180.0f;
    const float theta = -35.0f;
    const float alpha = 68.9f;
    const float d = r * 0.72f;

    float cx2 = cx + std::cos(theta * deg2rad) * d;
    float cy2 = cy + std::sin(theta * deg2rad) * d;

    Gdiplus::GraphicsPath path(Gdiplus::FillModeWinding);
    path.AddArc(cx - r, cy - r, r * 2.0f, r * 2.0f, theta + alpha, 360.0f - 2.0f * alpha);
    path.AddArc(cx2 - r, cy2 - r, r * 2.0f, r * 2.0f, theta + alpha + 180.0f, -2.0f * alpha);
    path.CloseFigure();

    Gdiplus::SolidBrush fillBrush(moonFill);
    Gdiplus::Pen outPen(outlineCol, max(1.2f, r * 0.18f));
    outPen.SetLineJoin(Gdiplus::LineJoinRound);
    g.FillPath(&fillBrush, &path);
    g.DrawPath(&outPen, &path);
}

static void DrawCloud(Gdiplus::Graphics& g, float x, float y, float w, float h, Gdiplus::Color fillCol)
{
    Gdiplus::Color outlineCol(255, 32, 34, 44);
    float stroke = max(1.4f, h * 0.10f);

    float rL = h * 0.34f;
    float rM = h * 0.44f;
    float rR = h * 0.30f;

    float cLx = x + w * 0.24f;
    float cLy = y + h - rL;

    float cMx = x + w * 0.48f;
    float cMy = y + h * 0.46f;

    float cRx = x + w * 0.76f;
    float cRy = y + h - rR;

    float bottomY = y + h;
    float rectLeft = cLx;
    float rectRight = cRx;
    float rectTop = min(cLy, cRy) - h * 0.10f;
    float rectH = bottomY - rectTop;

    Gdiplus::SolidBrush outBrush(outlineCol);
    g.FillEllipse(&outBrush, cLx - rL - stroke, cLy - rL - stroke, (rL + stroke) * 2.0f, (rL + stroke) * 2.0f);
    g.FillEllipse(&outBrush, cMx - rM - stroke, cMy - rM - stroke, (rM + stroke) * 2.0f, (rM + stroke) * 2.0f);
    g.FillEllipse(&outBrush, cRx - rR - stroke, cRy - rR - stroke, (rR + stroke) * 2.0f, (rR + stroke) * 2.0f);
    g.FillRectangle(&outBrush, rectLeft, rectTop - stroke, rectRight - rectLeft, rectH + stroke * 2.0f);

    Gdiplus::SolidBrush fillBrush(fillCol);
    g.FillEllipse(&fillBrush, cLx - rL, cLy - rL, rL * 2.0f, rL * 2.0f);
    g.FillEllipse(&fillBrush, cMx - rM, cMy - rM, rM * 2.0f, rM * 2.0f);
    g.FillEllipse(&fillBrush, cRx - rR, cRy - rR, rR * 2.0f, rR * 2.0f);
    g.FillRectangle(&fillBrush, rectLeft, rectTop, rectRight - rectLeft, rectH);
}

void CAllWeatherIconItem::DrawItem(void* hDC, int x, int y, int w, int h, bool dark_mode)
{
    if (!hDC || w <= 4 || h <= 4) return;
    EnsureGdiPlus();

    Gdiplus::Graphics g(reinterpret_cast<HDC>(hDC));
    g.SetSmoothingMode(Gdiplus::SmoothingModeHighQuality);
    g.SetPixelOffsetMode(Gdiplus::PixelOffsetModeHighQuality);

    float cw = static_cast<float>(w);
    float ch = static_cast<float>(h);
    float s = min(cw, ch);

    int code = m_has_data ? m_wmo_code : 2;
    bool is_day = m_has_data ? m_is_day : true;

    bool is_clear = (code == 0);
    bool is_partly = (code == 1 || code == 2);
    bool is_overcast = (code == 3);
    bool is_fog = (code == 45 || code == 48);
    bool is_light_rain = (code == 51 || code == 53 || code == 55 || code == 56 || code == 57 || code == 61 || code == 80);
    bool is_heavy_rain = (code == 63 || code == 65 || code == 66 || code == 67 || code == 81 || code == 82);
    bool is_snow = (code == 71 || code == 73 || code == 75 || code == 77 || code == 85 || code == 86);
    bool is_storm = (code == 95 || code == 96 || code == 99);

    if (is_clear)
    {
        if (is_day)
            DrawSun(g, x + cw * 0.50f, y + ch * 0.50f, s * 0.27f, true);
        else
            DrawGreyMoon(g, x + cw * 0.52f, y + ch * 0.50f, s * 0.36f);
        return;
    }

    if (is_fog)
    {
        if (is_day)
            DrawSun(g, x + cw * 0.50f, y + ch * 0.32f, s * 0.22f, false);
        else
            DrawGreyMoon(g, x + cw * 0.52f, y + ch * 0.32f, s * 0.26f);

        Gdiplus::Pen fogPen(Gdiplus::Color(235, 175, 186, 202), max(1.8f, ch * 0.09f));
        fogPen.SetStartCap(Gdiplus::LineCapRound);
        fogPen.SetEndCap(Gdiplus::LineCapRound);
        g.DrawLine(&fogPen, x + cw * 0.14f, y + ch * 0.58f, x + cw * 0.86f, y + ch * 0.58f);
        g.DrawLine(&fogPen, x + cw * 0.22f, y + ch * 0.74f, x + cw * 0.78f, y + ch * 0.74f);
        g.DrawLine(&fogPen, x + cw * 0.16f, y + ch * 0.90f, x + cw * 0.84f, y + ch * 0.90f);
        return;
    }

    float orbCx = x + cw * 0.70f;
    float orbCy = y + ch * 0.32f;
    if (is_day)
        DrawSun(g, orbCx, orbCy, s * 0.24f, is_partly);
    else
        DrawGreyMoon(g, orbCx, orbCy, s * 0.28f);

    Gdiplus::Color cloudCol = Gdiplus::Color(255, 56, 168, 232);
    if (is_overcast) cloudCol = Gdiplus::Color(255, 118, 152, 184);
    else if (is_heavy_rain || is_storm) cloudCol = Gdiplus::Color(255, 86, 118, 152);

    bool has_precip = (is_light_rain || is_heavy_rain || is_snow || is_storm);
    float cloudW = cw * 0.76f;
    float cloudH = has_precip ? ch * 0.50f : ch * 0.58f;
    float cloudX = x + cw * 0.05f;
    float cloudY = has_precip ? y + ch * 0.20f : y + ch * 0.34f;
    DrawCloud(g, cloudX, cloudY, cloudW, cloudH, cloudCol);

    if (is_light_rain || is_heavy_rain)
    {
        Gdiplus::Pen rainPen(Gdiplus::Color(255, 72, 204, 255), max(1.5f, s * 0.075f));
        rainPen.SetStartCap(Gdiplus::LineCapRound);
        rainPen.SetEndCap(Gdiplus::LineCapRound);
        int count = is_heavy_rain ? 4 : 3;
        float startX = is_heavy_rain ? 0.18f : 0.22f;
        float stepX = is_heavy_rain ? 0.15f : 0.19f;
        for (int i = 0; i < count; ++i)
        {
            float rx = x + cw * (startX + i * stepX);
            float ry = y + ch * (i % 2 == 0 ? 0.74f : 0.78f);
            g.DrawLine(&rainPen, rx, ry, rx - s * 0.06f, ry + ch * 0.16f);
        }
    }
    else if (is_snow)
    {
        Gdiplus::SolidBrush snowBrush(Gdiplus::Color(255, 226, 242, 255));
        float rDot = max(1.5f, s * 0.07f);
        float xs[3] = { 0.24f, 0.43f, 0.62f };
        float ys[3] = { 0.80f, 0.87f, 0.80f };
        for (int i = 0; i < 3; ++i)
        {
            g.FillEllipse(&snowBrush, x + cw * xs[i] - rDot, y + ch * ys[i] - rDot, rDot * 2.0f, rDot * 2.0f);
        }
    }
    else if (is_storm)
    {
        Gdiplus::PointF bolt[6] = {
            { x + cw * 0.44f, y + ch * 0.56f },
            { x + cw * 0.34f, y + ch * 0.76f },
            { x + cw * 0.43f, y + ch * 0.76f },
            { x + cw * 0.37f, y + ch * 0.96f },
            { x + cw * 0.56f, y + ch * 0.70f },
            { x + cw * 0.46f, y + ch * 0.70f }
        };
        Gdiplus::SolidBrush boltBrush(Gdiplus::Color(255, 255, 214, 42));
        Gdiplus::Pen boltOutline(Gdiplus::Color(255, 32, 34, 44), max(1.0f, s * 0.04f));
        g.FillPolygon(&boltBrush, bolt, 6);
        g.DrawPolygon(&boltOutline, bolt, 6);
    }
}

// ================= Options Dialog =================

struct DialogState
{
    CAllWeatherPlugin* plugin = nullptr;
    PluginConfig cfg;
    bool changed = false;
    bool city_coords_selected = true;
    bool showing_search_results = false;
    HFONT link_font = nullptr;
    std::vector<GeoCandidate> current_items;
};

static const int kIntervals[] = { 10, 15, 30, 60 };

static void PopulateCapitalsDropdown(HWND hDlg, DialogState* state, const std::wstring& keep_text)
{
    HWND hCity = GetDlgItem(hDlg, IDC_COMBO_CITY);
    SendMessageW(hCity, CB_RESETCONTENT, 0, 0);
    state->current_items.clear();
    state->showing_search_results = false;

    bool use_ru = (state->cfg.lang == L"ru");
    for (const auto& cap : WeatherClient::GetPopularCapitals())
    {
        GeoCandidate cand;
        cand.display_name = use_ru ? cap.name_ru : cap.name_en;
        cand.name = cand.display_name;
        cand.lat = cap.lat;
        cand.lon = cap.lon;
        state->current_items.push_back(cand);
        SendMessageW(hCity, CB_ADDSTRING, 0, reinterpret_cast<LPARAM>(cand.display_name.c_str()));
    }
    SetWindowTextW(hCity, keep_text.c_str());
}

static void ApplyDialogLanguage(HWND hDlg, DialogState* state)
{
    const UiStrings& tr = GetStrings(state->cfg.lang);

    SetWindowTextW(hDlg, tr.title);
    SetDlgItemTextW(hDlg, IDC_STATIC_LANG, tr.lbl_lang);
    SetDlgItemTextW(hDlg, IDC_STATIC_CITY, tr.lbl_city);
    SetDlgItemTextW(hDlg, IDC_BTN_SEARCH_CITY, tr.btn_search);
    SetDlgItemTextW(hDlg, IDC_STATIC_INTERVAL, tr.lbl_interval);
    SetDlgItemTextW(hDlg, IDC_CHECK_FAHRENHEIT, tr.chk_fahrenheit);
    SetDlgItemTextW(hDlg, IDC_CHECK_SHOW_PLUS, tr.chk_plus);
    SetDlgItemTextW(hDlg, IDC_CHECK_ROUND_TEMP, tr.chk_round);
    SetDlgItemTextW(hDlg, IDC_STATIC_HINT, tr.lbl_source);
    SetDlgItemTextW(hDlg, IDOK, tr.btn_ok);
    SetDlgItemTextW(hDlg, IDCANCEL, tr.btn_cancel);

    HWND hInt = GetDlgItem(hDlg, IDC_COMBO_INTERVAL);
    int cur_sel = (int)SendMessageW(hInt, CB_GETCURSEL, 0, 0);
    if (cur_sel < 0 || cur_sel >= 4)
    {
        cur_sel = 1;
        for (int i = 0; i < 4; ++i)
            if (kIntervals[i] == state->cfg.update_interval_min) cur_sel = i;
    }
    SendMessageW(hInt, CB_RESETCONTENT, 0, 0);
    for (int i = 0; i < 4; ++i)
    {
        wchar_t label[32];
        wsprintfW(label, tr.min_fmt, kIntervals[i]);
        SendMessageW(hInt, CB_ADDSTRING, 0, reinterpret_cast<LPARAM>(label));
    }
    SendMessageW(hInt, CB_SETCURSEL, cur_sel, 0);

    if (!state->showing_search_results)
    {
        wchar_t city_buf[256] = {};
        GetDlgItemTextW(hDlg, IDC_COMBO_CITY, city_buf, 255);
        PopulateCapitalsDropdown(hDlg, state, city_buf);
    }

    SetDlgItemTextW(hDlg, IDC_STATIC_STATUS, state->plugin->GetStatusSummary(state->cfg.lang).c_str());
}

static void PreviewCityWeather(HWND hDlg, DialogState* state, const GeoCandidate& cand, bool is_search, size_t total_found)
{
    const UiStrings& tr = GetStrings(state->cfg.lang);
    auto w = WeatherClient::FetchCurrentTemperature(cand.lat, cand.lon);
    if (w.ok)
    {
        bool use_f = (IsDlgButtonChecked(hDlg, IDC_CHECK_FAHRENHEIT) == BST_CHECKED);
        bool show_p = (IsDlgButtonChecked(hDlg, IDC_CHECK_SHOW_PLUS) == BST_CHECKED);
        bool rnd = (IsDlgButtonChecked(hDlg, IDC_CHECK_ROUND_TEMP) == BST_CHECKED);
        wchar_t tbuf[32] = {};
        state->plugin->FormatTemperature(w.temperature_c, use_f, show_p, rnd, tbuf, 32);

        std::wstring msg;
        if (is_search)
            msg = std::wstring(tr.st_found) + L" (" + std::to_wstring(total_found) + L"): " + cand.display_name;
        else
            msg = std::wstring(tr.st_selected) + cand.display_name;

        msg += L"\n" + std::wstring(tr.st_now) + tbuf + (w.is_day ? tr.st_day : tr.st_night);
        SetDlgItemTextW(hDlg, IDC_STATIC_STATUS, msg.c_str());
    }
    else
    {
        std::wstring msg = std::wstring(tr.st_selected) + cand.display_name + L"\n" + tr.st_error + w.error;
        SetDlgItemTextW(hDlg, IDC_STATIC_STATUS, msg.c_str());
    }
}

static INT_PTR CALLBACK OptionsDlgProc(HWND hDlg, UINT msg, WPARAM wParam, LPARAM lParam)
{
    DialogState* state = reinterpret_cast<DialogState*>(GetWindowLongPtrW(hDlg, GWLP_USERDATA));

    switch (msg)
    {
    case WM_INITDIALOG:
    {
        state = reinterpret_cast<DialogState*>(lParam);
        SetWindowLongPtrW(hDlg, GWLP_USERDATA, reinterpret_cast<LONG_PTR>(state));

        HWND hLang = GetDlgItem(hDlg, IDC_COMBO_LANG);
        for (int i = 0; i < kLangCount; ++i)
        {
            SendMessageW(hLang, CB_ADDSTRING, 0, reinterpret_cast<LPARAM>(kLanguages[i].native_name));
        }
        SendMessageW(hLang, CB_SETCURSEL, FindLangIndex(state->cfg.lang), 0);

        PopulateCapitalsDropdown(hDlg, state, state->cfg.city_name);

        CheckDlgButton(hDlg, IDC_CHECK_FAHRENHEIT, state->cfg.use_fahrenheit ? BST_CHECKED : BST_UNCHECKED);
        CheckDlgButton(hDlg, IDC_CHECK_SHOW_PLUS, state->cfg.show_plus ? BST_CHECKED : BST_UNCHECKED);
        CheckDlgButton(hDlg, IDC_CHECK_ROUND_TEMP, state->cfg.round_temp ? BST_CHECKED : BST_UNCHECKED);

        ApplyDialogLanguage(hDlg, state);

        HFONT hFont = reinterpret_cast<HFONT>(SendDlgItemMessageW(hDlg, IDC_STATIC_HINT, WM_GETFONT, 0, 0));
        if (!hFont) hFont = reinterpret_cast<HFONT>(GetStockObject(DEFAULT_GUI_FONT));
        LOGFONTW lf{};
        if (hFont && GetObjectW(hFont, sizeof(LOGFONTW), &lf))
        {
            lf.lfUnderline = TRUE;
            state->link_font = CreateFontIndirectW(&lf);
            if (state->link_font)
                SendDlgItemMessageW(hDlg, IDC_STATIC_HINT, WM_SETFONT, reinterpret_cast<WPARAM>(state->link_font), TRUE);
        }
        return TRUE;
    }

    case WM_CTLCOLORSTATIC:
    {
        if (reinterpret_cast<HWND>(lParam) == GetDlgItem(hDlg, IDC_STATIC_HINT))
        {
            HDC hdc = reinterpret_cast<HDC>(wParam);
            SetTextColor(hdc, RGB(0, 102, 204));
            SetBkMode(hdc, TRANSPARENT);
            return reinterpret_cast<INT_PTR>(GetSysColorBrush(COLOR_BTNFACE));
        }
        break;
    }

    case WM_SETCURSOR:
    {
        if (reinterpret_cast<HWND>(wParam) == GetDlgItem(hDlg, IDC_STATIC_HINT))
        {
            SetCursor(LoadCursorW(nullptr, IDC_HAND));
            SetWindowLongPtrW(hDlg, DWLP_MSGRESULT, TRUE);
            return TRUE;
        }
        break;
    }

    case WM_COMMAND:
    {
        WORD id = LOWORD(wParam);
        WORD code = HIWORD(wParam);
        const UiStrings& tr = GetStrings(state ? state->cfg.lang : L"en");

        if (id == IDC_COMBO_LANG && code == CBN_SELCHANGE)
        {
            int idx = (int)SendDlgItemMessageW(hDlg, IDC_COMBO_LANG, CB_GETCURSEL, 0, 0);
            if (idx >= 0 && idx < kLangCount)
            {
                state->cfg.lang = kLanguages[idx].code;
                ApplyDialogLanguage(hDlg, state);
            }
            return TRUE;
        }
        else if (id == IDC_COMBO_CITY && code == CBN_EDITCHANGE)
        {
            state->city_coords_selected = false;
            return TRUE;
        }
        else if (id == IDC_COMBO_CITY && code == CBN_SELCHANGE)
        {
            int idx = (int)SendDlgItemMessageW(hDlg, IDC_COMBO_CITY, CB_GETCURSEL, 0, 0);
            if (idx >= 0 && idx < (int)state->current_items.size())
            {
                const auto& c = state->current_items[idx];
                state->cfg.city_name = c.display_name;
                state->cfg.lat = c.lat;
                state->cfg.lon = c.lon;
                state->city_coords_selected = true;
                PreviewCityWeather(hDlg, state, c, false, 1);
            }
            return TRUE;
        }
        else if (id == IDC_STATIC_HINT && code == STN_CLICKED)
        {
            ShellExecuteW(hDlg, L"open", L"https://open-meteo.com/", nullptr, nullptr, SW_SHOWNORMAL);
            return TRUE;
        }
        else if (id == IDC_BTN_SEARCH_CITY)
        {
            wchar_t city_buf[256] = {};
            GetDlgItemTextW(hDlg, IDC_COMBO_CITY, city_buf, 255);
            SetDlgItemTextW(hDlg, IDC_STATIC_STATUS, tr.st_searching);
            UpdateWindow(hDlg);

            std::vector<GeoCandidate> results;
            std::wstring err;
            if (!WeatherClient::SearchCities(city_buf, state->cfg.lang, results, err))
            {
                std::wstring msg_err = std::wstring(tr.st_error) + LocalizeSearchError(err, tr);
                SetDlgItemTextW(hDlg, IDC_STATIC_STATUS, msg_err.c_str());
            }
            else
            {
                state->current_items = results;
                state->showing_search_results = true;
                HWND hCity = GetDlgItem(hDlg, IDC_COMBO_CITY);
                SendMessageW(hCity, CB_RESETCONTENT, 0, 0);
                for (const auto& c : results)
                {
                    SendMessageW(hCity, CB_ADDSTRING, 0, reinterpret_cast<LPARAM>(c.display_name.c_str()));
                }
                SendMessageW(hCity, CB_SETCURSEL, 0, 0);

                state->cfg.city_name = results[0].display_name;
                state->cfg.lat = results[0].lat;
                state->cfg.lon = results[0].lon;
                state->city_coords_selected = true;

                if (results.size() > 1)
                    SendMessageW(hCity, CB_SHOWDROPDOWN, TRUE, 0);

                PreviewCityWeather(hDlg, state, results[0], true, results.size());
            }
            return TRUE;
        }
        else if (id == IDOK)
        {
            wchar_t city_buf[256] = {};
            GetDlgItemTextW(hDlg, IDC_COMBO_CITY, city_buf, 255);
            std::wstring new_city = WeatherClient::Trim(city_buf);

            if (new_city.empty())
            {
                MessageBoxW(hDlg, tr.err_empty, L"AllWeather", MB_OK | MB_ICONWARNING);
                return TRUE;
            }

            if (!state->city_coords_selected && new_city != state->cfg.city_name)
            {
                SetDlgItemTextW(hDlg, IDC_STATIC_STATUS, tr.st_resolving);
                UpdateWindow(hDlg);
                std::vector<GeoCandidate> results;
                std::wstring err;
                if (!WeatherClient::SearchCities(new_city, state->cfg.lang, results, err))
                {
                    std::wstring msg_err = LocalizeSearchError(err, tr);
                    MessageBoxW(hDlg, msg_err.c_str(), L"AllWeather", MB_OK | MB_ICONERROR);
                    return TRUE;
                }
                state->cfg.city_name = results[0].display_name;
                state->cfg.lat = results[0].lat;
                state->cfg.lon = results[0].lon;
            }

            int idx = (int)SendDlgItemMessageW(hDlg, IDC_COMBO_INTERVAL, CB_GETCURSEL, 0, 0);
            if (idx >= 0 && idx < 4)
                state->cfg.update_interval_min = kIntervals[idx];

            state->cfg.use_fahrenheit = (IsDlgButtonChecked(hDlg, IDC_CHECK_FAHRENHEIT) == BST_CHECKED);
            state->cfg.show_plus = (IsDlgButtonChecked(hDlg, IDC_CHECK_SHOW_PLUS) == BST_CHECKED);
            state->cfg.round_temp = (IsDlgButtonChecked(hDlg, IDC_CHECK_ROUND_TEMP) == BST_CHECKED);

            state->changed = true;
            EndDialog(hDlg, IDOK);
            return TRUE;
        }
        else if (id == IDCANCEL)
        {
            EndDialog(hDlg, IDCANCEL);
            return TRUE;
        }
        break;
    }

    case WM_DESTROY:
    {
        if (state && state->link_font)
        {
            DeleteObject(state->link_font);
            state->link_font = nullptr;
        }
        break;
    }
    }
    return FALSE;
}

// ================= CAllWeatherPlugin =================

CAllWeatherPlugin& CAllWeatherPlugin::Instance()
{
    static CAllWeatherPlugin instance;
    return instance;
}

void CAllWeatherPlugin::SetModuleHandle(HMODULE hMod)
{
    s_hModule = hMod;
}

HMODULE CAllWeatherPlugin::GetModuleHandle()
{
    return s_hModule;
}

CAllWeatherPlugin::CAllWeatherPlugin()
{
    InitializeCriticalSection(&m_cs);
    m_stop_event = CreateEventW(nullptr, TRUE, FALSE, nullptr);
    m_wake_event = CreateEventW(nullptr, FALSE, FALSE, nullptr);

    // Auto-detect OS UI language for first launch
    WORD primary = PRIMARYLANGID(GetUserDefaultUILanguage());
    switch (primary)
    {
    case LANG_RUSSIAN:
        m_config.lang = L"ru";
        m_config.city_name = L"Москва, Россия";
        m_config.lat = 55.7558;
        m_config.lon = 37.6173;
        break;
    case LANG_SPANISH:
        m_config.lang = L"es";
        m_config.city_name = L"Madrid, Spain";
        m_config.lat = 40.4168;
        m_config.lon = -3.7038;
        break;
    case LANG_PORTUGUESE:
        m_config.lang = L"pt";
        m_config.city_name = L"Lisbon, Portugal";
        m_config.lat = 38.7223;
        m_config.lon = -9.1393;
        break;
    case LANG_GERMAN:
        m_config.lang = L"de";
        m_config.city_name = L"Berlin, Germany";
        m_config.lat = 52.5200;
        m_config.lon = 13.4050;
        break;
    case LANG_FRENCH:
        m_config.lang = L"fr";
        m_config.city_name = L"Paris, France";
        m_config.lat = 48.8566;
        m_config.lon = 2.3522;
        break;
    case LANG_CHINESE:
        m_config.lang = L"zh";
        m_config.city_name = L"Beijing, China";
        m_config.lat = 39.9042;
        m_config.lon = 116.4074;
        break;
    default:
        m_config.lang = L"en";
        m_config.city_name = L"London, United Kingdom";
        m_config.lat = 51.5074;
        m_config.lon = -0.1278;
        break;
    }
}

CAllWeatherPlugin::~CAllWeatherPlugin()
{
    StopWorker();
    if (m_stop_event) CloseHandle(m_stop_event);
    if (m_wake_event) CloseHandle(m_wake_event);
    DeleteCriticalSection(&m_cs);
}

IPluginItem* CAllWeatherPlugin::GetItem(int index)
{
    if (index == 0)
        return &m_temp_item;
    if (index == 1)
        return &m_icon_item;
    return nullptr;
}

void CAllWeatherPlugin::StartWorkerIfNeeded()
{
    EnterCriticalSection(&m_cs);
    if (!m_worker_started)
    {
        m_worker_started = true;
        ResetEvent(m_stop_event);
        SetEvent(m_wake_event);
        m_thread = CreateThread(nullptr, 0, &CAllWeatherPlugin::WorkerThreadProc, this, 0, nullptr);
    }
    LeaveCriticalSection(&m_cs);
}

void CAllWeatherPlugin::StopWorker()
{
    EnterCriticalSection(&m_cs);
    bool started = m_worker_started;
    m_worker_started = false;
    HANDLE hThread = m_thread;
    m_thread = nullptr;
    LeaveCriticalSection(&m_cs);

    if (started && m_stop_event)
        SetEvent(m_stop_event);
    if (hThread)
    {
        WaitForSingleObject(hThread, 1500);
        CloseHandle(hThread);
    }
}

void CAllWeatherPlugin::TriggerImmediateRefresh()
{
    if (m_wake_event)
        SetEvent(m_wake_event);
}

DWORD WINAPI CAllWeatherPlugin::WorkerThreadProc(LPVOID param)
{
    auto* self = reinterpret_cast<CAllWeatherPlugin*>(param);
    if (self)
        self->WorkerLoop();
    return 0;
}

void CAllWeatherPlugin::WorkerLoop()
{
    HANDLE events[2] = { m_stop_event, m_wake_event };
    DWORD wait_ms = 0;

    while (true)
    {
        DWORD wr = WaitForMultipleObjects(2, events, FALSE, wait_ms);
        if (wr == WAIT_OBJECT_0)
            break;

        PluginConfig cfg_snapshot = GetConfigCopy();
        auto res = WeatherClient::FetchCurrentTemperature(cfg_snapshot.lat, cfg_snapshot.lon);

        EnterCriticalSection(&m_cs);
        if (res.ok)
        {
            m_has_temp = true;
            m_last_temp = res.temperature_c;
            m_last_wmo = res.weather_code;
            m_last_is_day = res.is_day;
            m_last_error.clear();

            SYSTEMTIME st{};
            GetLocalTime(&st);
            wchar_t time_buf[32];
            wsprintfW(time_buf, L"%02d:%02d", (int)st.wHour, (int)st.wMinute);
            m_last_update_str = time_buf;

            int interval = m_config.update_interval_min;
            if (interval < 5) interval = 5;
            wait_ms = (DWORD)interval * 60U * 1000U;
        }
        else
        {
            m_last_error = res.error;
            wait_ms = 2U * 60U * 1000U;
        }
        LeaveCriticalSection(&m_cs);
    }
}

void CAllWeatherPlugin::FormatTemperature(double temp_c, bool use_f, bool show_plus, bool round_temp, wchar_t* out, size_t out_len) const
{
    if (!out || out_len < 16) return;

    double val = use_f ? (temp_c * 9.0 / 5.0 + 32.0) : temp_c;
    const wchar_t* unit = use_f ? L"°F" : L"°C";

    if (round_temp)
    {
        int t = (int)(val >= 0.0 ? (val + 0.5) : (val - 0.5));
        if (t > 0 && show_plus)
            wsprintfW(out, L"+%d %s", t, unit);
        else
            wsprintfW(out, L"%d %s", t, unit);
    }
    else
    {
        int tenths = (int)(val >= 0.0 ? (val * 10.0 + 0.5) : (val * 10.0 - 0.5));
        bool neg = (tenths < 0);
        int abs_t = neg ? -tenths : tenths;
        int whole = abs_t / 10;
        int frac = abs_t % 10;

        if (neg)
            wsprintfW(out, L"-%d.%d %s", whole, frac, unit);
        else if (tenths > 0 && show_plus)
            wsprintfW(out, L"+%d.%d %s", whole, frac, unit);
        else
            wsprintfW(out, L"%d.%d %s", whole, frac, unit);
    }
}

void CAllWeatherPlugin::DataRequired()
{
    StartWorkerIfNeeded();

    wchar_t display[32] = L"-- °C";
    int wmo = 0;
    bool is_day = true;
    bool has_data = false;

    EnterCriticalSection(&m_cs);
    if (m_has_temp)
    {
        has_data = true;
        wmo = m_last_wmo;
        is_day = m_last_is_day;
        FormatTemperature(m_last_temp, m_config.use_fahrenheit, m_config.show_plus, m_config.round_temp, display, 32);
    }
    else
    {
        wsprintfW(display, m_config.use_fahrenheit ? L"-- °F" : L"-- °C");
    }
    LeaveCriticalSection(&m_cs);

    m_temp_item.SetValueText(display);
    m_icon_item.SetWeatherState(wmo, is_day, has_data);
}

ITMPlugin::OptionReturn CAllWeatherPlugin::ShowOptionsDialog(void* hParent)
{
    DialogState state;
    state.plugin = this;
    state.cfg = GetConfigCopy();

    INT_PTR ret = DialogBoxParamW(s_hModule,
                                  MAKEINTRESOURCEW(IDD_OPTIONS_DIALOG),
                                  reinterpret_cast<HWND>(hParent),
                                  OptionsDlgProc,
                                  reinterpret_cast<LPARAM>(&state));

    if (ret == IDOK && state.changed)
    {
        ApplyConfig(state.cfg);
        return OR_OPTION_CHANGED;
    }
    return OR_OPTION_UNCHANGED;
}

PluginConfig CAllWeatherPlugin::GetConfigCopy()
{
    EnterCriticalSection(&m_cs);
    PluginConfig copy = m_config;
    LeaveCriticalSection(&m_cs);
    return copy;
}

void CAllWeatherPlugin::ApplyConfig(const PluginConfig& cfg)
{
    EnterCriticalSection(&m_cs);
    m_config = cfg;
    LeaveCriticalSection(&m_cs);

    SaveConfig();
    TriggerImmediateRefresh();
}

std::wstring CAllWeatherPlugin::GetStatusSummary(const std::wstring& lang)
{
    const UiStrings& tr = GetStrings(lang);

    EnterCriticalSection(&m_cs);
    std::wstring s = std::wstring(tr.st_city) + m_config.city_name + L"\n";
    if (!m_last_error.empty())
    {
        s += std::wstring(tr.st_error) + m_last_error;
    }
    else if (m_has_temp)
    {
        wchar_t tbuf[32] = {};
        FormatTemperature(m_last_temp, m_config.use_fahrenheit, m_config.show_plus, m_config.round_temp, tbuf, 32);
        s += std::wstring(tr.st_updated) + m_last_update_str + L" (" + tbuf + L")";
    }
    else
    {
        s += tr.st_waiting;
    }
    LeaveCriticalSection(&m_cs);
    return s;
}

const wchar_t* CAllWeatherPlugin::GetInfo(PluginInfoIndex index)
{
    switch (index)
    {
    case TMI_NAME:        return L"AllWeather";
    case TMI_DESCRIPTION: return L"Worldwide weather temperature & dynamic day/night icon plugin for TrafficMonitor (Open-Meteo, no API key).";
    case TMI_AUTHOR:      return L"Jl3v";
    case TMI_COPYRIGHT:   return L"MIT License";
    case TMI_VERSION:     return L"1.0.0";
    case TMI_URL:         return L"https://github.com/Jl3v/AllWeather";
    default:              return L"";
    }
}

void CAllWeatherPlugin::OnExtenedInfo(ExtendedInfoIndex index, const wchar_t* data)
{
    if (index == EI_CONFIG_DIR && data != nullptr && data[0] != L'\0')
    {
        m_config_dir = data;
        LoadConfig();
    }
}

std::wstring CAllWeatherPlugin::GetModuleDir() const
{
    std::wstring dir;
    wchar_t path[MAX_PATH] = {};
    if (GetModuleFileNameW(s_hModule, path, MAX_PATH))
    {
        std::wstring full(path);
        size_t slash = full.find_last_of(L"\\/");
        if (slash != std::wstring::npos)
            dir = full.substr(0, slash + 1);
    }
    return dir;
}

std::wstring CAllWeatherPlugin::GetConfigFilePath() const
{
    std::wstring dir = m_config_dir;
    if (dir.empty())
        dir = GetModuleDir();
    if (!dir.empty() && dir.back() != L'\\' && dir.back() != L'/')
        dir.push_back(L'\\');
    return dir + L"AllWeather.ini";
}

void CAllWeatherPlugin::LoadConfig()
{
    std::wstring path = GetConfigFilePath();
    HANDLE hFile = CreateFileW(path.c_str(), GENERIC_READ, FILE_SHARE_READ,
                               nullptr, OPEN_EXISTING, FILE_ATTRIBUTE_NORMAL, nullptr);
    if (hFile == INVALID_HANDLE_VALUE) return;

    DWORD size = GetFileSize(hFile, nullptr);
    if (size == INVALID_FILE_SIZE || size == 0 || size > 65536)
    {
        CloseHandle(hFile);
        return;
    }

    std::string content(size, '\0');
    DWORD read = 0;
    ReadFile(hFile, &content[0], size, &read, nullptr);
    CloseHandle(hFile);
    content.resize(read);

    EnterCriticalSection(&m_cs);
    size_t pos = 0;
    while (pos < content.size())
    {
        size_t nl = content.find('\n', pos);
        if (nl == std::string::npos) nl = content.size();
        std::string line = content.substr(pos, nl - pos);
        pos = nl + 1;

        if (!line.empty() && line.back() == '\r') line.pop_back();
        size_t eq = line.find('=');
        if (eq == std::string::npos) continue;
        std::string key = line.substr(0, eq);
        std::string val = line.substr(eq + 1);

        if (key == "lang")
        {
            std::wstring wlang = WeatherClient::Utf8ToWide(val);
            m_config.lang = kLanguages[FindLangIndex(wlang)].code;
        }
        else if (key == "city") m_config.city_name = WeatherClient::Utf8ToWide(val);
        else if (key == "lat") m_config.lat = std::strtod(val.c_str(), nullptr);
        else if (key == "lon") m_config.lon = std::strtod(val.c_str(), nullptr);
        else if (key == "interval")
        {
            int iv = std::atoi(val.c_str());
            m_config.update_interval_min = (iv < 5) ? 5 : iv;
        }
        else if (key == "fahrenheit") m_config.use_fahrenheit = (val == "1");
        else if (key == "show_plus") m_config.show_plus = (val == "1");
        else if (key == "round_temp") m_config.round_temp = (val == "1");
    }
    LeaveCriticalSection(&m_cs);
}

void CAllWeatherPlugin::SaveConfig()
{
    PluginConfig cfg = GetConfigCopy();
    char lat_buf[32], lon_buf[32];
    std::snprintf(lat_buf, sizeof(lat_buf), "%.5f", cfg.lat);
    std::snprintf(lon_buf, sizeof(lon_buf), "%.5f", cfg.lon);
    std::string lat_s(lat_buf), lon_s(lon_buf);
    std::replace(lat_s.begin(), lat_s.end(), ',', '.');
    std::replace(lon_s.begin(), lon_s.end(), ',', '.');

    std::string data;
    data += "lang=" + WeatherClient::WideToUtf8(cfg.lang) + "\n";
    data += "city=" + WeatherClient::WideToUtf8(cfg.city_name) + "\n";
    data += "lat=" + lat_s + "\n";
    data += "lon=" + lon_s + "\n";
    data += "interval=" + std::to_string(cfg.update_interval_min) + "\n";
    data += "fahrenheit=" + std::string(cfg.use_fahrenheit ? "1" : "0") + "\n";
    data += "show_plus=" + std::string(cfg.show_plus ? "1" : "0") + "\n";
    data += "round_temp=" + std::string(cfg.round_temp ? "1" : "0") + "\n";

    std::wstring path = GetConfigFilePath();
    HANDLE hFile = CreateFileW(path.c_str(), GENERIC_WRITE, 0,
                               nullptr, CREATE_ALWAYS, FILE_ATTRIBUTE_NORMAL, nullptr);
    if (hFile != INVALID_HANDLE_VALUE)
    {
        DWORD written = 0;
        WriteFile(hFile, data.data(), (DWORD)data.size(), &written, nullptr);
        CloseHandle(hFile);
    }
}

// ================= DLL Exports =================

extern "C" __declspec(dllexport) ITMPlugin* TMPluginGetInstance()
{
    return &CAllWeatherPlugin::Instance();
}

BOOL APIENTRY DllMain(HMODULE hModule, DWORD ul_reason_for_call, LPVOID)
{
    if (ul_reason_for_call == DLL_PROCESS_ATTACH)
    {
        CAllWeatherPlugin::SetModuleHandle(hModule);
    }
    return TRUE;
}
