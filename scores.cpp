#include "scores.hpp"
#include <iostream>

namespace connect4 {

// При заполнении массива удваиваем его размер, чтобы реже копировать записи.
// Массив фиксированного размера нельзя расширить на месте. Создаём больший,
// переносим заполненные записи и только после этого освобождаем прежнюю память.
void growScores(Scores& scores) {
    // При первой победе выделяем восемь мест. Следующие размеры — 16, 32, 64 и так далее.
    std::size_t newCapacity = 8;
    if (scores.capacity > 0) {
        newCapacity = scores.capacity * 2;
    }

    // new[] создаёт массив из newCapacity записей и возвращает адрес первой.
    Score* largerArray = new Score[newCapacity];
    for (std::size_t index = 0; index < scores.count; ++index) {
        // swap меняет строки местами. Имя переходит в новый массив, а в старом
        // остаётся пустая строка. Число побед переносим отдельным присваиванием.
        largerArray[index].name.swap(scores.players[index].name);
        largerArray[index].wins = scores.players[index].wins;
    }
    // Все данные перенесены. После удаления старого массива сразу сохраняем новый адрес.
    // Число игроков count при расширении остаётся прежним.
    delete[] scores.players;
    scores.players = largerArray;
    scores.capacity = newCapacity;
}

// Игрок с большим счётом стоит выше. При равенстве сравниваем имена по правилам std::string.
bool comesBefore(const Score& player, const Score& other) {
    if (player.wins == other.wins) {
        return player.name < other.name;
    }
    return player.wins > other.wins;
}

// Обычная победа добавляет одно очко. При загрузке старого файла points может
// содержать сразу несколько побед. Ссылка Scores& позволяет менять исходную таблицу.
void recordWin(Scores& scores, const std::string& name, unsigned long long points) {
    // Ищем имя по всем занятым позициям. Рейтинг отсортирован по победам,
    // поэтому по одному имени нельзя заранее определить его место.
    std::size_t position = 0;
    while (position < scores.count) {
        if (scores.players[position].name == name) {
            break;
        }
        ++position;
    }

    // Дошли до конца без совпадения. Индекс count станет местом новой записи.
    // Перед записью проверяем, есть ли для неё свободная ячейка.
    if (position == scores.count) {
        if (scores.count == scores.capacity) {
            growScores(scores);
        }
        scores.players[position].name = name;
        scores.players[position].wins = 0;
        ++scores.count;
    }

    // Запоминаем запись отдельно, потому что при сдвиге соседей её ячейка будет перезаписана.
    Score winner = scores.players[position];
    winner.wins += points;
    // При переполнении счётчик станет меньше прежнего.
    if (winner.wins < scores.players[position].wins) {
        throw "Слишком большое число побед.";
    }

    // Сдвигаем вниз только тех игроков, которых обогнал победитель.
    // Сначала проверяем position > 0. У первого игрока нет соседа сверху,
    // а для беззнакового индекса вычитание единицы из нуля даст очень большое число.
    while (position > 0 && comesBefore(winner, scores.players[position - 1])) {
        scores.players[position] = scores.players[position - 1];
        --position;
    }
    // Например, при подъёме с места 3 на место 1 бывшие лидеры займут места 2 и 3.
    scores.players[position] = winner;
}

// Записи уже упорядочены при начислении побед. Печатаем только заполненную часть массива.
void showScores(const Scores& scores) {
    std::cout << "Рейтинг по числу побед\n";
    if (scores.count == 0) {
        std::cout << "Пока нет победителей.\n";
    }
    for (std::size_t index = 0; index < scores.count; ++index) {
        const Score& player = scores.players[index];
        std::cout << player.name << " — " << player.wins << '\n';
    }
}

} // namespace connect4
