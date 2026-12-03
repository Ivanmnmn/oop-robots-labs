#include "ApplicationLauncher.h"
#include "ConsoleSetup.h"
#include "FileStyle.h"
#include "SplitFileLogSink.h"

int main() {
	ConsoleSetup console;
	console.Configure();

	ApplicationLauncher<FileStyle, SplitFileLogSink> launcher;
	launcher.Run();
	return 0;
}
