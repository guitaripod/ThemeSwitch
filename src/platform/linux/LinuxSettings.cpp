#include "LinuxSettings.h"
#include <fstream>
#include <filesystem>
#include <cstdlib>
#include <QJsonDocument>
#include <QJsonObject>
#include <QFile>
#include <QString>

namespace fs = std::filesystem;

LinuxSettings::LinuxSettings()
    : startWithSystem(false), changeIconWithTheme(true), lightColorScheme("BreezeLight"), darkColorScheme("") {
    load();
}

std::string LinuxSettings::getConfigPath() const {
    const char* home = std::getenv("HOME");
    if (!home) return "";
    
    std::string configDir = std::string(home) + "/.config/ThemeSwitch";
    fs::create_directories(configDir);
    
    return configDir + "/settings.json";
}

std::string LinuxSettings::getAutostartPath() const {
    const char* home = std::getenv("HOME");
    if (!home) return "";
    
    std::string autostartDir = std::string(home) + "/.config/autostart";
    fs::create_directories(autostartDir);
    
    return autostartDir + "/themeswitch.desktop";
}

std::string LinuxSettings::getExecutablePath() const {
    std::error_code error;
    const fs::path executable = fs::read_symlink("/proc/self/exe", error);
    if (!error && !executable.empty()) {
        return executable.string();
    }
    return (fs::current_path() / "ThemeSwitch").string();
}

bool LinuxSettings::getStartWithSystem() const {
    return startWithSystem;
}

void LinuxSettings::setStartWithSystem(bool enable) {
    startWithSystem = enable;
    
    std::string desktopFile = getAutostartPath();
    
    if (enable) {
        std::ofstream file(desktopFile);
        if (file.is_open()) {
            file << "[Desktop Entry]\n"
                 << "Type=Application\n"
                 << "Name=ThemeSwitch\n"
                 << "Comment=Toggle dark/light theme\n"
                 << "Exec=\"" << getExecutablePath() << "\"\n"
                 << "Hidden=false\n"
                 << "NoDisplay=false\n"
                 << "X-GNOME-Autostart-enabled=true\n";
            file.close();
        }
    } else {
        fs::remove(desktopFile);
    }
}

bool LinuxSettings::getChangeIconWithTheme() const {
    return changeIconWithTheme;
}

void LinuxSettings::setChangeIconWithTheme(bool enable) {
    changeIconWithTheme = enable;
}

std::string LinuxSettings::getLightColorScheme() const {
    return lightColorScheme;
}

void LinuxSettings::setLightColorScheme(const std::string& scheme) {
    lightColorScheme = scheme;
}

std::string LinuxSettings::getDarkColorScheme() const {
    return darkColorScheme;
}

void LinuxSettings::setDarkColorScheme(const std::string& scheme) {
    darkColorScheme = scheme;
}

HotkeyConfig LinuxSettings::getHotkey() const {
    return hotkeyConfig;
}
void LinuxSettings::setHotkey(const HotkeyConfig& config) {
    hotkeyConfig = config;
}

void LinuxSettings::save() {
    QJsonObject json;
    json["startWithSystem"] = startWithSystem;
    json["changeIconWithTheme"] = changeIconWithTheme;
    json["lightColorScheme"] = QString::fromStdString(lightColorScheme);
    json["darkColorScheme"] = QString::fromStdString(darkColorScheme);
    
    QJsonObject hotkey;
    hotkey["useSuper"] = hotkeyConfig.useSuper;
    hotkey["useShift"] = hotkeyConfig.useShift;
    hotkey["useCtrl"] = hotkeyConfig.useCtrl;
    hotkey["useAlt"] = hotkeyConfig.useAlt;
    hotkey["key"] = QString(QChar(hotkeyConfig.key));
    json["hotkey"] = hotkey;
    
    QJsonDocument doc(json);
    
    QFile file(QString::fromStdString(getConfigPath()));
    if (file.open(QIODevice::WriteOnly)) {
        file.write(doc.toJson());
        file.close();
    }
}

void LinuxSettings::load() {
    QFile file(QString::fromStdString(getConfigPath()));
    if (!file.open(QIODevice::ReadOnly)) {
        return;
    }
    
    QByteArray data = file.readAll();
    file.close();
    
    QJsonDocument doc = QJsonDocument::fromJson(data);
    if (doc.isNull()) return;
    
    QJsonObject json = doc.object();
    startWithSystem = json["startWithSystem"].toBool(false);
    changeIconWithTheme = json["changeIconWithTheme"].toBool(true);
    lightColorScheme = json["lightColorScheme"].toString(QString::fromStdString(lightColorScheme)).toStdString();
    darkColorScheme = json["darkColorScheme"].toString(QString::fromStdString(darkColorScheme)).toStdString();
    
    if (json.contains("hotkey")) {
        QJsonObject hotkey = json["hotkey"].toObject();
        hotkeyConfig.useSuper = hotkey["useSuper"].toBool(true);
        hotkeyConfig.useShift = hotkey["useShift"].toBool(true);
        hotkeyConfig.useCtrl = hotkey["useCtrl"].toBool(false);
        hotkeyConfig.useAlt = hotkey["useAlt"].toBool(false);
        
        QString keyStr = hotkey["key"].toString("D");
        if (!keyStr.isEmpty()) {
            hotkeyConfig.key = keyStr[0].toLatin1();
        }
    }
}