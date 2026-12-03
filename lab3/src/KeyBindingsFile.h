#ifndef KEY_BINDINGS_FILE_H_
#define KEY_BINDINGS_FILE_H_

#include <map>
#include <string>

#include "KeyBindings.h"

// Загружает управление из файла
class KeyBindingsFile {
 public:
	explicit KeyBindingsFile(const std::string& path);

	const KeyBindings& GetBindings() const;
	bool HasWarning() const;
	const std::string& GetWarning() const;

 private:
	std::map<InputAction, char> ReadKeys(const std::string& path) const;

	KeyBindings bindings_;
	std::string warning_;
};

#endif  // KEY_BINDINGS_FILE_H_
