// WinAPI
#define WIN32_LEAN_AND_MEAN
#include <windows.h>

// Notes
#include <nts/application.h>

int WinMain(HINSTANCE instance, HINSTANCE prevInstance, LPSTR cmdLine, int cmdShow)
{
    // MessageBoxW(nullptr, L"Hello there", L"Test", MB_ICONQUESTION);

    nts::Application app(640, 480, L"Notes");
    return app.Run();
}