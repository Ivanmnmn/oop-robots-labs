#include "Game.h"
#include <clocale>

#ifdef _WIN32
#include <windows.h>
#endif

int main() {
	std::setlocale(LC_ALL, ".UTF8");

#ifdef _WIN32
	SetConsoleOutputCP(CP_UTF8);
	SetConsoleCP(CP_UTF8);
#endif

	Game game(15, 15);
	game.Run();
	return 0;
}