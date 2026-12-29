#include "application.h"

namespace nts
{

	Application::Application(std::int32_t width, std::int32_t height, const std::string& title)
		: m_Window(width, height, title)
	{
	}

	int Application::Run()
	{
		MSG msg = {};

		while (GetMessageA(&msg, nullptr, 0, 0))
		{
			TranslateMessage(&msg);
			DispatchMessageA(&msg);
		}

		return 0;
	}

	Window::Window(std::int32_t width, std::int32_t height, const std::string& title)
		: m_Handle(nullptr), m_Width(width), m_Height(height), m_Title(title)
	{
		HINSTANCE instance = reinterpret_cast<HINSTANCE>(GetModuleHandleA(nullptr));

		// #TODO(kumor): make this check more robust
		if (s_m_Class.cbSize == 0)
		{
			s_m_Class.cbSize = sizeof(WNDCLASSEXA);
			s_m_Class.hInstance = instance;
			s_m_Class.lpfnWndProc = s_Procedure;
			s_m_Class.lpszClassName = s_m_ClassName;
			// Are those casts even needed?
			s_m_Class.hIcon = LoadIconA(instance, reinterpret_cast<LPCSTR>(MAKEINTRESOURCEA(IDI_ICON1)));
			s_m_Class.hIconSm = LoadIconA(instance, reinterpret_cast<LPCSTR>(MAKEINTRESOURCEA(IDI_ICON1)));
			s_m_Class.lpszMenuName = static_cast<LPCSTR>(MAKEINTRESOURCEA(IDR_MENU1));

			RegisterClassExA(&s_m_Class);
		}

		m_Handle = CreateWindowExA(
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

		m_Font = CreateFontA(
			24,
			0,
			0,
			0,
			FW_NORMAL,
			FALSE,
			FALSE,
			FALSE,
			DEFAULT_CHARSET,
			OUT_TT_PRECIS,
			CLIP_CHARACTER_PRECIS,
			ANTIALIASED_QUALITY,
			FF_DONTCARE,
			"Consolas"
		);

		m_EditBox = CreateWindowExA(
			0,
			"EDIT",
			"",
			WS_CHILD | WS_VISIBLE | WS_VSCROLL | ES_LEFT | ES_MULTILINE | ES_AUTOVSCROLL,
			0,
			0,
			width,
			height,
			m_Handle,
			nullptr,
			instance,
			0
		);
		SendMessageA(m_EditBox, WM_SETFONT, reinterpret_cast<WPARAM>(m_Font), 0);

		ShowWindow(m_EditBox, SW_SHOW);
		UpdateWindow(m_EditBox);
		ShowWindow(m_Handle, SW_SHOW);

		SetWindowLongPtrA(m_Handle, GWLP_USERDATA, reinterpret_cast<LONG_PTR>(this));
	}

	LPCSTR Window::s_m_ClassName = "Notepad Window";
	WNDCLASSEXA Window::s_m_Class = { 0 };

	void GetWindowSize(HWND handle, DWORD& oWidth, DWORD& oHeight)
	{
		RECT rc;
		GetClientRect(handle, &rc);
		oWidth = rc.right - rc.left;
		oHeight = rc.bottom - rc.top;
	}

	ColorWindow::ColorWindow(std::int32_t width, std::int32_t height, const std::string& title)
		: m_Width(width), m_Height(height), m_Title(title)
	{
		HINSTANCE instance = reinterpret_cast<HINSTANCE>(GetModuleHandleA(nullptr));

		// #TODO(kumor): make this check more robust
		if (s_m_Class.cbSize == 0)
		{
			s_m_Class.cbSize = sizeof(WNDCLASSEXA);
			s_m_Class.hInstance = instance;
			s_m_Class.lpfnWndProc = s_Procedure;
			s_m_Class.lpszClassName = s_m_ClassName;
			// Are those casts even needed?
			s_m_Class.hIcon = LoadIconA(instance, reinterpret_cast<LPCSTR>(MAKEINTRESOURCEA(IDI_ICON1)));
			s_m_Class.hIconSm = LoadIconA(instance, reinterpret_cast<LPCSTR>(MAKEINTRESOURCEA(IDI_ICON1)));
			s_m_Class.lpszMenuName = static_cast<LPCSTR>(MAKEINTRESOURCEA(IDR_MENU1));

			RegisterClassExA(&s_m_Class);
		}

		m_Handle = CreateWindowExA(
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

		SetWindowLongPtrA(m_Handle, GWLP_USERDATA, reinterpret_cast<LONG_PTR>(this));
	}

	LPCSTR ColorWindow::s_m_ClassName = "Color Window";
	WNDCLASSEXA ColorWindow::s_m_Class = { 0 };

	LRESULT ColorWindow::s_Procedure(HWND handle, UINT msg, WPARAM wp, LPARAM lp)
	{
		switch (msg)
		{
			case WM_CLOSE:
			{
				DestroyWindow(handle);
			} break;
		}

		return DefWindowProcA(handle, msg, wp, lp);
	}

	LRESULT Window::s_Procedure(HWND handle, UINT msg, WPARAM wp, LPARAM lp)
	{
		Window* wnd = reinterpret_cast<Window*>(GetWindowLongPtrA(handle, GWLP_USERDATA));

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

			case WM_COMMAND:
			{
				switch (wp)
				{
					case ID_EDIT_CLEAR:
					case ID_FILE_NEW:
					{
						// This CAN possibly bug
						SetWindowTextA(wnd->m_EditBox, "");
					} break;

					case ID_FILE_QUIT:
					{
						DestroyWindow(handle);
					} break;

					case ID_COLORS_TEXT:
					{
						ColorWindow colWnd(320, 100, "Colors");
					} break;
				}
			} break;

			case WM_SIZE:
			{
				if (wnd)
				{
					DWORD width = HIWORD(lp);
					DWORD height = LOWORD(lp);

					GetWindowSize(handle, width, height);

					SetWindowPos(wnd->m_EditBox, nullptr, 0, 0, width, height, SWP_NOMOVE | SWP_NOZORDER);
				}
			} break;
		}

		return DefWindowProcA(handle, msg, wp, lp);
	}

}