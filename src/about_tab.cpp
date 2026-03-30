/*
    SWR INI Tool - Switchroot INI Configuration Editor
    Copyright (C) 2026 Switchroot
*/

#include "about_tab.h"
#include "i18n.h"
#include "logo.h"

AboutTab::AboutTab()
{
    // Logo
    this->addView(new Logo());

    // Subtitle
    brls::Label *subTitle = new brls::Label(
        brls::LabelStyle::REGULAR,
        I18n::aboutSubtitle(),
        true
    );
    subTitle->setHorizontalAlign(NVG_ALIGN_CENTER);
    this->addView(subTitle);

    // Copyright
    brls::Label *copyright = new brls::Label(
        brls::LabelStyle::DESCRIPTION,
        I18n::aboutCopyright(),
        true
    );
    copyright->setHorizontalAlign(NVG_ALIGN_CENTER);
    this->addView(copyright);

    // Links
    this->addView(new brls::Header(I18n::headerLinksAndResources()));
    brls::Label *links = new brls::Label(
        brls::LabelStyle::SMALL,
        I18n::aboutLinks(),
        true
    );
    this->addView(links);

}
