#include "ConsoleSetup.h"

#include <clocale>

#ifdef _WIN32
#include <windows.h>
#endif

void ConsoleSetup::Configure() const {
	std::setlocale(LC_ALL, ".UTF8");
#ifdef _WIN32
	SetConsoleOutputCP(CP_UTF8);
	SetConsoleCP(CP_UTF8);
	HANDLE output = GetStdHandle(STD_OUTPUT_HANDLE);
	DWORD mode = 0;
	if (GetConsoleMode(output, &mode)) {
		SetConsoleMode(output, mode | kEnableVirtualTerminalProcessing);
	}
#endif
}
