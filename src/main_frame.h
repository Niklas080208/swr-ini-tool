/*
    SWR INI Tool - Switchroot INI Configuration Editor
    Copyright (C) 2026 Switchroot
*/

#pragma once

#include <borealis.hpp>
#include "app_config.h"

class OsConfigTab;

class MainFrame : public brls::TabFrame
{
public:
    MainFrame();
    ~MainFrame();

    // Access OS config tabs so they can be reloaded from other tabs
    static OsConfigTab* getOsTab(OsTarget target);

private:
    static OsConfigTab* osTabs[(int)OsTarget::COUNT];
};
