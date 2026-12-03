#include "ConsoleSetup.h"
#include "Game.h"

int main() {
	ConsoleSetup console;
	console.Configure();

	Game game(15, 15);
	game.Run();
	return 0;
}
