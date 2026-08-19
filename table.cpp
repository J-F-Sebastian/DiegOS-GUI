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

#include "viewinstances.h"
#include "table.h"
#include "table_palette.h"

Table::Table(Rectangle &viewLimits, unsigned char flags) : View(viewLimits, VIEW_IS_SOLID), items(), columns(0), rows(0), tflags(flags)
{
}

Table::~Table()
{
	/*
	 * Deallocate and cleanup the table
	 */
	if (items.count())
	{
		List<TextString *>::iterator it = items.begin();
		while (it != items.end())
		{
			delete (*it++);
		}
		items.clear();
	}
	rows = columns = 0;
}

void Table::handleEvent(Event *evt)
{
	View::handleEvent(evt);
}

void Table::drawView()
{
	unsigned color, color2;
	unsigned w, h;
	ViewRender *r = GRenderer;
	Palette *p = GPaletteGroup->getPalette(PaletteGroup::PAL_TABLE);
	Rectangle viewRect, row, tabs;
	Point tabsoff(0, 0);
	unsigned x, y = 0;

	getViewport(viewRect);
	w = viewRect.width() / columns;
	if (w == 0)
		return;
	p->getPalette(TABLE_TEXT1, color);
	p->getPalette(TABLE_TEXT_BG1, color2);
	row = viewRect;
	r->textBox("A", tabs);
	row.height(tabs.height());
	tabsoff = viewRect.ul;

	List<TextString *>::iterator it = items.begin();
	while (it != items.end())
	{
		r->filledRectangle(row, color2);
		for (x = 0; x < columns; x++)
		{
			r->textBox((*it)->c_str(), tabs);
			if (tabs.width() > w)
				tabs.resize(w, tabs.height());
			tabs.move(tabsoff.x, tabsoff.y);
			r->text(tabs, color, color2, (*it)->c_str());
			tabsoff.move(w, 0);
			it++;
		}
		++y;
		if (tflags & TABLE_ALT_ROW_COLORS)
		{
			if (y & 1)
			{
				p->getPalette(TABLE_TEXT2, color);
				p->getPalette(TABLE_TEXT_BG2, color2);
			}
			else
			{
				p->getPalette(TABLE_TEXT1, color);
				p->getPalette(TABLE_TEXT_BG1, color2);
			}
		}

		tabsoff.move(-columns * w, tabs.height());
		row.move(0, tabs.height());
	}
}

void Table::setColumns(unsigned cols)
{
	columns = cols;
}

unsigned Table::getColumns(void) const
{
	return columns;
}

unsigned Table::getRows(void) const
{
	return rows;
}

bool Table::setTable(List<TextString> &newItems, unsigned cols)
{
	if (!columns && !cols)
		return false;

	if (cols)
		columns = cols;

	if (!newItems.count())
		return false;

	if (newItems.count() % columns)
		return false;

	/*
	 * Deallocate and cleanup the table before updating it
	 */
	if (items.count())
	{
		List<TextString *>::iterator it = items.begin();
		while (it != items.end())
		{
			delete (*it++);
		}
		items.clear();
	}

	/*
	 * Move data!
	 */
	List<TextString>::iterator it = newItems.begin();
	while (it != newItems.end())
	{
		TextString *newItem = new TextString(static_cast<TextString &&>(*it));
		items.addTail(newItem);
		it++;
	}

	rows = items.count() / columns;

	return true;
}

bool Table::appendTable(List<TextString> &newItems)
{
	if (!columns)
		return false;

	if (!newItems.count())
		return false;

	if (newItems.count() % columns)
		return false;

	/*
	 * Move data!
	 */
	List<TextString>::iterator it = newItems.begin();
	while (it != newItems.end())
	{
		TextString *newItem = new TextString(static_cast<TextString &&>(*it));
		items.addTail(newItem);
	}

	rows = items.count() / columns;

	return true;
}

bool Table::insertTable(List<TextString> &newItems, unsigned row)
{
	if (!columns)
		return false;

	if (!newItems.count())
		return false;

	if (newItems.count() % columns)
		return false;

	if (row > rows)
		return false;

	/*
	 * Select the insertion point
	 */
	row *= columns;
	List<TextString *>::iterator itins = items.begin();
	while (row && (itins != items.end()))
	{
		row--;
		itins++;
	}

	/*
	 * Move data!
	 */
	List<TextString>::iterator it = newItems.begin();
	while (it != newItems.end())
	{
		TextString *newItem = new TextString(static_cast<TextString &&>(*it));
		items.addTail(newItem);
	}

	rows = items.count() / columns;

	return true;
}