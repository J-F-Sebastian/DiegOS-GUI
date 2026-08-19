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

#ifndef _VIEW_RENDER_HW_NATIVE_
#define _VIEW_RENDER_HW_NATIVE_

#include <windows.h>
#include "viewrender.h"

class ViewRenderHWWindows : public ViewRender
{
public:
	ViewRenderHWWindows(int xres, int yres, int bitdepth, HWND hwnd);
	virtual ~ViewRenderHWWindows();
	virtual void line(const DiegOS::Geometry::Point &a, const DiegOS::Geometry::Point &b, uint32_t color) override;
	virtual void hline(const DiegOS::Geometry::Point &a, int len, uint32_t color) override;
	virtual void vline(const DiegOS::Geometry::Point &a, int len, uint32_t color) override;
	virtual void rectangle(const DiegOS::Geometry::Rectangle &rect, int len, uint32_t color) override;
	virtual void filledRectangle(const DiegOS::Geometry::Rectangle &rect, uint32_t color) override;
	virtual void filledRectangle2(const DiegOS::Geometry::Rectangle &rect, uint32_t colors[2]) override;
	virtual void frame(const DiegOS::Geometry::Rectangle &rect, int len, uint32_t colors[2], bool inner) override;
	virtual void textBox(const char *text, DiegOS::Geometry::Rectangle &out) override;
	virtual void text(const DiegOS::Geometry::Rectangle &rect, uint32_t fcolor, uint32_t bcolor, const char *text) override;
	virtual void textUNICODE(const DiegOS::Geometry::Rectangle &rect, uint32_t fcolor, uint32_t bcolor, const uint16_t *text) override;
	virtual void *loadBMP(const char *name) override;
	virtual bool unloadBMP(void *bmp) override;
	virtual void drawBMP(void *bmp, const DiegOS::Geometry::Rectangle &rect) override;
	virtual void start(void) override;
	virtual void show(void) override;
	virtual void clear(uint32_t color) override;
	virtual void *createBuffer(const DiegOS::Geometry::Rectangle &rect);
	virtual void releaseBuffer(const void *buffer);
	virtual void setBuffer(const void *buffer);
	virtual void writeBuffer(const void *buffer, const DiegOS::Geometry::Rectangle &rect, const DiegOS::Geometry::Rectangle &vidmem) override;
};

#endif
