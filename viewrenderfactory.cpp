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
#include "viewrenderfactory.h"

#if GFXSYSNUM == SDL
#include "viewrenderhw.h"
#elif GFXSYSNUM == WIN
#include <windows.h>
#include "config.h"
#include "viewrenderhwwindows.h"

extern HWND m_hwnd;
#endif

class ViewRender *ViewRenderFactory::create(enum ViewRenderType sel, int xres, int yres, int bitdepth)
{
	switch (sel)
	{
	case VRENDER_VGA:
	case VRENDER_VESA:
		break;
	case VRENDER_HW:
#if GFXSYSNUM == SDL
		return new ViewRenderHW(xres, yres, bitdepth);
#elif GFXSYSNUM == WIN
		return new ViewRenderHWWindows(xres, yres, bitdepth, m_hwnd);
#endif
	default:
		break;
	}

	return nullptr;
}

ViewRenderFactory::ViewRenderFactory()
{
}
