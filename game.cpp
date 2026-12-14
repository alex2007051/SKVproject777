#include "game.hpp"

namespace connect4 {

// Остаток от деления на 2 равен 0 при чётном числе ходов и 1 при нечётном.
// Например, после трёх ходов очередь у O. const Game& позволяет читать игру без копирования.
int currentPlayer(const Game& game) {
    return game.moves % 2;
}

// Партия заканчивается при победе или заполнении всех 42 клеток.
// Последний ход может принести победу, поэтому при выводе результата отдельно проверяем won.
bool isFinished(const Game& game) {
    return game.won || game.moves == rows * columns;
}

// Проверка одной линии. rowStep и columnStep задают смещение на одну клетку.
// Например, шаг (1, -1) ведёт на строку ниже и на столбец левее.
bool hasFour(const Game& game, int row, int column, int rowStep, int columnStep) {
    char token = game.board[row][column];
    // Первая фишка уже найдена. Проверяем ещё три клетки подряд.
    for (int step = 1; step <= 3; ++step) {
        row += rowStep;
        column += columnStep;
        // Проверяем координаты до обращения к массиву. На краю поля линия может закончиться раньше.
        if (row < 0 || row >= rows || column < 0 || column >= columns) {
            return false;
        }
        // Чужая фишка или пустая клетка прерывает цепочку.
        if (game.board[row][column] != token) {
            return false;
        }
    }
    return true;
}

// Каждая занятая клетка может быть началом выигрышной линии.
// Обратные направления уже учтены, поскольку мы перебираем все возможные начала.
bool hasWinner(const Game& game) {
    for (int row = 0; row < rows; ++row) {
        for (int column = 0; column < columns; ++column) {
            if (game.board[row][column] == 0) {
                continue;
            }
            // Нулевой шаг оставляет координату на месте. Знак второго шага задаёт сторону диагонали.
            bool horizontal = hasFour(game, row, column, 0, 1);
            bool vertical = hasFour(game, row, column, 1, 0);
            bool diagonalRight = hasFour(game, row, column, 1, 1);
            bool diagonalLeft = hasFour(game, row, column, 1, -1);
            if (horizontal || vertical || diagonalRight || diagonalLeft) {
                return true;
            }
        }
    }
    return false;
}

// Возвращаем true, если удалось поставить фишку. При полном столбце цикл
// дойдёт до верхней строки и функция вернёт false без изменения поля.
bool dropToken(Game& game, int column) {
    if (column < 0 || column >= columns || isFinished(game)) {
        return false;
    }

    // Идём от дна вверх, чтобы фишка легла на первую свободную клетку.
    for (int row = rows - 1; row >= 0; --row) {
        if (game.board[row][column] == 0) {
            int player = currentPlayer(game);
            // Выбираем фишку до увеличения moves, иначе ход достанется сопернику.
            game.board[row][column] = tokens[player];
            ++game.moves;
            game.won = hasWinner(game);
            return true;
        }
    }
    return false;
}

} // namespace connect4
