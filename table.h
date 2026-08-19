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

#ifndef _TABLE_H_
#define _TABLE_H_

#include "view.h"
#include "list.h"
#include "textstring.h"

/*
 * Table flags
 */
enum
{
	/* Table has vertical separators */
	TABLE_COLUMNS = (1 << 0),
	/* Table has horizontal separators */
	TABLE_ROWS = (1 << 1),
	/* Table accepts selection */
	TABLE_CAN_SELECT = (1 << 2),
	/* First row is a header */
	TABLE_HAS_HEADER = (1 << 3),
	/* Adaptive columns size, all text in one row */
	TABLE_ADAPTIVE = (1 << 4),
	/* Contents centered vertically */
	TABLE_ALIGN_VCENTER = (1 << 5),
	/* Contents centered horizontally */
	TABLE_ALIGN_HCENTER = (1 << 6),
	/* Alternate row colors */
	TABLE_ALT_ROW_COLORS = (1 << 7)
};

class Table : public View
{
public:
	Table(Rectangle &viewLimits, unsigned char flags = 0);
	virtual ~Table();

	virtual void handleEvent(Event *evt) override;

	void setColumns(unsigned cols);
	unsigned getColumns(void) const;
	unsigned getRows(void) const;

	bool setTable(List<TextString> &newItems, unsigned cols = 0);
	bool appendTable(List<TextString> &newItems);
	bool insertTable(List<TextString> &newItems, unsigned row);

protected:
	virtual void drawView(void) override;

private:
	List<TextString *> items;
	unsigned columns;
	unsigned rows;
	unsigned short tflags;
};

#endif