/*
    SWR INI Tool - Switchroot INI Configuration Editor
    Copyright (C) 2026 Switchroot

    OC parameter definitions and frequency tables.
*/

#pragma once

#include <string>
#include <vector>
#include <cstdint>

// Format a frequency in kHz for display
static inline std::string formatFreqKHz(uint32_t kHz)
{
    char buf[32];
    if (kHz % 1000 == 0)
        snprintf(buf, sizeof(buf), "%u MHz", kHz / 1000);
    else
        snprintf(buf, sizeof(buf), "%.1f MHz", kHz / 1000.0);
    return std::string(buf);
}

// Format a voltage in mV for display
static inline std::string formatVoltageMv(uint32_t mV)
{
    char buf[32];
    snprintf(buf, sizeof(buf), "%u mV", mV);
    return std::string(buf);
}

enum class OcKeyType
{
    BOOLEAN,
    FREQ_KHZ,
    VOLTAGE_MV,
};

struct OcKeyDef
{
    std::string key;
    std::string label;
    std::string description;
    OcKeyType type;
    std::vector<uint32_t> options;
};

// Boolean OC parameters
static const std::vector<OcKeyDef> OC_BOOL_KEYS = {
    {"oc",            "Overclocking",      "Master OC enable switch",                           OcKeyType::BOOLEAN, {}},
    {"dvfsb",         "CPU DVFS Boost",    "Enable extended CPU DVFS boost frequency table",    OcKeyType::BOOLEAN, {}},
    {"gpu_dvfsc",     "GPU DVFS Scaling",  "Enable extended GPU DVFS frequency scaling",        OcKeyType::BOOLEAN, {}},
    {"usb3force",     "Force USB 3.0",     "Force USB 3.0 mode on the dock",                   OcKeyType::BOOLEAN, {}},
    {"ddr200_enable", "DDR200 Enable",     "Enable DDR200 mode for eMMC (Android)",             OcKeyType::BOOLEAN, {}},
};

// Frequency OC parameters (dropdowns)
static const std::vector<OcKeyDef> OC_FREQ_KEYS = {
    {"max_cpu_freq", "Max CPU Frequency", "Maximum CPU clock speed",
        OcKeyType::FREQ_KHZ,
        {1020000, 1224000, 1428000, 1581000, 1683000, 1785000,
         1887000, 1963500, 2091000, 2193000, 2295000, 2397000}},

    {"max_gpu_freq", "Max GPU Frequency", "Maximum GPU clock speed",
        OcKeyType::FREQ_KHZ,
        {768000, 844800, 921600, 998400, 1075200, 1152000, 1267200}},

    {"ram_oc", "RAM Frequency", "RAM overclock frequency",
        OcKeyType::FREQ_KHZ,
        {1600000, 1862400, 1996800, 2131200, 2265600, 2332800, 2400000, 2466000,
         2534400, 2600000, 2665600, 2732000, 2800000, 2864000, 2932800, 3000000,
         3065600, 3132800, 3200000}},
};

// Voltage OC parameters (dropdowns)
static const std::vector<OcKeyDef> OC_VOLTAGE_KEYS = {
    {"ram_oc_vdd2", "RAM VDD2 Voltage", "DRAM VDD2 supply voltage",
        OcKeyType::VOLTAGE_MV,
        {1100, 1125, 1150, 1175, 1200, 1225, 1250}},

    {"ram_oc_vddq", "RAM VDDQ Voltage", "DRAM VDDQ supply voltage",
        OcKeyType::VOLTAGE_MV,
        {550, 575, 600, 625, 650}},
};

// Hekate [config] section boolean keys
struct ConfigKeyDef
{
    std::string key;
    std::string label;
    std::string description;
};

static const std::vector<ConfigKeyDef> CONFIG_BOOL_KEYS = {
    {"autoboot",      "Autoboot",        "Automatically boot the default entry on startup"},
    {"autoboot_list", "Autoboot List",   "Automatically boot from the ini list on startup"},
    {"bootwait",      "Boot Wait",       "Wait for user input before auto-booting"},
    {"autohosoff",    "Auto HOS Off",    "Automatically shut down when booting Horizon OS"},
    {"autonogc",      "Auto NoGC",       "Automatically apply the NoGC patch"},
    {"updater2p",     "Updater to Payload", "Reboot from updater to payload instead of OFW"},
    {"bootprotect",   "Boot Protect",    "Protect boot configuration from accidental changes"},
    {"noticker",      "No Ticker",       "Disable the ticker animation in hekate"},
};

// INI file default paths
#ifdef __SWITCH__
#define DEFAULT_ANDROID_INI "sdmc:/bootloader/ini/Android_OC.ini"
#define DEFAULT_LINUX_INI   "sdmc:/bootloader/ini/Ubuntu_OC.ini"
#define DEFAULT_LAKKA_INI   "sdmc:/bootloader/ini/Lakka_OC.ini"
#else
#define DEFAULT_ANDROID_INI "./Android_OC.ini"
#define DEFAULT_LINUX_INI   "./Ubuntu_OC.ini"
#define DEFAULT_LAKKA_INI   "./Lakka_OC.ini"
#endif
