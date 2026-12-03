#pragma once

#include "PluginInterface.h"
#include <string>
#include <windows.h>

struct PluginConfig
{
    std::wstring lang = L"en"; // ru, en, es, pt, de, fr, zh
    std::wstring city_name = L"London, United Kingdom";
    double lat = 51.5074;
    double lon = -0.1278;
    int update_interval_min = 15;
    bool use_fahrenheit = false;
    bool show_plus = true;
    bool round_temp = false;
};

class CAllWeatherTempItem : public IPluginItem
{
public:
    virtual const wchar_t* GetItemName() const override;
    virtual const wchar_t* GetItemId() const override;
    virtual const wchar_t* GetItemLableText() const override;
    virtual const wchar_t* GetItemValueText() const override;
    virtual const wchar_t* GetItemValueSampleText() const override;

    void SetValueText(const wchar_t* text);

private:
    wchar_t m_value_buf[32] = L"-- °C";
};

class CAllWeatherIconItem : public IPluginItem
{
public:
    virtual const wchar_t* GetItemName() const override;
    virtual const wchar_t* GetItemId() const override;
    virtual const wchar_t* GetItemLableText() const override;
    virtual const wchar_t* GetItemValueText() const override;
    virtual const wchar_t* GetItemValueSampleText() const override;
    virtual bool IsCustomDraw() const override { return true; }
    virtual int GetItemWidth() const override { return 32; }
    virtual void DrawItem(void* hDC, int x, int y, int w, int h, bool dark_mode) override;

    void SetWeatherState(int wmo_code, bool is_day, bool has_data);

private:
    int m_wmo_code = 0;
    bool m_is_day = true;
    bool m_has_data = false;
};

class CAllWeatherPlugin : public ITMPlugin
{
public:
    static CAllWeatherPlugin& Instance();

    virtual IPluginItem* GetItem(int index) override;
    virtual void DataRequired() override;
    virtual OptionReturn ShowOptionsDialog(void* hParent) override;
    virtual const wchar_t* GetInfo(PluginInfoIndex index) override;
    virtual void OnExtenedInfo(ExtendedInfoIndex index, const wchar_t* data) override;

    void TriggerImmediateRefresh();
    PluginConfig GetConfigCopy();
    void ApplyConfig(const PluginConfig& cfg);
    std::wstring GetStatusSummary(const std::wstring& lang);
    void FormatTemperature(double temp_c, bool use_f, bool show_plus, bool round_temp, wchar_t* out, size_t out_len) const;

    static void SetModuleHandle(HMODULE hMod);
    static HMODULE GetModuleHandle();

private:
    CAllWeatherPlugin();
    ~CAllWeatherPlugin();

    void StartWorkerIfNeeded();
    void StopWorker();
    static DWORD WINAPI WorkerThreadProc(LPVOID param);
    void WorkerLoop();

    void LoadConfig();
    void SaveConfig();
    std::wstring GetModuleDir() const;
    std::wstring GetConfigFilePath() const;

    CAllWeatherTempItem m_temp_item;
    CAllWeatherIconItem m_icon_item;
    std::wstring m_config_dir;

    mutable CRITICAL_SECTION m_cs;
    PluginConfig m_config;
    bool m_has_temp = false;
    double m_last_temp = 0.0;
    int m_last_wmo = 0;
    bool m_last_is_day = true;
    std::wstring m_last_update_str;
    std::wstring m_last_error;

    HANDLE m_thread = nullptr;
    HANDLE m_stop_event = nullptr;
    HANDLE m_wake_event = nullptr;
    bool m_worker_started = false;

    static HMODULE s_hModule;
};
