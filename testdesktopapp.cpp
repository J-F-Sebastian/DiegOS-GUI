/*
 * DiegOS Operating System source code
 *
 * Copyright (C) 2012 - 2024 Diego Gallizioli
 *
 * This program is free software: you can redistribute it and/or modify
 * it under the terms of the GNU General Public License as published by
 * the Free Software Foundation, either version 3 of the License, or
 * (at your option) any later version.
 *
 * This program is distributed in the hope that it will be useful,
 * but WITHOUT ANY WARRANTY; without even the implied warranty of
 * MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
 * GNU General Public License for more details.
 *
 * You should have received a copy of the GNU General Public License
 * along with this program.  If not, see <http://www.gnu.org/licenses/>.
 */

#include "config.h"
#include "desktopapp.h"

#if GFXSYSNUM == SDL
int main(int argc, char *argv[])
{
	DesktopApp myApp;
	Rectangle win(10, 10, 700, 400);

	myApp.createWindow(win, "My Window");
	win.width(500);
	win.move(25, 45);
	myApp.createWindow(win, "My other Window");
	win.width(400);
	win.height(200);
	win.move(150, 125);
	myApp.createWindow(win, "Next");
	myApp.run();
}
#elif GFXSYSNUM == WIN

#include <windows.h>
#include <gdiplus.h>

HWND m_hwnd;

static LRESULT CALLBACK wndProc(HWND hwnd, UINT message, WPARAM wParam, LPARAM lParam)
{
	switch (message)
	{
	case WM_DESTROY:
		PostQuitMessage(0); // Exit message loop
		return 0;
	case WM_PAINT:
		return 0;
	case WM_KEYDOWN:
		switch (wParam)
		{
		case VK_ESCAPE:
			PostQuitMessage(0);
			return 0;
		case '1': // 1
			return 0;
		case '2': // 2
			return 0;
		case '3': // 3
			return 0;
		case '4': // 4
			return 0;
		case VK_RIGHT:
			break;
		case VK_LEFT:
			break;
		case VK_UP:
			break;
		case VK_DOWN:
			break;
		case 'Z': // Z
			break;
		case 'X': // X
			break;
		case VK_ADD:
		/* FALLTHRU */
		case VK_OEM_PLUS:
			return 0;
		case VK_SUBTRACT:
		/* FALLTHRU */
		case VK_OEM_MINUS:
			return 0;
		case VK_SPACE:
			break;
		default:
			return DefWindowProc(hwnd, message, wParam, lParam);
		}
		InvalidateRect(hwnd, NULL, FALSE);
	}

	return DefWindowProc(hwnd, message, wParam, lParam);
}

INT WINAPI wWinMain(HINSTANCE hInst, HINSTANCE, LPWSTR, INT nCmdShow)
{
	MSG msg;

	// Ignore the return value because we want to continue running even in the
	// unlikely event that HeapSetInformation fails.
	HeapSetInformation(NULL, HeapEnableTerminationOnCorruption, NULL, 0);

	// Register the window class.
	WNDCLASSEX wcex = {sizeof(WNDCLASSEX)};
	wcex.style = CS_HREDRAW | CS_VREDRAW;
	wcex.lpfnWndProc = wndProc;
	wcex.cbClsExtra = 0;
	wcex.cbWndExtra = 0;
	wcex.hInstance = hInst;
	wcex.hbrBackground = NULL;
	wcex.lpszMenuName = NULL;
	wcex.hCursor = LoadCursor(NULL, IDC_ARROW);
	wcex.lpszClassName = "DiegOSGUI";

	if (!RegisterClassEx(&wcex))
	{
		MessageBox(NULL, "Failed RegisterClassEx", "ERROR", MB_ICONERROR);
		return 1;
	}

	// Create the application window.
	int xres = 1280;
	int yres = 720;

	// Create the application window.
	m_hwnd = CreateWindow("DiegOSGUI",
			      "DiegOSGUI demo",
			      WS_OVERLAPPEDWINDOW,
			      CW_USEDEFAULT,
			      CW_USEDEFAULT,
			      xres,
			      yres,
			      NULL,
			      NULL,
			      wcex.hInstance,
			      NULL);

	(void)ShowWindow(m_hwnd, nCmdShow);

	DesktopApp myApp;
	DiegOS::Geometry::Rectangle win(10, 10, 700, 400);

	myApp.createWindow(win, "My Window");
	win.width(500);
	win.move(25, 45);
	myApp.createWindow(win, "My other Window");
	win.width(400);
	win.height(200);
	win.move(150, 125);
	myApp.createWindow(win, "Next");
	myApp.run();

	/*
	while (GetMessage(&msg, NULL, 0, 0))
	{
		TranslateMessage(&msg);
		DispatchMessage(&msg);
	}
*/
	return 0;
}

#endif