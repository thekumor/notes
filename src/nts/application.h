#pragma once

// STL
#include <cstdint>
#include <string>

// WinAPI
#include <windows.h>

// Notes
#include <nts/resource.h>

namespace nts
{

	class Window
	{
	public:
		Window(std::int32_t width, std::int32_t height, const std::wstring& title);
		Window() = default;

		static LRESULT s_Procedure(HWND, UINT, WPARAM, LPARAM);

	private:
		static WNDCLASSEXW s_m_Class;
		static const wchar_t* s_m_ClassName;

		HWND m_Handle;
		std::int32_t m_Width, m_Height;
		std::wstring m_Title;
	};

	class Application
	{
	public:
		Application(std::int32_t width, std::int32_t height, const std::wstring& title);
		Application() = default;

		int Run();

	private:
		Window m_Window;
	};

}