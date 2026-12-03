#include "SaveFile.h"

#include <cstdio>
#include <fstream>
#include <sstream>
#include <stdexcept>
#include <utility>

SaveFile::SaveFile(std::string path) : path_(std::move(path)) {}

const std::string& SaveFile::GetPath() const {
	return path_;
}

void SaveFile::Write(const std::string& content) const {
	// Сначала пишем во временный файл, чтобы при сбое не испортить
	// предыдущее сохранение
	std::string temporary_path = path_ + ".tmp";
	{
		std::ofstream file(temporary_path, std::ios::binary | std::ios::trunc);
		file << content << kChecksumLabel << CalculateChecksum(content) << '\n';
		if (!file) {
			throw std::runtime_error("не удалось записать файл " + temporary_path);
		}
	}
	std::remove(path_.c_str());
	if (std::rename(temporary_path.c_str(), path_.c_str()) != 0) {
		throw std::runtime_error("не удалось записать файл " + path_);
	}
}

std::string SaveFile::Read() const {
	std::ifstream file(path_, std::ios::binary);
	if (!file.is_open()) {
		throw std::runtime_error("файл сохранения " + path_ + " не найден");
	}
	std::stringstream buffer;
	buffer << file.rdbuf();
	std::string text = buffer.str();
	std::size_t label_position = text.rfind(kChecksumLabel);
	if (label_position == std::string::npos) {
		throw std::runtime_error("в файле сохранения нет контрольной суммы");
	}
	std::string content = text.substr(0, label_position);
	std::istringstream checksum_text(
		text.substr(label_position + std::string(kChecksumLabel).size()));
	std::uint32_t stored_checksum = 0;
	if (!(checksum_text >> stored_checksum) ||
		stored_checksum != CalculateChecksum(content)) {
		throw std::runtime_error("файл сохранения повреждён (не сходится контрольная сумма)");
	}
	return content;
}

std::uint32_t SaveFile::CalculateChecksum(const std::string& content) const {
	// FNV-1a: простой хеш, меняющийся при изменении любого символа
	std::uint32_t hash = 2166136261u;
	for (char symbol : content) {
		hash ^= static_cast<unsigned char>(symbol);
		hash *= 16777619u;
	}
	return hash;
}
