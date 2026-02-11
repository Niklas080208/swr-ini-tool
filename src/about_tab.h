/*
    SWR INI Tool - Switchroot INI Configuration Editor
    Copyright (C) 2026 Switchroot
*/

#pragma once

#include <borealis.hpp>

class AboutTab : public brls::List
{
public:
    AboutTab();

    // Prevent focus from entering the tab content
    // so the user doesn't get stuck (no focusable children)
    brls::View* getDefaultFocus() override { return nullptr; }
};
