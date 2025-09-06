// This project demonstrates how to set a low-level keyboard hook in Windows
// to understand keyboard input events.

#include <iostream>
#include <windows.h>
HHOOK _hook; // Handle for the keyboard hook

KBDLLHOOKSTRUCT kbdStruct; // Structure to store keyboard event information

LRESULT CALLBACK HookCallback(int nCode, WPARAM wParam, LPARAM LParam) {
	if (nCode >= 0) // If the hook code is valid
	{
		kbdStruct = *((KBDLLHOOKSTRUCT*)LParam); // Get the keyboard event information
		
		BYTE keyState[256] = {}; // Array to hold the state of all keys
		
		wchar_t UnicodeCharacter[3] = {}; // Array to hold the resulting Unicode character
		
		GetKeyState(VK_SHIFT); // Update the state of the Shift key
		GetKeyState(VK_MENU); // Update the state of the Alt key
		GetKeyboardState(keyState); // Get the current state of all keys

		ToUnicodeEx((UINT)kbdStruct.vkCode, kbdStruct.scanCode, keyState, UnicodeCharacter, sizeof(UnicodeCharacter)/sizeof(*UnicodeCharacter) -1, (UINT)kbdStruct.flags, GetKeyboardLayout(0)); // Convert the key event to a Unicode character
		
		switch (wParam) {
			case WM_KEYDOWN: // Key press event
				std::cout << (char)UnicodeCharacter[0] << " pressed Down" << std::endl; // Print the character to the console
				break;
			case WM_KEYUP: // Key release event
				std::cout << (char)UnicodeCharacter[0] << " pressed Up" << std::endl; // Print the character to the console
				break;
		}
	
	}
		return CallNextHookEx(_hook, nCode, wParam, LParam); // Pass the event to the next hook in the chain
}
int main()
{
	_hook = SetWindowsHookEx(WH_KEYBOARD_LL, HookCallback, NULL, 0); // Set the low-level keyboard hook

	MSG msg;

	while(GetMessage(&msg, 0, 0, 0)) // Message loop to keep the hook active
	{
		PeekMessage(&msg, 0, 0, 0,0x0001);

	}


	return 0;
}

