/*
    SWR INI Tool - Switchroot INI Configuration Editor
    Copyright (C) 2026 Switchroot
*/

#pragma once

#include <borealis.hpp>
#include "ini_handler.h"

class OsConfigTab : public brls::List
{
public:
    OsConfigTab(const std::string& osName, const std::string& iniPath);

    // Reload the tab with a new INI path (clears and rebuilds all UI)
    void reload(const std::string& newIniPath);

private:
    IniHandler ini;
    std::string osName;
    std::string iniPath;
    std::string osSection;

    void buildUI();
    void buildErrorUI(const std::string& title, const std::string& message);
    void saveAndNotify();

    // Create a toggle for a boolean key
    void addBooleanToggle(const std::string& label, const std::string& description,
                          const std::string& key, bool currentValue);

    // Create a dropdown for a frequency key (values in kHz displayed as MHz)
    void addFreqDropdown(const std::string& label, const std::string& description,
                         const std::string& key, uint32_t currentValue,
                         const std::vector<uint32_t>& options);

    // Create a dropdown for a voltage key (values in mV)
    void addVoltageDropdown(const std::string& label, const std::string& description,
                            const std::string& key, uint32_t currentValue,
                            const std::vector<uint32_t>& options);
};
