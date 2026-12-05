#ifndef GAME_H
#define GAME_H

#include <stdbool.h>
#include <stdint.h>

#define LED_COUNT 9
#define ALL_LEDS_MASK 0x01FF // 9 единиц подряд

typedef struct {
  uint16_t target_mask;   // Загаданные 3 светодиода
  uint16_t selected_mask; // Выбранные игроком светодиоды
  uint8_t cursor;         // Текущая позиция курсора (0..8)
  uint8_t wins;           // Количество побед подряд (0..3)
} Game;

// Сброс игры в начальное состояние (кнопка РЕСЕТ)
void game_reset(Game *g);

// Генерация новой случайной комбинации из 3 разных светодиодов
void game_new_round(Game *g);

// Движение курсора (циклический перенос по сетке 3x3)
void game_move_horiz(Game *g);
void game_move_vert(Game *g);

// Включить или выключить светодиод под курсором (операция ^)
void game_toggle_led(Game *g);

// Проверка, совпадает ли выбор игрока с загаданной маской
bool game_check_win(const Game *g);

#endif // GAME_H
