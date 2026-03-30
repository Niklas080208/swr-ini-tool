/*
    SWR INI Tool - Switchroot INI Configuration Editor
    Copyright (C) 2026 Switchroot
*/

#pragma once

#include <borealis.hpp>

#define APP_ASSET(p) APP_RESOURCES p

#define LOGO_FONT_NAME "logo"
#define LOGO_FONT_PATH APP_ASSET("fira/FiraSans-Medium-rnx.ttf")

#define LOGO_ABOUT_FONT_SIZE 55
#define LOGO_OFFSET 2

class Logo : public brls::View
{
protected:
    brls::Label* logoLabel = nullptr;
    void layout(NVGcontext* vg, brls::Style* style, brls::FontStash* stash);
    void draw(NVGcontext* vg, int x, int y, unsigned width, unsigned height, brls::Style* style, brls::FrameContext* ctx) override;

public:
    Logo();
    virtual ~Logo();
};
