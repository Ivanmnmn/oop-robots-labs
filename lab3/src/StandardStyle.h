#ifndef STANDARD_STYLE_H_
#define STANDARD_STYLE_H_

#include <string>

#include "CellStyleTable.h"

// Стандартная визуализация: символы и подсветка как в ЛР2
class StandardStyle : public CellStyleTable {
 public:
	StandardStyle();

	// У стандартного стиля предупреждений не бывает (общий вид со стилем
	// из файла, чтобы визуализацию можно было подставить в шаблон)
	bool HasWarning() const;
	const std::string& GetWarning() const;

 private:
	std::string warning_;
};

#endif  // STANDARD_STYLE_H_
