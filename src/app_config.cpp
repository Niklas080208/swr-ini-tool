/*
    SWR INI Tool - Switchroot INI Configuration Editor
    Copyright (C) 2026 NiklasCFW
*/

#include "app_config.h"
#include "ini_handler.h"

#include <dirent.h>
#include <sys/stat.h>
#include <algorithm>
#include <cctype>
#include <cstring>
#include <vector>

// Create parent directories for a file path
static void ensureParentDir(const std::string& filePath)
{
    std::string dir = filePath;
    size_t pos = dir.find_last_of('/');
    if (pos == std::string::npos)
        return;
    dir = dir.substr(0, pos);

    // Simple recursive mkdir
    for (size_t i = 1; i < dir.size(); i++)
    {
        if (dir[i] == '/')
        {
            std::string sub = dir.substr(0, i);
            mkdir(sub.c_str(), 0755);
        }
    }
    mkdir(dir.c_str(), 0755);
}

static std::string toLowerCopy(const std::string& s)
{
    std::string out = s;
    std::transform(out.begin(), out.end(), out.begin(),
        [](unsigned char c) { return (char)std::tolower(c); });
    return out;
}

static bool hasIniExtension(const std::string& name)
{
    if (name.size() < 4)
        return false;
    std::string ext = toLowerCopy(name.substr(name.size() - 4));
    return ext == ".ini";
}

static bool startsWithCaseInsensitive(const std::string& value, const std::string& prefix)
{
    if (value.size() < prefix.size())
        return false;
    std::string valuePrefix = toLowerCopy(value.substr(0, prefix.size()));
    return valuePrefix == toLowerCopy(prefix);
}

static std::string findIniByPrefix(const std::string& directory, const std::string& prefix, const std::string& fallbackPath)
{
    DIR* dp = opendir(directory.c_str());
    if (!dp)
        return fallbackPath;

    std::vector<std::string> matches;
    struct dirent* ep;

    while ((ep = readdir(dp)) != nullptr)
    {
        std::string name = ep->d_name;
        if (name == "." || name == "..")
            continue;

        if (!hasIniExtension(name))
            continue;

        if (!startsWithCaseInsensitive(name, prefix))
            continue;

        matches.push_back(name);
    }

    closedir(dp);

    if (matches.empty())
        return fallbackPath;

    std::sort(matches.begin(), matches.end(), [](const std::string& a, const std::string& b) {
        return toLowerCopy(a) < toLowerCopy(b);
    });

    std::string fullPath = directory;
    if (!fullPath.empty() && fullPath.back() != '/')
        fullPath += '/';
    fullPath += matches.front();
    return fullPath;
}

AppConfig& AppConfig::get()
{
    static AppConfig instance;
    return instance;
}

AppConfig::AppConfig()
{
    // Defaults: scan for case-insensitive prefixes first, fallback to legacy names.
    paths[(int)OsTarget::ANDROID] = findIniByPrefix(DEFAULT_BROWSE_DIR, "android", DEFAULT_ANDROID_INI);
    paths[(int)OsTarget::LINUX]   = findIniByPrefix(DEFAULT_BROWSE_DIR, "linux", DEFAULT_LINUX_INI);
    paths[(int)OsTarget::LAKKA]   = findIniByPrefix(DEFAULT_BROWSE_DIR, "lakka", DEFAULT_LAKKA_INI);
}

void AppConfig::load()
{
    IniHandler cfg;
    if (!cfg.load(APP_CONFIG_PATH))
        return; // use defaults

    std::string val;

    val = cfg.get("paths", "android");
    if (!val.empty()) paths[(int)OsTarget::ANDROID] = val;

    val = cfg.get("paths", "linux");
    if (!val.empty()) paths[(int)OsTarget::LINUX] = val;

    val = cfg.get("paths", "lakka");
    if (!val.empty()) paths[(int)OsTarget::LAKKA] = val;
}

void AppConfig::save()
{
    ensureParentDir(APP_CONFIG_PATH);

    IniHandler cfg;
    cfg.load(APP_CONFIG_PATH); // load existing or start fresh

    cfg.set("paths", "android", paths[(int)OsTarget::ANDROID]);
    cfg.set("paths", "linux",   paths[(int)OsTarget::LINUX]);
    cfg.set("paths", "lakka",   paths[(int)OsTarget::LAKKA]);

    cfg.save(APP_CONFIG_PATH);
}

std::string AppConfig::getPath(OsTarget target) const
{
    return paths[(int)target];
}

void AppConfig::setPath(OsTarget target, const std::string& path)
{
    paths[(int)target] = path;
}

const char* AppConfig::getLabel(OsTarget target)
{
    switch (target)
    {
        case OsTarget::ANDROID: return "Android";
        case OsTarget::LINUX:   return "Linux";
        case OsTarget::LAKKA:   return "Lakka";
        default:                return "Unknown";
    }
}
