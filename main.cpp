#include "console.hpp"
#include <iostream>

// С этой функции начинается выполнение программы. Код 0 сообщает об обычном выходе.
// Если чтение или запись завершились ошибкой, catch выводит сообщение и возвращает 1.
int main() {
    try {
        connect4::run();
        return 0;
    } catch (const char* message) {
        std::cerr << "Игра остановлена. " << message << '\n';
        return 1;
    }
}
