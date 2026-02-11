/*
    SWR INI Tool - Switchroot INI Configuration Editor
    Copyright (C) 2026 Switchroot
*/

#include "main_frame.h"

#include "os_config_tab.h"
#include "settings_tab.h"
#include "about_tab.h"
#include "logo.h"
#include "app_config.h"

OsConfigTab* MainFrame::osTabs[(int)OsTarget::COUNT] = {};

MainFrame::MainFrame() : TabFrame()
{
    AppConfig& cfg = AppConfig::get();

    // Header logo
    this->setIcon(new Logo(LogoStyle::HEADER));

    // OS configuration tabs — paths from config
    osTabs[(int)OsTarget::ANDROID] = new OsConfigTab("Android", cfg.getPath(OsTarget::ANDROID));
    osTabs[(int)OsTarget::LINUX]   = new OsConfigTab("Linux",   cfg.getPath(OsTarget::LINUX));
    osTabs[(int)OsTarget::LAKKA]   = new OsConfigTab("Lakka",   cfg.getPath(OsTarget::LAKKA));

    this->addTab("Android", osTabs[(int)OsTarget::ANDROID]);
    this->addTab("Linux",   osTabs[(int)OsTarget::LINUX]);
    this->addTab("Lakka",   osTabs[(int)OsTarget::LAKKA]);
    this->addTab("Settings", new SettingsTab());

    this->addSeparator();

    this->addTab("About", new AboutTab());
}

MainFrame::~MainFrame()
{
}

OsConfigTab* MainFrame::getOsTab(OsTarget target)
{
    int idx = (int)target;
    if (idx >= 0 && idx < (int)OsTarget::COUNT)
        return osTabs[idx];
    return nullptr;
}
