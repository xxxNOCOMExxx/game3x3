#include <assert.h>
#include <stdbool.h>
#include <stdint.h>
#include <stdio.h>

// TODO 1: Зажечь светодиод на позиции `pos` (0..8), не трогая остальные.
// Используй побитовое ИЛИ (`|`) и сдвиг (`1U << pos`).
uint16_t led_on(uint16_t mask, uint8_t pos) {
  // Твой код здесь
  return mask;
}

// TODO 2: Потушить светодиод на позиции `pos` (0..8), не трогая остальные.
// Используй побитовое И (`&`) и инверсию (`~`).
uint16_t led_off(uint16_t mask, uint8_t pos) {
  // Твой код здесь
  return mask;
}

// TODO 3: Переключить состояние светодиода на позиции `pos`
// (если горел — потушить, если был выключен — зажечь).
// Используй исключающее ИЛИ (`^`).
uint16_t led_toggle(uint16_t mask, uint8_t pos) {
  // Твой код здесь
  return mask;
}

// TODO 4: Проверить, горит ли светодиод на позиции `pos`.
// Верни `true`, если бит равен 1, и `false`, если 0.
bool is_led_on(uint16_t mask, uint8_t pos) {
  // Твой код здесь
  return false;
}

// TODO 5 (со звездочкой): Посчитать, сколько всего светодиодов горит в маске
// (проверяем биты с 0 по 8 в цикле с помощью `is_led_on` или `&`).
// Это пригодится, чтобы не давать игроку выбрать больше 3 диодов.
uint8_t count_active_leds(uint16_t mask) {
  // Твой код здесь
  return 0;
}

int main(void) {
  uint16_t panel = 0; // Все 9 диодов выключены

  // Тест 1: Включаем диоды 0, 4 (центр) и 8
  panel = led_on(panel, 0);
  panel = led_on(panel, 4);
  panel = led_on(panel, 8);
  assert(panel == 0x0111); // В двоичном виде: 1 0001 0001
  assert(is_led_on(panel, 4) == true);
  assert(is_led_on(panel, 1) == false);

  // Тест 2: Повторное включение уже горящего диода ничего не меняет
  panel = led_on(panel, 4);
  assert(panel == 0x0111);

  // Тест 3: Выключаем центральный диод (4)
  panel = led_off(panel, 4);
  assert(panel == 0x0101); // В двоичном виде: 1 0000 0001
  assert(is_led_on(panel, 4) == false);

  // Тест 4: Переключаем (toggle) диод 2 (был 0 -> станет 1) и диод 0 (был 1 ->
  // станет 0)
  panel = led_toggle(panel, 2);
  panel = led_toggle(panel, 0);
  assert(panel == 0x0104); // Горят диоды 2 и 8

  // Тест 5: Подсчет горящих светодиодов
  assert(count_active_leds(0x0000) == 0);
  assert(count_active_leds(panel) == 2);
  assert(count_active_leds(0x01FF) == 9); // Все 9 диодов

  printf("All bitwise tests passed! Ready to build the 3x3 game.\n");
  return 0;
}
