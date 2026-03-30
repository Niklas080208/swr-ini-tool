/*
    SWR INI Tool - Switchroot INI Configuration Editor
    Copyright (C) 2026 Switchroot
*/

#include "file_browser.h"
#include "i18n.h"

#include <dirent.h>
#include <sys/stat.h>
#include <algorithm>
#include <cstring>

#ifdef __SWITCH__
#define BROWSE_DIR "sdmc:/bootloader/ini/"
#else
#define BROWSE_DIR "./"
#endif

FileBrowser::FileBrowser(const std::string& startDir, FileSelectedCallback callback)
    : brls::AppletFrame(true, true), list(nullptr), callback(callback)
{
    // Always show the fixed directory
    navigate(BROWSE_DIR);
}

std::vector<FileBrowser::DirEntry> FileBrowser::listDirectory(const std::string& dir)
{
    std::vector<DirEntry> entries;

    DIR* dp = opendir(dir.c_str());
    if (!dp)
        return entries;

    struct dirent* ep;
    while ((ep = readdir(dp)) != nullptr)
    {
        std::string name = ep->d_name;

        // Skip . and ..
        if (name == "." || name == "..")
            continue;

        DirEntry entry;
        entry.name = name;

        // Check if directory
        std::string fullPath = dir;
        if (fullPath.back() != '/')
            fullPath += '/';
        fullPath += name;

        struct stat st;
        if (stat(fullPath.c_str(), &st) == 0)
            entry.isDir = S_ISDIR(st.st_mode);
        else
            entry.isDir = (ep->d_type == DT_DIR);

        // Only show .ini files (no directories)
        if (!entry.isDir && name.size() >= 4)
        {
            std::string ext = name.substr(name.size() - 4);
            std::transform(ext.begin(), ext.end(), ext.begin(), ::tolower);
            if (ext == ".ini")
                entries.push_back(entry);
        }
    }

    closedir(dp);

    // Sort alphabetically
    std::sort(entries.begin(), entries.end(), [](const DirEntry& a, const DirEntry& b) {
        return a.name < b.name;
    });

    return entries;
}

void FileBrowser::navigate(const std::string& dir)
{
    this->currentDir = dir;
    this->setTitle(std::string(I18n::fileBrowserTitlePrefix()) + dir);

    // Create a fresh list (setContentView frees the old one)
    this->list = new brls::List();
    this->setContentView(this->list);

    // List .ini files
    auto entries = listDirectory(dir);

    if (entries.empty())
    {
        brls::ListItem* emptyItem = new brls::ListItem(I18n::fileBrowserNoIni(dir));
        this->list->addView(emptyItem);
        return;
    }

    for (const auto& entry : entries)
    {
        std::string fullPath = dir;
        if (fullPath.back() != '/')
            fullPath += '/';
        fullPath += entry.name;

        brls::ListItem* item = new brls::ListItem("\uE873  " + entry.name);
        std::string pathCopy = fullPath;
        item->getClickEvent()->subscribe([this, pathCopy](brls::View* view) {
            this->selectFile(pathCopy);
        });
        this->list->addView(item);
    }
}

void FileBrowser::selectFile(const std::string& path)
{
    if (this->callback)
        this->callback(path);

    brls::Application::popView();
}
