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
		Window(std::int32_t width, std::int32_t height, const std::string& title);
		Window() = default;

		static LRESULT s_Procedure(HWND, UINT, WPARAM, LPARAM);

	private:
		static WNDCLASSEXA s_m_Class;
		static LPCSTR s_m_ClassName;

		HFONT m_Font;
		HWND m_Handle, m_EditBox;
		std::int32_t m_Width, m_Height;
		std::string m_Title;
	};

	class ColorWindow
	{
	public:
		ColorWindow(std::int32_t width, std::int32_t height, const std::string& title);
		ColorWindow() = default;

		static LRESULT s_Procedure(HWND, UINT, WPARAM, LPARAM);

	private:
		static WNDCLASSEXA s_m_Class;
		static LPCSTR s_m_ClassName;

		HWND m_Handle;
		std::int32_t m_Width, m_Height;
		std::string m_Title;
	};

	class Application
	{
	public:
		Application(std::int32_t width, std::int32_t height, const std::string& title);
		Application() = default;

		int Run();

	private:
		Window m_Window;
	};

}