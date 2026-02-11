/*
    SWR INI Tool - Switchroot INI Configuration Editor
    Copyright (C) 2026 Switchroot
*/

#pragma once

#include <borealis.hpp>
#include "app_config.h"

class SettingsTab : public brls::List
{
public:
    SettingsTab();

private:
    void addPathItem(OsTarget target);
};
