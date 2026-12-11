#include "SettingsDialog.h"
#include "LinuxSettings.h"
#include "LinuxThemeController.h"
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QCheckBox>
#include <QComboBox>
#include <QPushButton>
#include <QLabel>
#include <QGroupBox>
#include <QFormLayout>

SettingsDialog::SettingsDialog(LinuxSettings* s, QWidget* parent) 
    : QDialog(parent), settings(s) {
    
    setWindowTitle("ThemeSwitch Settings");
    setFixedSize(380, 320);
    
    setupUI();
    loadSettings();
}

void SettingsDialog::setupUI() {
    auto* mainLayout = new QVBoxLayout(this);
    
    auto* settingsGroup = new QGroupBox("Settings", this);
    auto* settingsLayout = new QVBoxLayout(settingsGroup);
    
    startWithSystemCheck = new QCheckBox("Start with system", this);
    changeIconCheck = new QCheckBox("Change tray icon with theme", this);
    
    settingsLayout->addWidget(startWithSystemCheck);
    settingsLayout->addWidget(changeIconCheck);
    
    auto* schemeGroup = new QGroupBox("Color schemes", this);
    auto* schemeLayout = new QFormLayout(schemeGroup);
    
    lightSchemeCombo = new QComboBox(this);
    darkSchemeCombo = new QComboBox(this);
    
    schemeLayout->addRow("Light:", lightSchemeCombo);
    schemeLayout->addRow("Dark:", darkSchemeCombo);
    
    auto* hotkeyGroup = new QGroupBox("Hotkey", this);
    auto* hotkeyLayout = new QVBoxLayout(hotkeyGroup);
    
    HotkeyConfig config = settings->getHotkey();
    QString hotkeyText = "Current: ";
    if (config.useSuper) hotkeyText += "Super+";
    if (config.useShift) hotkeyText += "Shift+";
    if (config.useCtrl) hotkeyText += "Ctrl+";
    if (config.useAlt) hotkeyText += "Alt+";
    hotkeyText += config.key;
    
    hotkeyLabel = new QLabel(hotkeyText, this);
    hotkeyLayout->addWidget(hotkeyLabel);
    
    auto* infoLabel = new QLabel("Click the tray icon to toggle theme", this);
    infoLabel->setStyleSheet("QLabel { color: gray; }");
    
    auto* buttonLayout = new QHBoxLayout();
    buttonLayout->addStretch();
    
    okButton = new QPushButton("OK", this);
    cancelButton = new QPushButton("Cancel", this);
    
    buttonLayout->addWidget(okButton);
    buttonLayout->addWidget(cancelButton);
    
    mainLayout->addWidget(settingsGroup);
    mainLayout->addWidget(schemeGroup);
    mainLayout->addWidget(hotkeyGroup);
    mainLayout->addWidget(infoLabel);
    mainLayout->addStretch();
    mainLayout->addLayout(buttonLayout);
    
    connect(okButton, &QPushButton::clicked, [this]() { onOkClicked(); });
    connect(cancelButton, &QPushButton::clicked, [this]() { onCancelClicked(); });
}

void SettingsDialog::loadSettings() {
    startWithSystemCheck->setChecked(settings->getStartWithSystem());
    changeIconCheck->setChecked(settings->getChangeIconWithTheme());
    
    for (const std::string& scheme : availableColorSchemes()) {
        const QString name = QString::fromStdString(scheme);
        lightSchemeCombo->addItem(name);
        darkSchemeCombo->addItem(name);
    }
    
    const auto selectScheme = [](QComboBox* combo, const std::string& scheme) {
        const int index = combo->findText(QString::fromStdString(scheme));
        if (index >= 0) {
            combo->setCurrentIndex(index);
        }
    };
    
    selectScheme(lightSchemeCombo, colorSchemeOrBreeze(settings->getLightColorScheme(), true));
    selectScheme(darkSchemeCombo, colorSchemeOrBreeze(settings->getDarkColorScheme(), false));
}

void SettingsDialog::onOkClicked() {
    settings->setStartWithSystem(startWithSystemCheck->isChecked());
    settings->setChangeIconWithTheme(changeIconCheck->isChecked());
    if (lightSchemeCombo->count() > 0) {
        settings->setLightColorScheme(lightSchemeCombo->currentText().toStdString());
    }
    if (darkSchemeCombo->count() > 0) {
        settings->setDarkColorScheme(darkSchemeCombo->currentText().toStdString());
    }
    settings->save();
    
    accept();
}

void SettingsDialog::onCancelClicked() {
    reject();
}
