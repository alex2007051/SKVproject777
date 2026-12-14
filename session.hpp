// При сборке одного .cpp этот заголовок подключается только один раз.
#pragma once
#include "game.hpp"
#include "scores.hpp"

namespace connect4 {

// Состояние программы существует всё время, пока работает меню.
// active означает, что партию можно продолжить даже после выхода из неё через /m.
struct State {
    Game game;
    bool active = false;
    Scores scores;
};

// Обновляем данные одной партии. Общая таблица побед хранится отдельно в state.scores.
void startGame(State& state, const Names& names);

// Этой функцией пользуются и консоль, и загрузка из файла. Она проверяет ход
// и начисляет победу. Записью в файл занимается вызывающий код, чтобы при загрузке
// каждый старый ход не добавлялся в журнал повторно.
bool applyMove(State& state, int column);

} // namespace connect4
