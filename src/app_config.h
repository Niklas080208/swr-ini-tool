/*
    SWR INI Tool - Switchroot INI Configuration Editor
    Copyright (C) 2026 Switchroot
*/

#pragma once

#include <string>
#include "oc_defs.h"

#ifdef __SWITCH__
#define APP_CONFIG_PATH "sdmc:/config/swr-ini-tool/config.ini"
#define DEFAULT_BROWSE_DIR "sdmc:/bootloader/ini/"
#else
#define APP_CONFIG_PATH "./swr-ini-tool.cfg"
#define DEFAULT_BROWSE_DIR "./"
#endif

enum class OsTarget
{
    ANDROID = 0,
    LINUX,
    LAKKA,
    COUNT
};

class AppConfig
{
public:
    static AppConfig& get();

    void load();
    void save();

    std::string getPath(OsTarget target) const;
    void setPath(OsTarget target, const std::string& path);

    static const char* getLabel(OsTarget target);

private:
    AppConfig();

    std::string paths[(int)OsTarget::COUNT];
};
