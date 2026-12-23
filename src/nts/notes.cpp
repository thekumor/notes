// WinAPI
#define WIN32_LEAN_AND_MEAN
#include <windows.h>

// Notes
#include <nts/application.h>

// #TODO(kumor): check if __stdcall is needed :D
int WINAPI WinMain(HINSTANCE instance, HINSTANCE prevInstance, LPSTR cmdLine, int cmdShow)
{
    nts::Application app(640, 480, "Notes");
    return app.Run();
}