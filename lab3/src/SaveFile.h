#ifndef SAVE_FILE_H_
#define SAVE_FILE_H_

#include <cstdint>
#include <string>

// Файл сохранения на диске
class SaveFile {
 public:
	explicit SaveFile(std::string path);

	const std::string& GetPath() const;
	// Бросает std::runtime_error, если записать не удалось
	void Write(const std::string& content) const;
	// Бросает std::runtime_error, если файла нет или сумма не сходится
	std::string Read() const;

 private:
	static constexpr const char* kChecksumLabel = "checksum ";

	std::uint32_t CalculateChecksum(const std::string& content) const;

	std::string path_;
};

#endif  // SAVE_FILE_H_
