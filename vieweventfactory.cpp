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
#include "vieweventfactory.h"
#if GFXSYSNUM == WIN
#include "vieweventswindows.h"
#else
#include "vieweventsdl.h"
#endif

ViewEventManager *ViewEventFactory::create(enum EventSystemType type)
{
	switch (type)
	{
#if GFXSYSNUM == SDL
	case EST_SDL:
		return new ViewEventSDL();
#elif GFXSYSNUM == WIN
	case EST_WIN:
		return new ViewEventWIN();
#endif
	default:
		break;
	}

	return nullptr;
}

ViewEventFactory::ViewEventFactory()
{
}
