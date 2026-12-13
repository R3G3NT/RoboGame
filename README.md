# RoboGame 🤖

Консольная пошаговая тактическая игра про робота для операционной системы Linux, написанная на C++.

## Как играть

В начале игры выберите режим и одну из четырёх стартовых способностей. Ваша задача — управлять роботом, исследовать карту, сражаться с противниками и проходить уровни.

### Режимы игры

- **Fixed Levels** — два заранее подготовленных уровня. На картах встречаются стены, болота, враги, дружественные роботы и клетки с эффектами.
- **Random Levels** — 5 случайно генерируемых уровней. С каждым уровнем увеличивается сложность, количество препятствий и врагов.
- **Infinite Mode** — бесконечная последовательность случайных уровней с постоянно растущей сложностью.

### Управление

| Клавиша | Действие |
|---|---|
| Стрелки | Перемещение робота |
| Enter | Пропустить ход |
| 1–4 | Использовать способности |
| Q | Вернуться в главное меню |
| F5 | Сохранить игру |
| F6 | Загрузить сохранение |
| F1–F4 | Переключить режим отображения |

Управление можно изменить в файле `controls.json`.

### Характеристики робота

У каждого робота есть основные характеристики:

- **Здоровье (HP)** — уменьшается при получении урона. При достижении нуля робот погибает.
- **Энергия (EN)** — расходуется на атаки и использование способностей.
- **Скорость** — влияет на перемещение робота.
- **Сила атаки** — определяет урон при обычной атаке.
- **Опыт (EXP)** — начисляется за успешные атаки. При накоплении опыта повышается ранг.
- **Ранг** — с повышением ранга увеличиваются максимальное здоровье, энергия и сила атаки.

### Способности

В начале игры можно выбрать одну из четырёх способностей:

- **Area Attack** — наносит урон всем врагам в области вокруг игрока и накладывает на них перегрузку.
- **Ranged Attack** — атакует выбранного врага на расстоянии до 3 клеток и поджигает его.
- **Self Heal** — восстанавливает здоровье. Если здоровье уже максимальное, избыток восстановления превращается в щит.
- **Teleport** — перемещает робота в выбранную свободную клетку на расстоянии до 5 клеток.

Способности расходуют энергию. Их уровни можно повышать.

### Ловушки и эффекты на карте

На некоторых клетках случайным образом появляются эффекты. При попадании робота на такую клетку один из эффектов может перейти на него:

- **Slow (Замедление)** — временно запрещает перемещение.
- **Overload (Перегрузка)** — блокирует использование способностей до попытки применить одну из них.
- **Burn (Горение)** — наносит периодический урон.
- **Shield (Щит)** — поглощает входящий урон.

### Типы клеток

- **Обычная поверхность** — свободное перемещение.
- **Стена** — непроходимое препятствие.
- **Болото** — особый тип местности, влияющий на стоимость перемещения.

Дружественные роботы могут помогать игроку восстанавливать здоровье, а враги атакуют его. Исследуйте карту, используйте способности с умом и старайтесь сохранить здоровье и энергию для следующих уровней.

### Сохранение игры

Во время игры можно сохранить текущий прогресс клавишей **F5**. Для продолжения сохранённой игры выберите **Load Game** в главном меню или нажмите **F6** во время игры.

## Используемые технологии

- **C++20**
- **CMake** — система сборки.
- **ncurses** — консольный интерфейс и ввод с клавиатуры.
- **nlohmann/json** — чтение и запись JSON.
- **GoogleTest** — модульное тестирование.

## Структура проекта

```text
RoboGame/
│
├── Engine/          # Игровой движок, игровой цикл, ИИ, ввод, сохранение и визуализация
│
├── Field/           # Игровое поле, клетки, видимость и проходимость
│
├── Robot/           # Роботы, характеристики, способности и статус-эффекты
│
├── levels/          # Файлы с конфигурациями игровых уровней
│
├── reports/         # Отчёты и документация по этапам разработки
│
├── tests/           # Модульные тесты на GoogleTest
│
├── CMakeLists.txt   # Конфигурация сборки проекта
├── Graph.puml       # UML-диаграмма классов
├── controls.json    # Настройки управления
├── main.cpp         # Точка входа в игру
└── save.json        # Файл сохранения игрового прогресса
```

## UML-диаграмма классов

```mermaid
classDiagram
    direction TB

    class Game {
        -LevelStrategy level_strategy
        +Run() bool
        +RunFromSave() bool
        +IsQuitRequested() bool
        -RunLevels(player) bool
    }

    class GameEngine {
        -InputHandler input_handler
        -vector~Robot~ robots
        -Robot player_ptr
        +Field field
        +Run() bool
        +Step() bool
        +GetState() GameEngineState
        +RestoreState(state) void
        +IsQuitRequested() bool
    }

    class LevelLoader {
        +Load(engine, level, difficulty, player) void
    }

    class ILevelStrategy {
        <<interface>>
        +HasNextLevel() bool
        +GetNextLevel() LevelData
        +GetProgress() int
        +SetProgress(progress) void
    }

    class FixedLevelStrategy
    class RandomLevelStrategy
    class InfiniteLevelStrategy
    class LevelData {
        +vector~string~ map
        +int difficulty
    }

    class Robot {
        -int hp
        -int energy
        -int rank
        -vector~IAbility~ abilities
        -vector~IStatus~ statuses
        +Move()
        +UseAbility()
        +TakeDamage()
        +GetState() RobotState
        +RestoreState(state) void
    }

    class Field {
        -vector~Cell~ grid
        +GetCell(x, y) Cell
        +IsWalkable(x, y) bool
        +GetState() FieldState
        +RestoreState(state) void
    }

    class Cell {
        -Terrain terrain
        -bool visible
        -Robot robot
        -vector~IStatus~ statuses
    }

    class IAbility {
        <<interface>>
        +Use(user, field, x, y) bool
        +Upgrade() void
    }

    class AreaAttackAbility
    class RangedAttackAbility
    class HealAbility
    class TeleportAbility

    class IStatus {
        <<interface>>
        +GetName() string
        +IsExpired() bool
        +CanMove() bool
        +CanUseAbilities() bool
    }

    class SlowStatus
    class OverloadStatus
    class BurnStatus
    class ShieldStatus

    class InputHandler {
        -ControlsConfig controls
        +ReadFromKeyboard() Command
    }

    class ControlsConfig {
        -key_bindings
        +LoadFromFile(path) bool
        +GetCommand(key) Command
    }

    class Command {
        +Type type
        +int dx
        +int dy
        +int ability_index
        +int mode_index
    }

    class Visualizer {
        +InitScreen() void
        +Draw(field) void
        +DrawStatus(robot) void
        +UpdateScreen(field, move, player) void
    }

    class SaveManager {
        <<static utility>>
        +Save(save, filename) void
        +Load(filename) GameSave
    }

    class GameSave {
        +GameEngineState engine_state
        +string strategy_type
        +int strategy_progress
    }

    class GameEngineState {
        +FieldState field
        +vector~RobotState~ robots
        +int current_move
    }

    Game *-- GameEngine : creates for each level
    Game --> ILevelStrategy : uses
    Game ..> LevelLoader : loads levels
    Game ..> SaveManager : loads save
    GameEngine ..> SaveManager : saves and loads
    GameEngine *-- InputHandler
    GameEngine ..> Visualizer
    GameEngine ..> Command
    InputHandler *-- ControlsConfig
    InputHandler ..> Command : returns
    ILevelStrategy <|.. FixedLevelStrategy
    ILevelStrategy <|.. RandomLevelStrategy
    ILevelStrategy <|.. InfiniteLevelStrategy
    Game ..> LevelData
    Field *-- Cell
    Cell --> Robot
    Robot *-- IAbility
    Robot *-- IStatus
    IAbility <|.. AreaAttackAbility
    IAbility <|.. RangedAttackAbility
    IAbility <|.. HealAbility
    IAbility <|.. TeleportAbility
    IStatus <|.. SlowStatus
    IStatus <|.. OverloadStatus
    IStatus <|.. BurnStatus
    IStatus <|.. ShieldStatus
    SaveManager ..> GameSave
    GameSave *-- GameEngineState
    GameEngine ..> GameEngineState
```

## Сборка и запуск

### Зависимости

Для сборки необходимы:

- компилятор с поддержкой C++20 (например, GCC);
- CMake версии 3.16 или новее;
- ncurses;
- nlohmann-json;
- GoogleTest.

### Сборка

Выполните команды из корневого каталога проекта:

```bash
cmake -S . -B build
cmake --build build
```

CMake создаёт два исполняемых файла:

- `RoboGame` — приложение;
- `robogame_tests` — тесты.

### Запуск игры

Важно: запускайте приложение из каталога `build`. Проект использует относительные пути `../levels`, `../controls.json` и `../save.json`.

```bash
cd build
./RoboGame
```

После запуска откроется главное меню:

1. `New Game` — начать новую игру и выбрать режим.
2. `Load Game` — загрузить сохранение из `../save.json`.
3. `Exit` — выйти из приложения.

### Запуск тестов

```bash
./build/robogame_tests
```