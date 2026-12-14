#include "session.hpp"

namespace connect4 {

// Обновляем данные одной партии. Общая таблица побед хранится отдельно в state.scores.
void startGame(State& state, const Names& names) {
    state.game = Game{};
    state.game.names = names;
    state.active = true;
}

// Этой функцией пользуются и консоль, и загрузка из файла. Она проверяет ход
// и начисляет победу. Записью в файл занимается вызывающий код, чтобы при загрузке
// каждый старый ход не добавлялся в журнал повторно.
bool applyMove(State& state, int column) {
    if (!state.active) {
        return false;
    }

    // game — короткое имя для той же партии. Изменения через ссылку сразу видны в state.
    Game& game = state.game;
    // После хода очередь перейдёт к сопернику.
    int player = currentPlayer(game);
    if (!dropToken(game, column)) {
        return false;
    }

    // При ничьей счёт игроков не меняется.
    if (game.won) {
        recordWin(state.scores, game.names.player[player]);
    }
    if (isFinished(game)) {
        state.active = false;
    }
    return true;
}

} // namespace connect4
