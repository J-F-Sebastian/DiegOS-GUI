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

#include <windows.h>
#include <gdiplus.h>
#include <iostream>
#include <cstring>

#include "viewrenderhwwindows.h"
#include "color_utils.h"

// Static member initialization
static HWND hwndWindow = nullptr;
static HDC hdcScreen = nullptr;
static HDC hdcMemBuffer = nullptr;
static HBITMAP hbmMemBuffer = nullptr;
static Gdiplus::Bitmap *pCurrentBuffer = nullptr;
static Gdiplus::Pen *staticPen = nullptr;
static ULONG_PTR gdiplusToken = 0;

// Helper function to convert ARGB color to GDI+ Color
static inline Gdiplus::Color ARGBToGDIPlusColor(uint32_t ARGB)
{
	union ARGBColor c;
	toARGBColor(ARGB, &c);
	return Gdiplus::Color(c.colorARGB.a, c.colorARGB.r, c.colorARGB.g, c.colorARGB.b);
}

ViewRenderHWWindows::ViewRenderHWWindows(int xres, int yres, int bitdepth, HWND hwnd)
    : ViewRender(xres, yres, bitdepth)
{
	hwndWindow = hwnd;

	// Initialize GDI+
	Gdiplus::GdiplusStartupInput gdiplusStartupInput;
	if (Gdiplus::GdiplusStartup(&gdiplusToken, &gdiplusStartupInput, NULL) != Gdiplus::Ok)
	{
		std::cout << "GDI+ could not initialize!" << std::endl;
		return;
	}

	// Get device context from window
	hdcScreen = GetDC(hwndWindow);
	if (!hdcScreen)
	{
		std::cout << "Could not get device context!" << std::endl;
		return;
	}

	// Create memory device context
	hdcMemBuffer = CreateCompatibleDC(hdcScreen);
	if (!hdcMemBuffer)
	{
		std::cout << "Could not create memory DC!" << std::endl;
		ReleaseDC(hwndWindow, hdcScreen);
		return;
	}

	// Create off-screen bitmap
	hbmMemBuffer = CreateCompatibleBitmap(hdcScreen, xres, yres);
	if (!hbmMemBuffer)
	{
		std::cout << "Could not create compatible bitmap!" << std::endl;
		DeleteDC(hdcMemBuffer);
		ReleaseDC(hwndWindow, hdcScreen);
		return;
	}

	// Select bitmap into memory DC
	SelectObject(hdcMemBuffer, hbmMemBuffer);

	// Create the static pen object if not already created
	if (staticPen == nullptr)
	{
		staticPen = new Gdiplus::Pen(Gdiplus::Color(255, 0, 0, 0), 1.0f);
	}

	std::cout << "GDI+ Renderer initialized successfully" << std::endl;
}

ViewRenderHWWindows::~ViewRenderHWWindows()
{
	// Release current buffer if set
	if (pCurrentBuffer)
	{
		delete pCurrentBuffer;
		pCurrentBuffer = nullptr;
	}

	// Delete static pen
	if (staticPen)
	{
		delete staticPen;
		staticPen = nullptr;
	}

	// Clean up GDI+ resources
	if (hbmMemBuffer)
	{
		DeleteObject(hbmMemBuffer);
		hbmMemBuffer = nullptr;
	}

	if (hdcMemBuffer)
	{
		DeleteDC(hdcMemBuffer);
		hdcMemBuffer = nullptr;
	}

	if (hdcScreen)
	{
		ReleaseDC(hwndWindow, hdcScreen);
		hdcScreen = nullptr;
	}

	// Shutdown GDI+
	if (gdiplusToken != 0)
	{
		Gdiplus::GdiplusShutdown(gdiplusToken);
		gdiplusToken = 0;
	}
}

void ViewRenderHWWindows::line(const DiegOS::Geometry::Point &a, const DiegOS::Geometry::Point &b, uint32_t color)
{
	if (!hdcMemBuffer)
		return;

	HDC targetDC = (pCurrentBuffer) ? hdcMemBuffer : hdcScreen;
	Gdiplus::Graphics graphics(targetDC);

	if (staticPen)
	{
		staticPen->SetColor(ARGBToGDIPlusColor(color));
		graphics.DrawLine(staticPen, a.x, a.y, b.x, b.y);
	}
}

void ViewRenderHWWindows::hline(const DiegOS::Geometry::Point &a, int len, uint32_t color)
{
	if (!hdcMemBuffer)
		return;

	HDC targetDC = (pCurrentBuffer) ? hdcMemBuffer : hdcScreen;
	Gdiplus::Graphics graphics(targetDC);

	if (staticPen)
	{
		staticPen->SetColor(ARGBToGDIPlusColor(color));
		graphics.DrawLine(staticPen, a.x, a.y, a.x + len, a.y);
	}
}

void ViewRenderHWWindows::vline(const DiegOS::Geometry::Point &a, int len, uint32_t color)
{
	if (!hdcMemBuffer)
		return;

	HDC targetDC = (pCurrentBuffer) ? hdcMemBuffer : hdcScreen;
	Gdiplus::Graphics graphics(targetDC);

	if (staticPen)
	{
		staticPen->SetColor(ARGBToGDIPlusColor(color));
		graphics.DrawLine(staticPen, a.x, a.y, a.x, a.y + len);
	}
}

void ViewRenderHWWindows::rectangle(const DiegOS::Geometry::Rectangle &rect, int len, uint32_t color)
{
	if (!hdcMemBuffer)
		return;

	HDC targetDC = (pCurrentBuffer) ? hdcMemBuffer : hdcScreen;
	Gdiplus::Graphics graphics(targetDC);

	if (staticPen)
	{
		staticPen->SetColor(ARGBToGDIPlusColor(color));

		Gdiplus::RectF gdiRect(static_cast<Gdiplus::REAL>(rect.ul.x),
				       static_cast<Gdiplus::REAL>(rect.ul.y),
				       static_cast<Gdiplus::REAL>(rect.width()),
				       static_cast<Gdiplus::REAL>(rect.height()));

		while (len--)
		{
			graphics.DrawRectangle(staticPen, gdiRect);
			gdiRect.X += 1.0f;
			gdiRect.Y += 1.0f;
			gdiRect.Width -= 2.0f;
			gdiRect.Height -= 2.0f;
		}
	}
}

void ViewRenderHWWindows::filledRectangle(const DiegOS::Geometry::Rectangle &rect, uint32_t color)
{
	if (!hdcMemBuffer)
		return;

	HDC targetDC = (pCurrentBuffer) ? hdcMemBuffer : hdcScreen;
	Gdiplus::Graphics graphics(targetDC);

	Gdiplus::SolidBrush brush(ARGBToGDIPlusColor(color));
	Gdiplus::RectF gdiRect(static_cast<Gdiplus::REAL>(rect.ul.x),
			       static_cast<Gdiplus::REAL>(rect.ul.y),
			       static_cast<Gdiplus::REAL>(rect.width()),
			       static_cast<Gdiplus::REAL>(rect.height()));

	graphics.FillRectangle(&brush, gdiRect);
}

void ViewRenderHWWindows::filledRectangle2(const DiegOS::Geometry::Rectangle &rect, uint32_t colors[2])
{
	if (!hdcMemBuffer)
		return;

	HDC targetDC = (pCurrentBuffer) ? hdcMemBuffer : hdcScreen;
	Gdiplus::Graphics graphics(targetDC);

	// Draw outer rectangle with first color
	Gdiplus::RectF outerRect(static_cast<Gdiplus::REAL>(rect.ul.x),
				 static_cast<Gdiplus::REAL>(rect.ul.y),
				 static_cast<Gdiplus::REAL>(rect.width()),
				 static_cast<Gdiplus::REAL>(rect.height()));

	if (staticPen)
	{
		staticPen->SetColor(ARGBToGDIPlusColor(colors[0]));
		graphics.DrawRectangle(staticPen, outerRect);
	}

	// Fill inner rectangle with second color
	Gdiplus::SolidBrush brush(ARGBToGDIPlusColor(colors[1]));
	Gdiplus::RectF innerRect(static_cast<Gdiplus::REAL>(rect.ul.x + 1),
				 static_cast<Gdiplus::REAL>(rect.ul.y + 1),
				 static_cast<Gdiplus::REAL>(rect.width() - 2),
				 static_cast<Gdiplus::REAL>(rect.height() - 2));

	graphics.FillRectangle(&brush, innerRect);
}

void ViewRenderHWWindows::frame(const DiegOS::Geometry::Rectangle &rect, int len, uint32_t colors[2], bool inner)
{
	if (!hdcMemBuffer || !staticPen)
		return;

	HDC targetDC = (pCurrentBuffer) ? hdcMemBuffer : hdcScreen;
	Gdiplus::Graphics graphics(targetDC);

	Gdiplus::RectF gdiRect(static_cast<Gdiplus::REAL>(rect.ul.x),
			       static_cast<Gdiplus::REAL>(rect.ul.y),
			       static_cast<Gdiplus::REAL>(rect.width() - 1),
			       static_cast<Gdiplus::REAL>(rect.height() - 1));

	if (inner)
	{
		while (len--)
		{
			// Draw light edge (top and left)
			staticPen->SetColor(ARGBToGDIPlusColor(colors[1]));
			graphics.DrawLine(staticPen, gdiRect.X, gdiRect.Y,
					  gdiRect.X + gdiRect.Width - 1, gdiRect.Y);
			graphics.DrawLine(staticPen, gdiRect.X, gdiRect.Y,
					  gdiRect.X, gdiRect.Y + gdiRect.Height);

			// Draw dark edge (bottom and right)
			staticPen->SetColor(ARGBToGDIPlusColor(colors[0]));
			graphics.DrawLine(staticPen, gdiRect.X, gdiRect.Y + gdiRect.Height,
					  gdiRect.X + gdiRect.Width, gdiRect.Y + gdiRect.Height);
			graphics.DrawLine(staticPen, gdiRect.X + gdiRect.Width, gdiRect.Y,
					  gdiRect.X + gdiRect.Width, gdiRect.Y + gdiRect.Height);

			gdiRect.X += 1.0f;
			gdiRect.Y += 1.0f;
			gdiRect.Width -= 2.0f;
			gdiRect.Height -= 2.0f;
		}
	}
	else
	{
		while (len--)
		{
			// Draw dark edge (top and left)
			staticPen->SetColor(ARGBToGDIPlusColor(colors[0]));
			graphics.DrawLine(staticPen, gdiRect.X, gdiRect.Y,
					  gdiRect.X + gdiRect.Width, gdiRect.Y);
			graphics.DrawLine(staticPen, gdiRect.X, gdiRect.Y,
					  gdiRect.X, gdiRect.Y + gdiRect.Height);

			// Draw light edge (bottom and right)
			staticPen->SetColor(ARGBToGDIPlusColor(colors[1]));
			graphics.DrawLine(staticPen, gdiRect.X, gdiRect.Y + gdiRect.Height,
					  gdiRect.X + gdiRect.Width, gdiRect.Y + gdiRect.Height);
			graphics.DrawLine(staticPen, gdiRect.X + gdiRect.Width, gdiRect.Y,
					  gdiRect.X + gdiRect.Width, gdiRect.Y + gdiRect.Height);

			gdiRect.X += 1.0f;
			gdiRect.Y += 1.0f;
			gdiRect.Width -= 2.0f;
			gdiRect.Height -= 2.0f;
		}
	}
}

void ViewRenderHWWindows::textBox(const char *text, DiegOS::Geometry::Rectangle &out)
{
	if (!text || !hdcMemBuffer)
	{
		out.ul.x = out.ul.y = 0;
		out.lr.x = out.lr.y = 0;
		return;
	}

	Gdiplus::Graphics graphics(hdcMemBuffer);
	Gdiplus::Font font(L"Segoe UI", 14.0f);

	Gdiplus::RectF boundingBox(0, 0, 500, 100);
	Gdiplus::RectF measureRect;

	// Convert char* to wchar_t* for GDI+
	int wlen = MultiByteToWideChar(CP_UTF8, 0, text, -1, NULL, 0);
	wchar_t *wtext = new wchar_t[wlen];
	MultiByteToWideChar(CP_UTF8, 0, text, -1, wtext, wlen);

	Gdiplus::StringFormat format;
	graphics.MeasureString(wtext, -1, &font, boundingBox, &format, &measureRect);

	out.ul.x = 0;
	out.ul.y = 0;
	out.lr.x = static_cast<int>(measureRect.Width);
	out.lr.y = static_cast<int>(measureRect.Height);

	delete[] wtext;
}

void ViewRenderHWWindows::text(const DiegOS::Geometry::Rectangle &rect, uint32_t fcolor, uint32_t bcolor, const char *text)
{
	if (!text || !hdcMemBuffer)
		return;

	HDC targetDC = (pCurrentBuffer) ? hdcMemBuffer : hdcScreen;
	Gdiplus::Graphics graphics(targetDC);

	// Fill background
	Gdiplus::SolidBrush bgBrush(ARGBToGDIPlusColor(bcolor));
	Gdiplus::RectF bgRect(static_cast<Gdiplus::REAL>(rect.ul.x),
			      static_cast<Gdiplus::REAL>(rect.ul.y),
			      static_cast<Gdiplus::REAL>(rect.width()),
			      static_cast<Gdiplus::REAL>(rect.height()));
	graphics.FillRectangle(&bgBrush, bgRect);

	// Draw text
	Gdiplus::Font font(L"Segoe UI", 14.0f);
	Gdiplus::SolidBrush fgBrush(ARGBToGDIPlusColor(fcolor));

	// Convert char* to wchar_t* for GDI+
	int wlen = MultiByteToWideChar(CP_UTF8, 0, text, -1, NULL, 0);
	wchar_t *wtext = new wchar_t[wlen];
	MultiByteToWideChar(CP_UTF8, 0, text, -1, wtext, wlen);

	Gdiplus::PointF point(static_cast<Gdiplus::REAL>(rect.ul.x),
			      static_cast<Gdiplus::REAL>(rect.ul.y));
	graphics.DrawString(wtext, -1, &font, point, &fgBrush);

	delete[] wtext;
}

void ViewRenderHWWindows::textUNICODE(const DiegOS::Geometry::Rectangle &rect, uint32_t fcolor, uint32_t bcolor, const uint16_t *text)
{
	if (!text || !hdcMemBuffer)
		return;

	HDC targetDC = (pCurrentBuffer) ? hdcMemBuffer : hdcScreen;
	Gdiplus::Graphics graphics(targetDC);

	// Fill background
	Gdiplus::SolidBrush bgBrush(ARGBToGDIPlusColor(bcolor));
	Gdiplus::RectF bgRect(static_cast<Gdiplus::REAL>(rect.ul.x),
			      static_cast<Gdiplus::REAL>(rect.ul.y),
			      static_cast<Gdiplus::REAL>(rect.width()),
			      static_cast<Gdiplus::REAL>(rect.height()));
	graphics.FillRectangle(&bgBrush, bgRect);

	// Draw text
	Gdiplus::Font font(L"Segoe UI", 14.0f);
	Gdiplus::SolidBrush fgBrush(ARGBToGDIPlusColor(fcolor));

	// Cast uint16_t* to wchar_t*
	const wchar_t *wtext = reinterpret_cast<const wchar_t *>(text);

	Gdiplus::PointF point(static_cast<Gdiplus::REAL>(rect.ul.x),
			      static_cast<Gdiplus::REAL>(rect.ul.y));
	graphics.DrawString(wtext, -1, &font, point, &fgBrush);
}

void *ViewRenderHWWindows::loadBMP(const char *name)
{
	if (!name)
		return nullptr;

	// Convert char* to wchar_t* for GDI+
	int wlen = MultiByteToWideChar(CP_UTF8, 0, name, -1, NULL, 0);
	wchar_t *wname = new wchar_t[wlen];
	MultiByteToWideChar(CP_UTF8, 0, name, -1, wname, wlen);

	Gdiplus::Image *image = new Gdiplus::Image(wname);

	delete[] wname;

	if (image->GetLastStatus() != Gdiplus::Ok)
	{
		delete image;
		return nullptr;
	}

	return static_cast<void *>(image);
}

bool ViewRenderHWWindows::unloadBMP(void *bmp)
{
	Gdiplus::Image *image = reinterpret_cast<Gdiplus::Image *>(bmp);

	if (image)
	{
		delete image;
		return true;
	}

	return false;
}

void ViewRenderHWWindows::drawBMP(void *bmp, const DiegOS::Geometry::Rectangle &rect)
{
	if (!bmp || !hdcMemBuffer)
		return;

	HDC targetDC = (pCurrentBuffer) ? hdcMemBuffer : hdcScreen;
	Gdiplus::Graphics graphics(targetDC);

	Gdiplus::Image *image = reinterpret_cast<Gdiplus::Image *>(bmp);

	if (image)
	{
		Gdiplus::RectF destRect(static_cast<Gdiplus::REAL>(rect.ul.x),
					static_cast<Gdiplus::REAL>(rect.ul.y),
					static_cast<Gdiplus::REAL>(rect.width()),
					static_cast<Gdiplus::REAL>(rect.height()));

		graphics.DrawImage(image, destRect);
	}
}

void ViewRenderHWWindows::start()
{
	// Clear the screen buffer
	if (hdcMemBuffer)
	{
		HBRUSH brush = CreateSolidBrush(RGB(255, 255, 255));
		RECT rect = {0, 0, xres, yres};
		FillRect(hdcMemBuffer, &rect, brush);
		DeleteObject(brush);
	}
}

void ViewRenderHWWindows::show()
{
	// Copy memory buffer to screen
	if (hdcScreen && hdcMemBuffer)
	{
		BitBlt(hdcScreen, 0, 0, xres, yres, hdcMemBuffer, 0, 0, SRCCOPY);
		(void)UpdateWindow(hwndWindow);
	}
}

void ViewRenderHWWindows::clear(uint32_t color)
{
	if (!hdcMemBuffer)
		return;

	union ARGBColor c;
	toARGBColor(color, &c);

	HBRUSH brush = CreateSolidBrush(RGB(c.colorARGB.r, c.colorARGB.g, c.colorARGB.b));
	RECT rect = {0, 0, xres, yres};
	FillRect(hdcMemBuffer, &rect, brush);
	DeleteObject(brush);
}

void *ViewRenderHWWindows::createBuffer(const DiegOS::Geometry::Rectangle &rect)
{
	// Create a bitmap matching the rectangle dimensions
	HDC targetDC = hdcScreen;
	HBITMAP hbm = CreateCompatibleBitmap(targetDC, rect.width(), rect.height());

	if (!hbm)
		return nullptr;

	// Create a Bitmap object to wrap the HBITMAP
	Gdiplus::Bitmap *bitmap = new Gdiplus::Bitmap(rect.width(), rect.height(), PixelFormat32bppARGB);

	if (bitmap->GetLastStatus() != Gdiplus::Ok)
	{
		delete bitmap;
		DeleteObject(hbm);
		return nullptr;
	}

	return static_cast<void *>(bitmap);
}

void ViewRenderHWWindows::releaseBuffer(const void *buffer)
{
	if (buffer)
	{
		Gdiplus::Bitmap *bitmap = reinterpret_cast<Gdiplus::Bitmap *>(const_cast<void *>(buffer));
		delete bitmap;
	}
}

void ViewRenderHWWindows::setBuffer(const void *buffer)
{
	if (pCurrentBuffer)
	{
		delete pCurrentBuffer;
	}


	if (buffer)
	{
		pCurrentBuffer = reinterpret_cast<Gdiplus::Bitmap *>(const_cast<void *>(buffer));
	}
	else
	{
		pCurrentBuffer = nullptr;
	}
}

void ViewRenderHWWindows::writeBuffer(const void *buffer, const DiegOS::Geometry::Rectangle &rect, const DiegOS::Geometry::Rectangle &vidmem)
{
	if (!buffer || !hdcScreen)
		return;

	Gdiplus::Bitmap *bitmap = reinterpret_cast<Gdiplus::Bitmap *>(const_cast<void *>(buffer));

	if (bitmap)
	{
		Gdiplus::Graphics graphics(hdcScreen);

		Gdiplus::RectF destRect(static_cast<Gdiplus::REAL>(vidmem.ul.x),
					static_cast<Gdiplus::REAL>(vidmem.ul.y),
					static_cast<Gdiplus::REAL>(vidmem.width()),
					static_cast<Gdiplus::REAL>(vidmem.height()));

		graphics.DrawImage(bitmap, destRect);
	}
}
