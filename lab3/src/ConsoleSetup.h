#ifndef CONSOLE_SETUP_H_
#define CONSOLE_SETUP_H_

// Настройка консоли перед запуском: UTF-8 для русского текста
// и поддержка цветов (ANSI-последовательностей) в Windows
class ConsoleSetup {
 public:
	void Configure() const;

 private:
	// ENABLE_VIRTUAL_TERMINAL_PROCESSING есть не во всех версиях MinGW
	static constexpr unsigned long kEnableVirtualTerminalProcessing = 0x0004;
};

#endif  // CONSOLE_SETUP_H_
