#include "Application.h"

#ifdef _WIN32
    #include <windows.h>
    #include <commctrl.h>
    
    #pragma comment(lib, "user32.lib")
    #pragma comment(lib, "shell32.lib")
    #pragma comment(lib, "advapi32.lib")
    #pragma comment(lib, "comctl32.lib")
    
    namespace {
    
    /// Keeps a second run from adding a second tray icon and a second hotkey binding.
    bool isAnotherInstanceRunning() {
        static HANDLE instanceMutex = CreateMutexW(nullptr, TRUE, L"ThemeSwitch.SingleInstance");
        return instanceMutex == nullptr || GetLastError() == ERROR_ALREADY_EXISTS;
    }
    
    }
    
    int WINAPI WinMain(HINSTANCE hInstance, HINSTANCE hPrevInstance, LPSTR lpCmdLine, int nCmdShow) {
        if (isAnotherInstanceRunning()) {
            return 0;
        }
        
        INITCOMMONCONTROLSEX icc;
        icc.dwSize = sizeof(icc);
        icc.dwICC = ICC_WIN95_CLASSES;
        InitCommonControlsEx(&icc);
        
        Application app;
        return app.run();
    }
#else
    #include <QApplication>
    #include <QLockFile>
    #include <QStandardPaths>
    #include <QDir>
    
    /// Held for the whole run so a second launch exits instead of adding a tray icon and hotkey.
    class SingleInstanceGuard {
    private:
        QLockFile lock;
        
    public:
        SingleInstanceGuard()
            : lock(QStandardPaths::writableLocation(QStandardPaths::RuntimeLocation) + "/themeswitch.lock") {
            lock.setStaleLockTime(0);
        }
        
        bool isAcquired() {
            return lock.tryLock(100);
        }
    };
    
    int main(int argc, char *argv[]) {
        SingleInstanceGuard instanceGuard;
        if (!instanceGuard.isAcquired()) {
            return 0;
        }
        
        QApplication qtApp(argc, argv);
        qtApp.setApplicationName("ThemeSwitch");
        qtApp.setQuitOnLastWindowClosed(false);
        
        Application app;
        
        return qtApp.exec();
    }
#endif
