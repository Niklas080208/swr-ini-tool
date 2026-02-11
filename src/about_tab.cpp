/*
    SWR INI Tool - Switchroot INI Configuration Editor
    Copyright (C) 2026 Switchroot
*/

#include "about_tab.h"
#include "logo.h"

AboutTab::AboutTab()
{
    // Logo
    this->addView(new Logo(LogoStyle::ABOUT));

    // Subtitle
    brls::Label *subTitle = new brls::Label(
        brls::LabelStyle::REGULAR,
        "Switchroot INI Configuration Editor\n"
        "Edit your Linux, Android and Lakka OC settings without a PC!",
        true
    );
    subTitle->setHorizontalAlign(NVG_ALIGN_CENTER);
    this->addView(subTitle);

    // Copyright
    brls::Label *copyright = new brls::Label(
        brls::LabelStyle::DESCRIPTION,
        "Licensed under GPL-3.0\n"
        "Powered by Borealis UI framework\n"
        "Based on the work of Switchroot\n"
        "\u00A9 2026 NiklasCFW",
        true
    );
    copyright->setHorizontalAlign(NVG_ALIGN_CENTER);
    this->addView(copyright);

    // Links
    this->addView(new brls::Header("Links and Resources"));
    brls::Label *links = new brls::Label(
        brls::LabelStyle::SMALL,
        "\uE016  NiklasCFW Docs for setup guides and documentation\n"
        "\uE016  NiklasCFW's Discord server for support and community\n"
        "\uE016  Source code available on the OmniNX GitHub",
        true
    );
    this->addView(links);

}
