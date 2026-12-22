#include "application.h"

namespace nts
{

	Application::Application(std::int32_t width, std::int32_t height, const std::wstring& title)
		: m_Window(width, height, title)
	{
	}

	int Application::Run()
	{
		MSG msg = {};

		while (GetMessageW(&msg, nullptr, 0, 0))
		{
			TranslateMessage(&msg);
			DispatchMessageW(&msg);
		}

		return 0;
	}

	Window::Window(std::int32_t width, std::int32_t height, const std::wstring& title)
		: m_Handle(nullptr), m_Width(width), m_Height(height), m_Title(title)
	{
		HINSTANCE instance = reinterpret_cast<HINSTANCE>(GetModuleHandleW(nullptr));

		// #TODO(kumor): make this check more robust
		if (s_m_Class.cbSize == 0)
		{
			s_m_Class.cbSize = sizeof(WNDCLASSEXW);
			s_m_Class.hInstance = instance;
			s_m_Class.lpfnWndProc = s_Procedure;
			s_m_Class.lpszClassName = s_m_ClassName;
			s_m_Class.hIcon = LoadIconW(instance, reinterpret_cast<LPCWSTR>(MAKEINTRESOURCEW(IDI_ICON1)));
			s_m_Class.hIconSm = LoadIconW(instance, reinterpret_cast<LPCWSTR>(MAKEINTRESOURCEW(IDI_ICON1)));
			s_m_Class.lpszMenuName = static_cast<LPCWSTR>(MAKEINTRESOURCEW(IDR_MENU1));

			RegisterClassExW(&Window::s_m_Class);
		}

		m_Handle = CreateWindowExW(
			0,
			s_m_ClassName,
			title.c_str(),
			WS_OVERLAPPEDWINDOW,
			CW_USEDEFAULT,
			CW_USEDEFAULT,
			width,
			height,
			nullptr,
			nullptr,
			instance,
			0
		);

		ShowWindow(m_Handle, SW_SHOW);
	}

	const wchar_t* Window::s_m_ClassName = L"Notepad Window";
	WNDCLASSEXW Window::s_m_Class = { 0 };

	LRESULT Window::s_Procedure(HWND handle, UINT msg, WPARAM wp, LPARAM lp)
	{
		switch (msg)
		{
			case WM_DESTROY:
			{
				PostQuitMessage(0);
				return 0;
			}

			case WM_CLOSE:
			{
				DestroyWindow(handle);
			} break;
		}

		return DefWindowProcW(handle, msg, wp, lp);
	}

}