#ifndef LINUXSETTINGS_H
#define LINUXSETTINGS_H

#include "../../common/ISettings.h"
#include <string>

class LinuxSettings : public ISettings {
private:
    bool startWithSystem;
    bool changeIconWithTheme;
    std::string lightColorScheme;
    std::string darkColorScheme;
    HotkeyConfig hotkeyConfig;
    
    std::string getConfigPath() const;
    std::string getAutostartPath() const;
    std::string getExecutablePath() const;
    
public:
    LinuxSettings();
    ~LinuxSettings() override = default;
    
    bool getStartWithSystem() const override;
    void setStartWithSystem(bool enable) override;
    
    bool getChangeIconWithTheme() const override;
    void setChangeIconWithTheme(bool enable) override;
    
    std::string getLightColorScheme() const override;
    void setLightColorScheme(const std::string& scheme) override;
    std::string getDarkColorScheme() const override;
    void setDarkColorScheme(const std::string& scheme) override;
    
    HotkeyConfig getHotkey() const override;
    void setHotkey(const HotkeyConfig& config) override;
    
    void save() override;
    void load() override;
};

#endif