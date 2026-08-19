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

#include "textstring.h"

TextString::TextString(const char *text)
{
	txtlen = strlen(text);
	txt = new char[txtlen + 1];
	strncpy(txt, text, txtlen);
	txt[txtlen] = '\0';
}

TextString::TextString(const char *text, size_t len) : txtlen(len)
{
	txt = new char[txtlen + 1];
	strncpy(txt, text, txtlen);
	txt[txtlen] = '\0';
}

TextString::TextString(const TextString &other) : txtlen(other.txtlen)
{
	txt = new char[txtlen + 1];
	strncpy(txt, other.txt, txtlen);
	txt[txtlen] = '\0';
}

TextString::TextString(TextString &&other) : txt(other.txt), txtlen(other.txtlen)
{
	other.txt = nullptr;
	other.txtlen = 0;
}

TextString::~TextString()
{
	if (txt)
	{
		delete[] txt;
		txt = nullptr;
	}
	txtlen = 0;
}

bool TextString::operator!=(TextString const &b) const
{
	if (txtlen != b.txtlen)
		return true;
	if (this == &b)
		return false;
	return (strncmp(txt, b.txt, txtlen) != 0);
}

bool TextString::operator==(TextString const &b) const
{
	if (txtlen != b.txtlen)
		return false;
	if (this == &b)
		return true;
	return (strncmp(txt, b.txt, txtlen) == 0);
}

TextString &TextString::operator=(const TextString &b)
{
	if (this == &b)
		return *this;

	if (txt)
	{
		delete[] txt;
	}

	txtlen = b.txtlen;
	txt = new char[txtlen + 1];
	strncpy(txt, b.txt, txtlen);
	txt[txtlen] = '\0';

	return *this;
}

const char *TextString::c_str()
{
	return txt;
}