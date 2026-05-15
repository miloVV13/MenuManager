# Arduino Menu System

Многоплатформенная библиотека навигационного меню для Arduino-совместимых микроконтроллеров. Поддерживает три платформы, три дисплея и два типа ввода — выбор делается на уровне компиляции без изменения кода.

---

## Возможности

- Иерархическое меню произвольной глубины
- Редактирование IP-адреса, целого числа и строки прямо в меню
- Три дисплея: Serial (отладка), SSD1306 OLED, LCD 16×2 по I2C
- Два устройства ввода: аналоговый джойстик, роторный энкодер с длинным нажатием
- Три платформы: Arduino Uno/Nano, ESP32, Raspberry Pi Pico
- 18 готовых окружений PlatformIO — выбирается через имя environment
- Библиотечный API: `MenuManager_Init()` / `MenuManager_Update()` не занимают `setup()`/`loop()`
- Callback-система: любой пункт меню ACTION может вызвать пользовательскую функцию

---

## Структура файлов

```
src/
├── main.cpp          — точка входа (setup/loop), пользовательский код
├── config.h          — пины, I2C-адреса, константы дисплеев
│
├── MenuTypes.h       — структуры Config, MenuItem; типы пунктов меню
├── MenuData.h        — начальные значения cfg и таблица меню menu_table[]
├── MenuUtils.h       — extern cfg/menu_table + вспомогательные функции
├── MenuManager.h     — публичный API и extern-состояние навигации
├── MenuManager.cpp   — вся логика: навигация, редактирование, диспетчер
│
├── InputKey.h        — выбор бэкенда ввода по INPUT_DEVICE
├── JeyKey.h          — реализация джойстика
├── EncKey.h          — реализация энкодера (ISR + длинное нажатие)
├── SerialKey.h       — реализация ввода через Serial (WASD + Enter)
│
├── Display.h         — выбор бэкенда дисплея по DISPLAY_DEVICE
├── SerialDisp.h      — вывод через Serial (отладка)
├── SSD1306Disp.h     — OLED 128×32 или 128×64 через U8g2
└── LCDDisp.h         — LCD 16×2 (или другой) через LiquidCrystal_I2C
```

> `MenuData.h` включается **только** из `MenuManager.cpp` — это предотвращает ошибку множественного определения переменных.

---

## Матрица окружений

Имя окружения строится по шаблону: **`платформа_дисплей_ввод`**

| Платформа | Дисплей   | Джойстик              | Энкодер               | Serial ввод          |
|-----------|-----------|-----------------------|-----------------------|----------------------|
| arduino   | serial    | `arduino_serial_joy`  | `arduino_serial_enc`  | `arduino_serial_ser` |
| arduino   | ssd1306   | `arduino_ssd1306_joy` | `arduino_ssd1306_enc` | `arduino_ssd1306_ser`|
| arduino   | lcd       | `arduino_lcd_joy`     | `arduino_lcd_enc`     | `arduino_lcd_ser`    |
| esp32     | serial    | `esp32_serial_joy`    | `esp32_serial_enc`    | `esp32_serial_ser`   |
| esp32     | ssd1306   | `esp32_ssd1306_joy`   | `esp32_ssd1306_enc`   | `esp32_ssd1306_ser`  |
| esp32     | lcd       | `esp32_lcd_joy`       | `esp32_lcd_enc`       | `esp32_lcd_ser`      |
| pico      | serial    | `pico_serial_joy`     | `pico_serial_enc`     | `pico_serial_ser`    |
| pico      | ssd1306   | `pico_ssd1306_joy`    | `pico_ssd1306_enc`    | `pico_ssd1306_ser`   |
| pico      | lcd       | `pico_lcd_joy`        | `pico_lcd_enc`        | `pico_lcd_ser`       |

Выбрать окружение в PlatformIO:
- **VS Code**: в статус-баре снизу кликнуть на текущее окружение
- **CLI**: `pio run -e pico_lcd_enc`

---

## Подключение оборудования

### Пины по платформам

| Сигнал      | Arduino Uno | ESP32 | Raspberry Pi Pico |
|-------------|-------------|-------|-------------------|
| ENC_S1      | D2          | 18    | GP10              |
| ENC_S2      | D4          | 19    | GP11              |
| ENC_KEY     | D5          | 23    | GP12              |
| J_SW        | D2          | 23    | GP12              |
| J_VRX       | A1          | 34    | GP26 (ADC0)       |
| J_VRY       | A0          | 35    | GP27 (ADC1)       |
| I2C_SDA     | A4          | 21    | GP4               |
| I2C_SCL     | A5          | 22    | GP5               |

> **Важно для Pico + джойстик**: питайте джойстик от **3.3V**, а не от 5V. Pico имеет 3.3V референс АЦП — при питании от 5V центральное положение будет читаться неверно (~780 вместо ~512).

### I2C-адреса по умолчанию

| Устройство | Адрес  | Определено в  |
|------------|--------|---------------|
| LCD        | 0x27   | `config.h`    |
| SSD1306    | 0x3C   | `config.h`    |

### Размер SSD1306

По умолчанию используется дисплей 128×32. Для 128×64 измените в `config.h`:

```cpp
#define SSD1306_HEIGHT 64
```

---

## Управление

### Джойстик

| Действие               | Команда |
|------------------------|---------|
| Вверх                  | `U`     |
| Вниз                   | `D`     |
| Назад / выход из поля  | `L`     |
| Вправо (редактор)      | `R`     |
| Выбор / подтверждение  | `S`     |

### Энкодер

| Действие               | Команда                  |
|------------------------|--------------------------|
| CW (по часовой)        | `U` — вверх по меню      |
| CCW (против часовой)   | `D` — вниз по меню       |
| Короткое нажатие       | `S` — выбор / след. поле |
| Длинное нажатие (>600 мс) | `L` — назад / выход   |

Порог длинного нажатия задаётся в `config.h`:

### Serial (клавиатура ПК)

Управление через Serial Monitor. Отправляйте символы с переводом строки (`\n`).

| Клавиша       | Действие                        |
|---------------|---------------------------------|
| `W` / `w`     | Вверх по меню                   |
| `S` / `s`     | Вниз по меню                    |
| `A` / `a`     | Назад / выход из редактора      |
| `D` / `d`     | Вправо (след. поле в редакторе) |
| `Enter` / пробел | Выбор / подтверждение        |

> Убедитесь, что `Serial.begin()` вызывается в `setup()` до `MenuManager_Init()`. Режим "No line ending" в мониторе не подходит — используйте "Newline" или "Both NL & CR".

Порог длинного нажатия (только для энкодера) задаётся в `config.h`:
```cpp
#define ENC_LONG_PRESS_MS 600
```

---

## Типы пунктов меню

| Константа           | Поведение при выборе                          |
|---------------------|-----------------------------------------------|
| `MENU_TYPE_ACTION`  | Переход в подменю или вызов `on_select()`     |
| `MENU_TYPE_EDIT_IP` | Открывает редактор IP-адреса (4 октета)       |
| `MENU_TYPE_EDIT_INT`| Открывает редактор целого числа (0–65535)     |
| `MENU_TYPE_EDIT_STR`| Открывает редактор строки (ASCII, до 31 символа) |
| `MENU_TYPE_BACK`    | Возврат в родительское меню                  |

---

## Структура данных

### Config

Определена в `MenuTypes.h`. Содержит все редактируемые через меню поля:

```cpp
struct Config {
    IPField  ip;    // uint8_t v[4] + uint8_t cur (текущий октет)
    IntField port;  // int v
    StrField name;  // char v[MAX_STR_VALUE] + uint8_t cur
};
```

Начальные значения задаются в `MenuData.h`:

```cpp
Config cfg = {
    {{192, 168, 1, 100}, 0},
    {8080},
    {"miloVV", 0}
};
```

### MenuItem

```cpp
struct MenuItem {
    const char* label;        // отображаемое имя
    uint16_t    id;           // уникальный ID
    uint16_t    parent_id;    // ID родителя (NAN_ID = нет)
    uint16_t    first_child;  // ID первого дочернего (NAN_ID = нет)
    uint16_t    next_sibling; // ID следующего соседа (NAN_ID = нет)
    uint8_t     type;         // MENU_TYPE_*
    uint8_t     edit_id;      // 0=ip, 1=port, 2=name; 255 если не редактор
    void        (*on_select)(); // колбэк для ACTION (nullptr = ничего)
};
```

`NAN_ID = 65535` — специальный маркер «нет ссылки».

---

## Добавление пунктов в меню

Таблица меню находится в `MenuData.h`. Каждый пункт — одна строка:

```cpp
MenuItem menu_table[] = {
    // label,       id,  parent,  child,   next,    type,               edit_id, on_select
    {"Main Menu",   0,   NAN_ID,  1,       NAN_ID,  MENU_TYPE_ACTION,   255,     nullptr},
        {"Settings",1,   0,       5,       2,       MENU_TYPE_ACTION,   255,     nullptr},
            {"IP",  5,   1,       NAN_ID,  6,       MENU_TYPE_EDIT_IP,  0,       nullptr},
            {"Port",6,   1,       NAN_ID,  NAN_ID,  MENU_TYPE_EDIT_INT, 1,       nullptr},
};
```

Правила:
- `id` — произвольное уникальное `uint16_t` (не `65535`)
- Порядок строк в массиве не важен — навигация идёт по `first_child` / `next_sibling`
- У корневого меню `parent_id = NAN_ID`
- Последний ребёнок в списке имеет `next_sibling = NAN_ID`
- Пункт `MENU_TYPE_BACK` — возврат к родителю; `edit_id = 255`, `on_select = nullptr`

---

## Callback для ACTION-пунктов

Если у пункта `MENU_TYPE_ACTION` нет дочерних (`first_child = NAN_ID`), при выборе вызывается `on_select`. Чтобы подключить свою функцию:

**1. Определите функцию в `main.cpp`:**

```cpp
void on_save() {
    // сохранить cfg в EEPROM, отправить по сети и т.д.
    // cfg доступен через #include "MenuUtils.h"
}
```

**2. Объявите её в `MenuData.h`:**

```cpp
extern void on_save();
```

**3. Укажите в таблице меню:**

```cpp
{"Save", 4, 0, NAN_ID, NAN_ID, MENU_TYPE_ACTION, 255, on_save},
```

---

## Добавление нового редактируемого поля

Пример: добавить поле `timeout` типа `int`.

**1. Добавить в структуру `Config` (`MenuTypes.h`):**

```cpp
struct Config {
    IPField  ip;
    IntField port;
    StrField name;
    IntField timeout;  // новое поле
};
```

**2. Задать начальное значение (`MenuData.h`):**

```cpp
Config cfg = {
    {{192, 168, 1, 100}, 0},
    {8080},
    {"miloVV", 0},
    {30}             // timeout
};
```

**3. Подключить редактор.** Для `MENU_TYPE_EDIT_INT` сейчас жёстко привязан `cfg.port`. Чтобы добавить второй `int`, нужно расширить `switch` в `process_edit_input()` в `MenuManager.cpp` и в `ShowEditScreen()` в файлах дисплея.

> Текущая архитектура поддерживает по одному полю каждого типа. Расширение на несколько полей требует изменения `edit_id` в `process_edit_input`.

---

## API

```cpp
// main.cpp
#include "MenuManager.h"

void setup() {
    MenuManager_Init();   // инициализирует дисплей и ввод
}

void loop() {
    MenuManager_Update(); // опрашивает ввод, перерисовывает при необходимости
    // ваш код здесь
}
```

### Глобальное состояние (extern из MenuManager.h)

| Переменная     | Тип      | Описание                              |
|----------------|----------|---------------------------------------|
| `current_menu` | uint16_t | ID текущего открытого меню            |
| `menu_cursor`  | uint8_t  | Позиция курсора в текущем меню        |
| `in_edit_mode` | bool     | true — открыт редактор поля           |
| `needs_redraw` | bool     | Установи в true для принудительной перерисовки |

---

## Зависимости

| Окружение        | Библиотека                                       |
|------------------|--------------------------------------------------|
| `*_ssd1306_*`    | `olikraus/U8g2 @ ^2.35.19`                      |
| `*_lcd_*`        | `marcoschwartz/LiquidCrystal_I2C @ ^1.1.4`       |
| `*_serial_*`     | не требуется (только стандартный Arduino Serial) |

Библиотеки указаны в `platformio.ini` и устанавливаются автоматически.

---

## Известные особенности

- **LiquidCrystal_I2C на Pico**: библиотека использует устаревший синтаксис `B00000001`. Предупреждения подавлены флагом `-Wno-deprecated-declarations` в `platformio.ini`.
- **Pico I2C**: arduino-pico не поддерживает `Wire.begin(sda, scl)`. Используется `Wire.setSDA()` / `Wire.setSCL()` до `Wire.begin()` — это инкапсулировано в макрос `WIRE_BEGIN()` в `config.h`.
- **Джойстик на Pico**: питайте от 3.3V. При 5V питании АЦП читает неверные значения (референс Pico — 3.3V).
- **Serial на Pico**: USB CDC Serial может блокировать `loop()` если Serial Monitor не открыт. Для `*_serial_*` окружений открывайте монитор до запуска или добавьте задержку в `setup()`.
