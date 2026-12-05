#include "game.h"
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Отрисовка Фонариков
void render_matrix(uint16_t mask, uint8_t cursor, bool show_cursor) {
  for (uint16_t i = 0; i < LED_COUNT; i++) {
    char sym = (mask & (1U << i)) ? '#' : '.';
    if (show_cursor && i == cursor) {
      printf("[%c]", sym);
    } else {
      printf(" %c ", sym);
    }
    // Тут ставим [] чтоб курсор был виден
    if ((i + 1) % 3 == 0) {
      printf("\n");
    }
  }
}

int main(void) {
  srand((unsigned int)time(NULL));

  Game game;
  game_reset(&game);

  //    'd' -> game_move_horiz(&game)
  //    's' -> game_move_vert(&game)
  //    't' -> game_toggle_led(&game)
  //    'r' -> game_reset(&game)
  //    'e' -> проверка через game_check_win(&game):
  //    'q' -> выход из цикла
  while (1) {
    char cmd;
    render_matrix(game.target_mask, 0, false);
    render_matrix(game.selected_mask, game.cursor, true);

    if (scanf(" %c", &cmd) == 1) {
      switch (cmd) {
      case 'd':
        game_move_horiz(&game);
        break;
      case 's':
        game_move_vert(&game);
        break;
      case 't':
        game_toggle_led(&game);
        break;
      case 'r':
        game_reset(&game);
        break;
      case 'e':
        if (game_check_win(&game)) {
          game.wins++;
          printf("Верно! Побед: %u/3\n", game.wins);
          render_matrix(ALL_LEDS_MASK, 0, false);

          if (game.wins == 3) {
            printf("Победа! Игра пройдена.\n");
            return 0;
          }
          game_new_round(&game);
        } else {
          printf("Неверно! Сброс.\n");
          render_matrix(ALL_LEDS_MASK, 0, false);
          game_reset(&game);
        }
        break;

      case 'q':
        return 0;
        break;

      default:
        printf("Не та кнопка");
        break;
      }
    }
  }
  return 0;
}
