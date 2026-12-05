#include "game.h"
#include <assert.h>
#include <stdint.h>
#include <stdlib.h>

// Вспомогательная функция (видна только внутри game.c):
// Должна сгенерировать маску ровно из 3 разных случайных битов (0..8).
static uint16_t generate_random_mask(void) {
  uint16_t mask = 0; // Переменная которая будет отвечать за горящие лампы
  int count = 0;
  // Этот цикл отвечает за то, чтоб цифры не были одинаковыми
  while (count < 3) {
    int pos = rand() % LED_COUNT;
    uint16_t bit = (uint16_t)(1U << pos); // Инициализируем бит
    if ((mask & bit) ==
        0) { // Проверка на повторение биты p.s. знак & это логическое умножение
      mask |= bit; // | - логическое суммирование
      count++;
    }
  }
  return mask;
}

void game_new_round(Game *g) {
  // Новый раунд
  g->selected_mask = 0;
  g->cursor = 0;
  g->target_mask = generate_random_mask();
}

void game_reset(Game *g) {
  // Кнопка рестарта игры
  g->wins = 0;
  game_new_round(g);
}

void game_move_horiz(Game *g) {
  //     Контроль курсора по горизантали
  g->cursor = (g->cursor / 3) * 3 + (g->cursor + 1) % 3;
  assert(g->cursor < LED_COUNT);
}

void game_move_vert(Game *g) {
  // Контроль курсора по вертикали
  g->cursor = (g->cursor + 3) % LED_COUNT;
  assert(g->cursor < LED_COUNT);
}

void game_toggle_led(Game *g) {
  //  Кнопка выбора горящей лапмы
  g->selected_mask ^= (uint16_t)(1U << g->cursor);
}

bool game_check_win(const Game *g) {
  // Проаерка на победу
  if (g->target_mask == g->selected_mask)
    return true;
  return false;
}
