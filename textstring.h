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

#ifndef _TEXTSTRING_H_
#define _TEXTSTRING_H_

class TextString
{
public:
	TextString() : txt(nullptr), txtlen(0) {}
	explicit TextString(const char *text);
	explicit TextString(const char *text, size_t len);
	TextString(const TextString &other);
	TextString(TextString &&other);
	~TextString();

	bool operator!=(TextString const &b) const;

	bool operator==(TextString const &b) const;

	TextString &operator=(const TextString &b);

	const char *c_str(void);

private:
	char *txt;
	size_t txtlen;
};

#endif