#include "LinuxThemeController.h"
#include <cstdio>
#include <cstdlib>
#include <memory>
#include <sstream>
#include <string>
#include <vector>

namespace {

/// Closes a pipe opened with `popen`.
struct PipeCloser {
    void operator()(FILE* stream) const { pclose(stream); }
};

/// Runs a shell command and returns everything it wrote to stdout.
std::string readCommandOutput(const std::string& command) {
    std::string result;
    std::unique_ptr<FILE, PipeCloser> pipe(popen(command.c_str(), "r"));
    if (!pipe) return result;

    char buffer[256];
    while (fgets(buffer, sizeof(buffer), pipe.get()) != nullptr) {
        result += buffer;
    }
    return result;
}

/// Wraps a colour scheme name for the shell, refusing names it cannot quote safely.
std::string shellQuote(const std::string& value) {
    if (value.find('\'') != std::string::npos) return "";
    return "'" + value + "'";
}

/// Lists every color scheme `plasma-apply-colorscheme` knows about, one per line.
std::string installedColorSchemeNames() {
    return readCommandOutput("plasma-apply-colorscheme --list-schemes 2>/dev/null");
}

std::vector<std::string> splitLines(const std::string& text) {
    std::vector<std::string> lines;
    std::istringstream stream(text);
    std::string line;
    while (std::getline(stream, line)) {
        lines.push_back(line);
    }
    return lines;
}

std::string trim(const std::string& value) {
    const auto first = value.find_first_not_of(" \t*");
    if (first == std::string::npos) return "";
    const auto last = value.find_last_not_of(" \t");
    return value.substr(first, last - first + 1);
}

std::string nameWithoutCurrentMarker(const std::string& line) {
    const std::string marker = "(current color scheme)";
    std::string name = trim(line);
    const auto markerAt = name.find(marker);
    if (markerAt != std::string::npos) {
        name = trim(name.substr(0, markerAt));
    }
    return name;
}

}

std::vector<std::string> availableColorSchemes() {
    std::vector<std::string> schemes;
    for (const std::string& line : splitLines(installedColorSchemeNames())) {
        const std::string name = nameWithoutCurrentMarker(line);
        if (!name.empty()) {
            schemes.push_back(name);
        }
    }
    return schemes;
}

std::string colorSchemeOrBreeze(const std::string& scheme, bool lightMode) {
    if (!scheme.empty()) return scheme;
    return lightMode ? "BreezeLight" : "BreezeDark";
}

LinuxThemeController::LinuxThemeController(const std::string& lightScheme, const std::string& darkScheme)
    : lightColorScheme(colorSchemeOrBreeze(lightScheme, true)),
      darkColorScheme(colorSchemeOrBreeze(darkScheme, false)),
      cachedLightMode(false),
      cacheValid(false) {
    detectCurrentTheme();
}

std::string LinuxThemeController::getLightColorScheme() const {
    return lightColorScheme;
}

std::string LinuxThemeController::getDarkColorScheme() const {
    return darkColorScheme;
}

void LinuxThemeController::setColorSchemes(const std::string& lightScheme, const std::string& darkScheme) {
    lightColorScheme = colorSchemeOrBreeze(lightScheme, true);
    darkColorScheme = colorSchemeOrBreeze(darkScheme, false);
    cacheValid = false;
    detectCurrentTheme();
}

bool LinuxThemeController::detectCurrentTheme() const {
    const std::string current = currentColorScheme();
    cachedLightMode = !current.empty() && !lightColorScheme.empty() && current == lightColorScheme;
    cacheValid = true;
    return cachedLightMode;
}

std::string LinuxThemeController::currentColorScheme() const {
    for (const std::string& line : splitLines(installedColorSchemeNames())) {
        if (line.find("(current") != std::string::npos) {
            return nameWithoutCurrentMarker(line);
        }
    }
    return "";
}

bool LinuxThemeController::isLightMode() const {
    if (!cacheValid) {
        detectCurrentTheme();
    }
    return cachedLightMode;
}

bool LinuxThemeController::applyColorScheme(const std::string& scheme) const {
    const std::string quoted = shellQuote(scheme);
    if (quoted.empty()) return false;

    const std::string command = "plasma-apply-colorscheme " + quoted + " >/dev/null 2>&1";
    return std::system(command.c_str()) == 0;
}

void LinuxThemeController::setTheme(bool lightMode) {
    const std::string& scheme = lightMode ? lightColorScheme : darkColorScheme;
    if (scheme.empty()) return;

    if (!applyColorScheme(scheme)) {
        std::fprintf(stderr, "ThemeSwitch: could not apply color scheme '%s'\n", scheme.c_str());
        return;
    }

    cachedLightMode = lightMode;
    cacheValid = true;
}

void LinuxThemeController::toggle() {
    setTheme(!isLightMode());
}
