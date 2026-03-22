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

#include <cstring>
// #include <climits>

#include "viewzbuffer.h"

ViewZBuffer *ViewZBuffer::instance()
{
	static ViewZBuffer obj;
	return &obj;
}

#if 1
void ViewZBuffer::configure(Rectangle &mainscreen)
{
	screen = mainscreen;

	if (buffer)
		delete buffer;

	buffer = new uint8_t[screen.width() * screen.height()];
	memset(buffer, 0, screen.width() * screen.height());
}

ViewZBuffer::ViewZBuffer() : screen(0, 0, 0, 0), buffer(nullptr)
{
}

ViewZBuffer::~ViewZBuffer()
{
	if (buffer)
		delete buffer;
}

void ViewZBuffer::set(Rectangle &area)
{
	int y, base;

	if (screen.includes(area))
	{
		/*
		 * base is the starting pointer inside the buffer.
		 */
		base = area.ul.y * screen.width() + area.ul.x;

		for (y = 0; y < area.height(); y++)
		{
			memset(buffer + base, 1, area.width());
			base += screen.width();
		}
	}
}

void ViewZBuffer::clear(Rectangle &area)
{
	int y, base;

	if (screen.includes(area))
	{
		/*
		 * base is the starting pointer inside the buffer.
		 */
		base = area.ul.y * screen.width() + area.ul.x;

		for (y = 0; y < area.height(); y++)
		{
			memset(buffer + base, 0, area.width());
			base += screen.width();
		}
	}
}

void ViewZBuffer::clear()
{
	memset(buffer, 0, screen.width() * screen.height());
}

bool ViewZBuffer::isAreaSet(Rectangle &area)
{
	int x, y, base;
	uint32_t *fast;

	if (screen.includes(area))
	{
		/*
		 * base is the starting pointer inside the buffer.
		 */
		base = area.ul.y * screen.width() + area.ul.x;

		if (base % 4)
		{
			for (y = 0; y < area.height(); y++)
			{
				for (x = 0; x < area.width(); x++)
					if (buffer[base++] == 0)
						return false;

				base += screen.width() - area.width();
			}
		}
		else
		{
			for (y = 0; y < area.height(); y++)
			{
				fast = reinterpret_cast<uint32_t *>(buffer + base);
				for (x = 0; x < area.width() / 4; x++)
					if (fast[x] == 0)
						return false;

				base += screen.width();
			}
			if (area.width() % 4)
			{
				for (y = 0; y < area.height(); y++)
				{
					fast = reinterpret_cast<uint32_t *>(buffer + base);
					fast += area.width() / 4;
					for (x = 0; x < area.width() % 4; x++)
						if (fast[x] == 0)
							return false;

					base += screen.width();
				}
			}
		}
	}

	return true;
}

bool ViewZBuffer::isAreaClear(Rectangle &area)
{
	int x, y, base;
	uint32_t *fast;

	if (screen.includes(area))
	{
		/*
		 * base is the starting pointer inside the buffer.
		 */
		base = area.ul.y * screen.width() + area.ul.x;

		if (base % 4)
		{
			for (y = 0; y < area.height(); y++)
			{
				for (x = 0; x < area.width(); x++)
					if (buffer[base++])
						return false;

				base += screen.width() - area.width();
			}
		}
		else
		{
			for (y = 0; y < area.height(); y++)
			{
				fast = reinterpret_cast<uint32_t *>(buffer + base);
				for (x = 0; x < area.width() / 4; x++)
					if (fast[x])
						return false;

				base += screen.width();
			}
			if (area.width() % 4)
			{
				for (y = 0; y < area.height(); y++)
				{
					fast = reinterpret_cast<uint32_t *>(buffer + base);
					fast += area.width() / 4;
					for (x = 0; x < area.width() % 4; x++)
						if (fast[x])
							return false;

					base += screen.width();
				}
			}
		}
	}

	return true;
}
#endif
#if 0
void ViewZBuffer::configure(Rectangle &mainscreen)
{
	screen = mainscreen;

	width = screen.width() / 32;
	if (screen.width() % 32)
		width++;

	if (buffer)
		delete buffer;
	buffer = new uint32_t[width * screen.height()];
}

ViewZBuffer::ViewZBuffer() : screen(0, 0, 0, 0), buffer(nullptr), width(0)
{
}

ViewZBuffer::~ViewZBuffer()
{
	if (buffer)
		delete buffer;
}

void ViewZBuffer::set(Rectangle &area)
{
	int run, x, y, base;
	uint32_t prologue, epilogue, p = ULONG_MAX, e = ULONG_MAX;

	if (screen.includes(area))
	{
		/*
		 * base is the starting pointer inside the buffer.
		 */
		base = area.ul.y * width + area.ul.x / 32;

		/*
		 * Prologue and epilogue are the bit strings to be set at the beginning and end of the sequence.
		 * Initially they are set to the offset from the start of a 32 bit word.
		 * They are then converted to the bit strings to be set.
		 * Prologue is the offset of the left edge of the area, epilogue is the offset of the right edge of the area.
		 * Prologue is the count of bits to be cleared at the beginning of the first cell, epilogue is the count of bits
		 * to be set at the end of the last cell.
		 */
		prologue = area.ul.x % 32;
		epilogue = area.lr.x % 32;

		/*
		 * run is the number of bits to be set.
		 */
		run = area.width();

		if (prologue == 0 && epilogue == 31)
		{
			/*
			 * Pancake! We need to fill in full words only
			 */
			run = area.width() / 32;

			for (y = 0; y < area.height() / 2; y++)
			{
				for (x = 0; x < run; x++)
					buffer[base++] = (ULONG_MAX);
				base += width;
				for (x = 0; x < run; x++)
					buffer[--base] = (ULONG_MAX);
				base += width;
			}
			if (area.height() & 1)
			{
				for (x = 0; x < run; x++)
					buffer[base++] = (ULONG_MAX);
			}
		}
		else
		{
			/*
			 * Convert prologue and epilogue to bit strings.
			 */
			if (prologue)
				p = (ULONG_MAX) << prologue;
			if (epilogue != 31)
				e = (ULONG_MAX) >> (31 - epilogue);

			/*
			 * Adjust run subtracting prologue and epilogue.
			 */
			run -= (31 - prologue);
			run -= epilogue;
			run /= 32;

			/*
			 * Case 1: we need to use only p and e to set the bits,
			 * the number of bits to be set is less than 64,
			 * so the area covers at most 2 cells not fully set.
			 */
			if (run == 0)
			{
				/*
				 * 1 cell only
				 */
				if (area.ul.x / 32 == area.lr.x / 32)
				{
					if (p && e)
						p &= e;
					else if (!p)
						p = e;

					for (y = 0; y < area.height(); y++)
					{
						buffer[base] |= p;
						base += width;
					}
				}
				else
				{
					for (y = 0; y < area.height() / 2; y++)
					{
						buffer[base++] |= p;
						buffer[base++] |= e;
						base += width;
						buffer[--base] |= e;
						buffer[--base] |= p;
						base += width;
					}
					if (area.height() & 1)
					{
						buffer[base++] |= p;
						buffer[base] |= e;
					}
				}
			}
			/*
			 * Case 2: number of bits is more than 64 so the number of cells involved is more than 2,
			 * prologue and epilogue might be zero, but they cannot overlap.
			 * Run is greater or equal to 1, so there is at least one cell fully covered by the area.
			 */
			else
			{
				for (y = 0; y < area.height() / 2; y++)
				{
					buffer[base++] |= p;
					for (x = 0; x < run; x++)
						buffer[base++] = (ULONG_MAX);
					buffer[base] |= e;
					base += width;
					buffer[base] |= e;
					for (x = 0; x < run; x++)
						buffer[--base] = (ULONG_MAX);
					buffer[--base] |= p;
					base += width;
				}
				if (area.height() & 1)
				{
					buffer[base++] |= p;
					for (x = 0; x < run; x++)
						buffer[base++] = (ULONG_MAX);
					buffer[base] |= e;
				}
			}
		}
	}
}

void ViewZBuffer::clear(Rectangle &area)
{
	int run, x, y, base;
	uint32_t prologue, epilogue, p = 0, e = 0;

	if (screen.includes(area))
	{
		/*
		 * base is the starting pointer inside the buffer.
		 */
		base = area.ul.y * width + area.ul.x / 32;

		/*
		 * Prologue and epilogue are the bit strings to be set at the beginning and end of the sequence.
		 * Initially they are set to the offset from the start of a 32 bit word.
		 * They are then converted to the bit strings to be set.
		 * Prologue is the offset of the left edge of the area, epilogue is the offset of the right edge of the area.
		 * Prologue is the count of bits to be cleared at the beginning of the first cell, epilogue is the count of bits
		 * to be set at the end of the last cell.
		 */
		prologue = area.ul.x % 32;
		epilogue = area.lr.x % 32;

		/*
		 * run is the number of bits to be set.
		 */
		run = area.width();

		if (prologue == 0 && epilogue == 31)
		{
			/*
			 * Pancake! We need to fill in full words only
			 */
			run = area.width() / 32;

			for (y = 0; y < area.height() / 2; y++)
			{
				for (x = 0; x < run; x++)
					buffer[base++] = 0;
				base += width;
				for (x = 0; x < run; x++)
					buffer[--base] = 0;
				base += width;
			}
			if (area.height() & 1)
			{
				for (x = 0; x < run; x++)
					buffer[base++] = 0;
			}
		}
		else
		{
			/*
			 * Convert prologue and epilogue to bit strings.
			 */
			if (prologue)
				p = ~((ULONG_MAX) << prologue);
			if (epilogue != 31)
				e = ~((ULONG_MAX) >> (31 - epilogue));

			/*
			 * Adjust run subtracting prologue and epilogue.
			 */
			run -= (31 - prologue);
			run -= epilogue;
			run /= 32;

			/*
			 * Case 1: we need to use only p and e to set the bits,
			 * the number of bits to be set is less than 64,
			 * so the area covers at most 2 cells not fully set.
			 */
			if (run == 0)
			{
				/*
				 * 1 cell only
				 */
				if (area.ul.x / 32 == area.lr.x / 32)
				{
					if (p && e)
						p &= e;
					else if (!p)
						p = e;

					for (y = 0; y < area.height(); y++)
					{
						buffer[base] &= p;
						base += width;
					}
				}
				else
				{
					for (y = 0; y < area.height() / 2; y++)
					{
						buffer[base++] &= p;
						buffer[base++] &= e;
						base += width;
						buffer[--base] &= e;
						buffer[--base] &= p;
						base += width;
					}
					if (area.height() & 1)
					{
						buffer[base++] &= p;
						buffer[base] &= e;
					}
				}
			}
			/*
			 * Case 2: number of bits is more than 64 so the number of cells involved is more than 2,
			 * prologue and epilogue might be zero, but they cannot overlap.
			 * Run is greater or equal to 1, so there is at least one cell fully covered by the area.
			 */
			else
			{
				for (y = 0; y < area.height() / 2; y++)
				{
					buffer[base++] &= p;
					for (x = 0; x < run; x++)
						buffer[base++] = 0;
					buffer[base] &= e;
					base += width;
					buffer[base] &= e;
					for (x = 0; x < run; x++)
						buffer[--base] = 0;
					buffer[--base] &= p;
					base += width;
				}
				if (area.height() & 1)
				{
					buffer[base++] &= p;
					for (x = 0; x < run; x++)
						buffer[base++] = 0;
					buffer[base] &= e;
				}
			}
		}
	}
}

bool ViewZBuffer::isAreaSet(Rectangle &area)
{
	int run, x, y, base;
	uint32_t prologue, epilogue, p = ULONG_MAX, e = ULONG_MAX;

	if (screen.includes(area))
	{
		/*
		 * base is the starting pointer inside the buffer.
		 */
		base = area.ul.y * width + area.ul.x / 32;

		/*
		 * Prologue and epilogue are the bit strings to be set at the beginning and end of the sequence.
		 * Initially they are set to the offset from the start of a 32 bit word.
		 * They are then converted to the bit strings to be set.
		 * Prologue is the offset of the left edge of the area, epilogue is the offset of the right edge of the area.
		 * Prologue is the count of bits to be cleared at the beginning of the first cell, epilogue is the count of bits
		 * to be set at the end of the last cell.
		 */
		prologue = area.ul.x % 32;
		epilogue = area.lr.x % 32;

		/*
		 * run is the number of bits to be set.
		 */
		run = area.width();

		if (prologue == 0 && epilogue == 31)
		{
			/*
			 * Pancake! We need to check full words only
			 */
			run = area.width() / 32;

			for (y = 0; y < area.height() / 2; y++)
			{
				for (x = 0; x < run; x++)
					if (buffer[base++] != (ULONG_MAX))
						return false;
				base += width;
				for (x = 0; x < run; x++)
					if (buffer[--base] != (ULONG_MAX))
						return false;
				base += width;
			}
			if (area.height() & 1)
			{
				for (x = 0; x < run; x++)
					if (buffer[base++] != (ULONG_MAX))
						return false;
			}
		}
		else
		{
			/*
			 * Convert prologue and epilogue to bit strings.
			 */
			if (prologue)
				p = (ULONG_MAX) << prologue;
			if (epilogue != 31)
				e = (ULONG_MAX) >> (31 - epilogue);

			/*
			 * Adjust run subtracting prologue and epilogue.
			 */
			run -= (31 - prologue);
			run -= epilogue;
			run /= 32;

			/*
			 * Case 1: we need to use only p and e to set the bits,
			 * the number of bits to be set is less than 64,
			 * so the area covers at most 2 cells not fully set.
			 */
			if (run == 0)
			{
				/*
				 * 1 cell only
				 */
				if (area.ul.x / 32 == area.lr.x / 32)
				{
					if (p && e)
						p &= e;
					else if (!p)
						p = e;

					for (y = 0; y < area.height(); y++)
					{
						if ((buffer[base] & p) != p)
							return false;
						base += width;
					}
				}
				else
				{
					for (y = 0; y < area.height() / 2; y++)
					{
						if ((buffer[base++] & p) != p)
							return false;
						if ((buffer[base++] & e) != e)
							return false;
						base += width;
						if ((buffer[--base] & e) != e)
							return false;
						if ((buffer[--base] & p) != p)
							return false;
						base += width;
					}
					if (area.height() & 1)
					{
						if ((buffer[base++] & p) != p)
							return false;
						if ((buffer[base] & e) != e)
							return false;
					}
				}
			}
			/*
			 * Case 2: number of bits is more than 64 so the number of cells involved is more than 2,
			 * prologue and epilogue might be zero, but they cannot overlap.
			 * Run is greater or equal to 1, so there is at least one cell fully covered by the area.
			 */
			else
			{
				for (y = 0; y < area.height() / 2; y++)
				{
					if ((buffer[base++] & p) != p)
						return false;
					for (x = 0; x < run; x++)
						if (buffer[base++] != (ULONG_MAX))
							return false;
					if ((buffer[base] & e) != e)
						return false;
					base += width;
					if ((buffer[base] & e) != e)
						return false;
					for (x = 0; x < run; x++)
						if (buffer[--base] != (ULONG_MAX))
							return false;
					if ((buffer[--base] & p) != p)
						return false;
					base += width;
				}
				if (area.height() & 1)
				{
					if ((buffer[base++] & p) != p)
						return false;
					for (x = 0; x < run; x++)
						if (buffer[base++] != (ULONG_MAX))
							return false;
					if ((buffer[base] & e) != e)
						return false;
				}
			}
		}
	}

	return true;
}

void ViewZBuffer::clear()
{
	memset(buffer, 0, width * screen.height());
}

bool ViewZBuffer::isAreaClear(Rectangle &area)
{
	int run, x, y, base;
	uint32_t prologue, epilogue, p = ULONG_MAX, e = ULONG_MAX;

	if (screen.includes(area))
	{
		/*
		 * base is the starting pointer inside the buffer.
		 */
		base = area.ul.y * width + area.ul.x / 32;

		/*
		 * Prologue and epilogue are the bit strings to be set at the beginning and end of the sequence.
		 * Initially they are set to the offset from the start of a 32 bit word.
		 * They are then converted to the bit strings to be set.
		 * Prologue is the offset of the left edge of the area, epilogue is the offset of the right edge of the area.
		 * Prologue is the count of bits to be cleared at the beginning of the first cell, epilogue is the count of bits
		 * to be set at the end of the last cell.
		 */
		prologue = area.ul.x % 32;
		epilogue = area.lr.x % 32;

		/*
		 * run is the number of bits to be set.
		 */
		run = area.width();

		if (prologue == 0 && epilogue == 31)
		{
			/*
			 * Pancake! We need to check full words only
			 */
			run = area.width() / 32;

			for (y = 0; y < area.height() / 2; y++)
			{
				for (x = 0; x < run; x++)
					if (buffer[base++] != (ULONG_MAX))
						return false;
				base += width;
				for (x = 0; x < run; x++)
					if (buffer[--base] != (ULONG_MAX))
						return false;
				base += width;
			}
			if (area.height() & 1)
			{
				for (x = 0; x < run; x++)
					if (buffer[base++] != (ULONG_MAX))
						return false;
			}
		}
		else
		{
			/*
			 * Convert prologue and epilogue to bit strings.
			 */
			if (prologue)
				p = (ULONG_MAX) << prologue;
			if (epilogue != 31)
				e = (ULONG_MAX) >> (31 - epilogue);

			/*
			 * Adjust run subtracting prologue and epilogue.
			 */
			run -= (31 - prologue);
			run -= epilogue;
			run /= 32;

			/*
			 * Case 1: we need to use only p and e to set the bits,
			 * the number of bits to be set is less than 64,
			 * so the area covers at most 2 cells not fully set.
			 */
			if (run == 0)
			{
				/*
				 * 1 cell only
				 */
				if (area.ul.x / 32 == area.lr.x / 32)
				{
					if (p && e)
						p &= e;
					else if (!p)
						p = e;

					for (y = 0; y < area.height(); y++)
					{
						if (buffer[base] & p)
							return false;
						base += width;
					}
				}
				else
				{
					for (y = 0; y < area.height() / 2; y++)
					{
						if (buffer[base++] & p)
							return false;
						if (buffer[base++] & e)
							return false;
						base += width;
						if (buffer[--base] & e)
							return false;
						if (buffer[--base] & p)
							return false;
						base += width;
					}
					if (area.height() & 1)
					{
						if ((buffer[base++] & p) != p)
							return false;
						if ((buffer[base] & e) != e)
							return false;
					}
				}
			}
			/*
			 * Case 2: number of bits is more than 64 so the number of cells involved is more than 2,
			 * prologue and epilogue might be zero, but they cannot overlap.
			 * Run is greater or equal to 1, so there is at least one cell fully covered by the area.
			 */
			else
			{
				for (y = 0; y < area.height() / 2; y++)
				{
					if (buffer[base++] & p)
						return false;
					for (x = 0; x < run; x++)
						if (buffer[base++])
							return false;
					if (buffer[base] & e)
						return false;
					base += width;
					if (buffer[base] & e)
						return false;
					for (x = 0; x < run; x++)
						if (buffer[--base])
							return false;
					if (buffer[--base] & p)
						return false;
					base += width;
				}
				if (area.height() & 1)
				{
					if (buffer[base++] & p)
						return false;
					for (x = 0; x < run; x++)
						if (buffer[base++])
							return false;
					if (buffer[base] & e)
						return false;
				}
			}
		}
	}

	return true;
}

#if 0
bool ViewZBuffer::isAreaLowerThan(Rectangle &area, uint16_t value)
{
	int x, y, base;

	if (screen.includes(area))
	{
		base = area.ul.y * screen.width() + area.ul.x;
		for (y = 0; y < area.height(); y++)
		{
			for (x = 0; x < area.width(); x++)
				if (buffer[base++] >= value)
					return false;

			base += screen.width() - area.width();
		}
	}

	return true;
}
#endif
#endif
