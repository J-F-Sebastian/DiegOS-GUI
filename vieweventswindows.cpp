/*
 * DiegOS Operating System source code
 *
 * Copyright (C) 2012 - 2026 Diego Gallizioli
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
#include <windowsx.h>

#include "vieweventswindows.h"

extern HWND m_hwnd;

namespace
{
const UINT WM_DIEGOS_EVENT = WM_APP + 1;

static struct KeybEvent kbd = {0, 0};
static struct PositionalEvent mouse = {0, 0, 0, 0, 0, POS_EVT_RELEASED};

static uint16_t keyCode(WPARAM key)
{
	if (key >= 'A' && key <= 'Z')
		return static_cast<uint16_t>(key + ('a' - 'A'));
	if (key >= '0' && key <= '9')
		return static_cast<uint16_t>(key);

	switch (key)
	{
	case VK_RETURN:
		return KBD_CODE_RETURN;
	case VK_ESCAPE:
		return KBD_CODE_ESCAPE;
	case VK_BACK:
		return KBD_CODE_BACKSPACE;
	case VK_TAB:
		return KBD_CODE_TAB;
	case VK_SPACE:
		return KBD_CODE_SPACE;
	case VK_DELETE:
		return KBD_CODE_DELETE;
	case VK_CAPITAL:
		return KBD_CODE_CAPSLOCK;
	case VK_F1:
		return KBD_CODE_F1;
	case VK_F2:
		return KBD_CODE_F2;
	case VK_F3:
		return KBD_CODE_F3;
	case VK_F4:
		return KBD_CODE_F4;
	case VK_F5:
		return KBD_CODE_F5;
	case VK_F6:
		return KBD_CODE_F6;
	case VK_F7:
		return KBD_CODE_F7;
	case VK_F8:
		return KBD_CODE_F8;
	case VK_F9:
		return KBD_CODE_F9;
	case VK_F10:
		return KBD_CODE_F10;
	case VK_F11:
		return KBD_CODE_F11;
	case VK_F12:
		return KBD_CODE_F12;
	case VK_INSERT:
		return KBD_CODE_INSERT;
	case VK_HOME:
		return KBD_CODE_HOME;
	case VK_PRIOR:
		return KBD_CODE_PAGEUP;
	case VK_END:
		return KBD_CODE_END;
	case VK_NEXT:
		return KBD_CODE_PAGEDOWN;
	case VK_RIGHT:
		return KBD_CODE_RIGHT;
	case VK_LEFT:
		return KBD_CODE_LEFT;
	case VK_DOWN:
		return KBD_CODE_DOWN;
	case VK_UP:
		return KBD_CODE_UP;
	case VK_NUMLOCK:
		return KBD_CODE_NUMLOCKCLEAR;
	case VK_DIVIDE:
		return KBD_CODE_KP_DIVIDE;
	case VK_MULTIPLY:
		return KBD_CODE_KP_MULTIPLY;
	case VK_SUBTRACT:
		return KBD_CODE_KP_MINUS;
	case VK_ADD:
		return KBD_CODE_KP_PLUS;
	case VK_SEPARATOR:
		return KBD_CODE_SEPARATOR;
	case VK_DECIMAL:
		return KBD_CODE_KP_PERIOD;
	case VK_NUMPAD0:
		return KBD_CODE_KP_0;
	case VK_NUMPAD1:
		return KBD_CODE_KP_1;
	case VK_NUMPAD2:
		return KBD_CODE_KP_2;
	case VK_NUMPAD3:
		return KBD_CODE_KP_3;
	case VK_NUMPAD4:
		return KBD_CODE_KP_4;
	case VK_NUMPAD5:
		return KBD_CODE_KP_5;
	case VK_NUMPAD6:
		return KBD_CODE_KP_6;
	case VK_NUMPAD7:
		return KBD_CODE_KP_7;
	case VK_NUMPAD8:
		return KBD_CODE_KP_8;
	case VK_NUMPAD9:
		return KBD_CODE_KP_9;
	default:
		return KBD_CODE_UNKNOWN;
	}
}

static uint16_t modifiers(void)
{
	uint16_t value = KBD_MOD_NONE;

	if (GetKeyState(VK_LSHIFT) & 0x8000)
		value |= KBD_MOD_LSHIFT;
	if (GetKeyState(VK_RSHIFT) & 0x8000)
		value |= KBD_MOD_RSHIFT;
	if (GetKeyState(VK_LCONTROL) & 0x8000)
		value |= KBD_MOD_LCTRL;
	if (GetKeyState(VK_RCONTROL) & 0x8000)
		value |= KBD_MOD_RCTRL;
	if (GetKeyState(VK_LMENU) & 0x8000)
		value |= KBD_MOD_LALT;
	if (GetKeyState(VK_RMENU) & 0x8000)
		value |= KBD_MOD_RALT;
	if (GetKeyState(VK_LWIN) & 0x8000)
		value |= KBD_MOD_LGUI;
	if (GetKeyState(VK_RWIN) & 0x8000)
		value |= KBD_MOD_RGUI;
	if (GetKeyState(VK_NUMLOCK) & 1)
		value |= KBD_MOD_NUM;
	if (GetKeyState(VK_CAPITAL) & 1)
		value |= KBD_MOD_CAPS;
	if (GetKeyState(VK_SCROLL) & 1)
		value |= KBD_MOD_SCROLL;

	return value;
}

static uint8_t mouseButtons(WPARAM wParam)
{
	uint8_t value = 0;

	if (wParam & MK_RBUTTON)
		value |= POS_EVT_RIGHT;
	if (wParam & MK_MBUTTON)
		value |= POS_EVT_MIDDLE;
	if (wParam & MK_LBUTTON)
		value |= POS_EVT_LEFT;

	return value;
}

static bool translateMessage(const MSG &message, Event *evt)
{
	if (message.message == WM_DIEGOS_EVENT)
	{
		Event *queued = reinterpret_cast<Event *>(message.lParam);
		if (queued && evt)
		{
			*evt = *queued;
			delete queued;
			return true;
		}
		delete queued;
		return false;
	}

	if (!evt)
		return false;

	switch (message.message)
	{
	case WM_KEYDOWN:
	case WM_SYSKEYDOWN:
		kbd.keyCode = keyCode(message.wParam);
		kbd.modifier = modifiers();
		if (kbd.keyCode == KBD_CODE_UNKNOWN)
			return false;
		evt->setKeyDownEvent(kbd);
		return true;

	case WM_LBUTTONDOWN:
	case WM_MBUTTONDOWN:
	case WM_RBUTTONDOWN:
	case WM_LBUTTONUP:
	case WM_MBUTTONUP:
	case WM_RBUTTONUP:
	case WM_LBUTTONDBLCLK:
	case WM_MBUTTONDBLCLK:
	case WM_RBUTTONDBLCLK:
	{
		const bool pressed = message.message == WM_LBUTTONDOWN || message.message == WM_MBUTTONDOWN ||
				     message.message == WM_RBUTTONDOWN || message.message == WM_LBUTTONDBLCLK ||
				     message.message == WM_MBUTTONDBLCLK || message.message == WM_RBUTTONDBLCLK;
		mouse.x = GET_X_LPARAM(message.lParam);
		mouse.y = GET_Y_LPARAM(message.lParam);
		mouse.xrel = 0;
		mouse.yrel = 0;
		mouse.buttons = mouseButtons(message.wParam);
		mouse.status = pressed ? static_cast<uint8_t>(POS_EVT_PRESSED) : static_cast<uint8_t>(POS_EVT_RELEASED);
		if (message.message == WM_LBUTTONDBLCLK || message.message == WM_MBUTTONDBLCLK ||
			message.message == WM_RBUTTONDBLCLK)
			mouse.status |= POS_EVT_DOUBLE;
		else if (!pressed)
			mouse.status |= POS_EVT_SINGLE;
		evt->setPositionalEvent(mouse);
		return true;
	}

	case WM_MOUSEMOVE:
	{
		const int x = GET_X_LPARAM(message.lParam);
		const int y = GET_Y_LPARAM(message.lParam);
		mouse.xrel = x - mouse.x;
		mouse.yrel = y - mouse.y;
		mouse.x = x;
		mouse.y = y;
		mouse.buttons = mouseButtons(message.wParam);
		mouse.status = mouse.buttons ? static_cast<uint8_t>(POS_EVT_PRESSED | POS_EVT_DRAG) :
				       static_cast<uint8_t>(POS_EVT_DRAG);
		evt->setPositionalEvent(mouse);
		return true;
	}
	default:
		return false;
	}
}

static bool nextMessage(MSG *message, int timeoutms)
{
	if (PeekMessage(message, nullptr, 0, 0, PM_REMOVE))
		return true;

	if (timeoutms == 0)
		return false;
	if (timeoutms < 0)
		return GetMessage(message, nullptr, 0, 0) > 0;

	if (MsgWaitForMultipleObjects(0, nullptr, FALSE, static_cast<DWORD>(timeoutms), QS_ALLINPUT) !=
		WAIT_OBJECT_0)
		return false;

	return PeekMessage(message, nullptr, 0, 0, PM_REMOVE) != FALSE;
}

static void dispatchMessage(const MSG &message)
{
	if (message.message == WM_QUIT)
		return;
	TranslateMessage(&message);
	DispatchMessage(&message);
}
}

ViewEventWIN::ViewEventWIN() : ViewEventManager()
{
}

ViewEventWIN::~ViewEventWIN()
{
}

bool ViewEventWIN::wait(Event *evt, int timeoutms)
{
	MSG message;

	if (!evt)
		return false;

	while (nextMessage(&message, timeoutms))
	{
		if (translateMessage(message, evt))
			return true;
		dispatchMessage(message);
		timeoutms = 0;
	}

	return false;
}

bool ViewEventWIN::poll(void)
{
	MSG message;

	if (!PeekMessage(&message, nullptr, 0, 0, PM_REMOVE))
		return false;

	if (!translateMessage(message, nullptr))
		dispatchMessage(message);

	return true;
}

bool ViewEventWIN::put(Event *evt)
{
	if (!evt || !m_hwnd)
		return false;

	Event *queued = new Event(*evt);
	if (!PostMessage(m_hwnd, WM_DIEGOS_EVENT, 0, reinterpret_cast<LPARAM>(queued)))
	{
		delete queued;
		return false;
	}

	return true;
}