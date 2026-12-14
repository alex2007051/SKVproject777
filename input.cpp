#include "input.hpp"

namespace connect4 {

// Убираем пробелы, табуляцию и возврат каретки только по краям.
// Пробелы внутри имени, например «Анна Петрова», сохраняются.
std::string trim(const std::string& value) {
    std::size_t first = value.find_first_not_of(" \t\r");
    // npos означает, что поиск не нашёл ни одного подходящего символа.
    if (first == std::string::npos) {
        return "";
    }
    std::size_t last = value.find_last_not_of(" \t\r");
    // Второй аргумент substr задаёт длину. Прибавляем 1, чтобы включить последний символ.
    return value.substr(first, last - first + 1);
}

// Проверка общая для клавиатуры и файла. size() считает байты, поэтому для русских
// букв в UTF-8 ограничение в 100 байт обычно соответствует 50 буквам.
bool validName(const std::string& name) {
    if (name.empty() || name.size() > 100 || trim(name) != name) {
        return false;
    }
    // Команды выхода и возврата в меню зарезервированы.
    if (name == "/q" || name == "/m") {
        return false;
    }
    // Табуляция разделяет имена в файле, а другие управляющие коды мешают выводу.
    for (unsigned char byte : name) {
        if (byte < 32 || byte == 127) {
            return false;
        }
    }
    return true;
}

} // namespace connect4
