#ifndef LINUXTHEMECONTROLLER_H
#define LINUXTHEMECONTROLLER_H

#include "../../common/IThemeController.h"
#include <string>
#include <vector>

/// Every color scheme `plasma-apply-colorscheme` can install.
std::vector<std::string> availableColorSchemes();

/// The scheme a side flips to while settings name none for it: Breeze's own light or dark.
std::string colorSchemeOrBreeze(const std::string& scheme, bool lightMode);

class LinuxThemeController : public IThemeController {
private:
    std::string lightColorScheme;
    std::string darkColorScheme;
    mutable bool cachedLightMode;
    mutable bool cacheValid;
    
    bool detectCurrentTheme() const;
    bool applyColorScheme(const std::string& scheme) const;
    
public:
    LinuxThemeController(const std::string& lightScheme, const std::string& darkScheme);
    ~LinuxThemeController() override = default;
    
    std::string getLightColorScheme() const;
    std::string getDarkColorScheme() const;
    void setColorSchemes(const std::string& lightScheme, const std::string& darkScheme);
    
    std::string currentColorScheme() const;
    
    bool isLightMode() const override;
    void setTheme(bool lightMode) override;
    void toggle() override;
};

#endif
