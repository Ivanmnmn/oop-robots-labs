#ifndef TOKEN_READER_H_
#define TOKEN_READER_H_

#include <istream>
#include <string>

// Чтение сохранения по словам с проверкой каждого значения
class TokenReader {
 public:
	explicit TokenReader(std::istream& input);

	void Expect(const std::string& word);
	int ReadInt(const std::string& what, int min_value, int max_value);
	bool ReadBool(const std::string& what);
	// После всех данных в сохранении ничего не должно остаться
	void ExpectEnd();

 private:
	std::istream& input_;
};

#endif  // TOKEN_READER_H_
