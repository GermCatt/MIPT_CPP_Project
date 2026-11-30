# MIPT_CPP_Project1
# Интерфейсы морского боя

## Задачи

Необходимо реализовать три класса:

- ConsoleInput — ввод ходов игрока.
- ConsoleOutput — отображение процесса боя.
- ConsolePlacementEditor — редактор расстановки кораблей.

## UML-диаграмма

Зелёным обозначены классы, которые необходимо реализовать.

```mermaid
classDiagram
    direction TB

    class IShotInput {
        <<interface>>
        +GetShot(const PlayerView& view) Position
    }

    class IGameOutput {
        <<interface>>
        +SetPlayerView(PlayerId, const PlayerView&)
        +ShowTurn(PlayerId)
        +ShowShotResult(PlayerId, Position, ShotResult)
        +FinalScreen(PlayerId)
    }

    class IPlacementProvider {
        <<interface>>
        +CreatePlacement() unique_ptr~Field~
    }

    class ConsoleInput
    class ConsoleOutput
    class ConsolePlacementEditor

    class PlayerView {
        +GetOwn() const BoardSnapshot&
        +GetRadar() const BoardInput&
    }

    class BoardSnapshot {
        +GetCell(Position) CellType
    }

    class BoardInput {
        +GetCell(int x, int y) Cell
    }

    class PlacementDraft {
        +CanPlaceShip(Position, int length, bool horizontal) bool
        +PlaceShip(Position, int length, bool horizontal) bool
        +RemoveShip(Position) bool
        +GetRemainingShips(int length) int
        +IsComplete() bool
        +GetField() const Field&
        +Clear()
    }

    IShotInput <|.. ConsoleInput
    IGameOutput <|.. ConsoleOutput
    IPlacementProvider <|.. ConsolePlacementEditor

    ConsoleInput ..> PlayerView
    ConsoleOutput ..> PlayerView
    ConsolePlacementEditor ..> PlacementDraft

    PlayerView *-- BoardSnapshot
    PlayerView *-- BoardInput

    style ConsoleInput fill:#dcfce7,stroke:#16a34a,color:#14532d
    style ConsoleOutput fill:#dcfce7,stroke:#16a34a,color:#14532d
    style ConsolePlacementEditor fill:#dcfce7,stroke:#16a34a,color:#14532d
```

## Основные типы

| Тип | Значения |
|---|---|
| Position | x, y |
| PlayerId | first, second |
| ShotResult | hit, kill, miss, AlreadyShot |
| BoardInput::Cell | Unknown, Miss, Hit, Kill |

## Требования

- Поддержка Windows, macOS и Linux.
- Координаты поля начинаются с нуля.
- Не раскрывать расположение кораблей противника.
- Для редактирования поля использовать PlacementDraft.
- Возвращать готовое поле только после успешной проверки IsComplete().
- Не изменять игровое ядро и существующие интерфейсы без согласования.

## Подключение

Готовые реализации регистрируются в Application/Registration.cpp через Container.

---

## Что конкретно нужно сделать

### 1. Редактор расстановки кораблей

Хочется, чтобы можно было:

- Перемещаться по клеткам поля стрелочками.
- Выбирать размер корабля.
- Поворачивать корабль.
- Ставить и удалять корабли.
- Подтверждать готовую расстановку.

Я уже сделал инструменты для редактора в папке `PlacementTools`.
Там лежит класс `PlacementDraft`, который умеет:

| Метод | Что делает |
|---|---|
| `CanPlaceShip()` | Проверяет возможность установки корабля |
| `PlaceShip()` | Устанавливает корабль |
| `RemoveShip()` | Удаляет корабль |
| `GetRemainingShips()` | Возвращает количество оставшихся кораблей заданного размера |
| `IsComplete()` | Проверяет готовность расстановки |
| `GetField()` | Возвращает текущее поле |
| `Clear()` | Очищает поле |

**То есть саму логику расстановки писать не нужно.**
Тебе нужно сделать управление и отрисовку редактора.

Редактор должен наследоваться от `IPlacementProvider`.
Реализацию положи в папку `Placement`, где лежат
реализации способов расстановки кораблей.

---

### 2. Управление во время боя

Хочется, чтобы игрок мог перемещаться стрелочками
по клеткам радара и нажатием Enter выбирать,
куда выстрелить.

Для этого нужно реализовать `IShotInput`.

Он получает `PlayerView` и возвращает `Position`
выбранной клетки.

Самостоятельно изменять доски, обрабатывать попадания
и переключать ходы не нужно — этим занимается ядро игры.

---

### 3. Отображение боя

Нужно реализовать `IGameOutput`.

Хочется, чтобы отображались:

- Собственное поле и радар противника рядом.
- Корабли, попадания, промахи и уничтоженные корабли.
- Клетка, на которой сейчас находится курсор.
- Чей сейчас ход.
- Результат последнего выстрела.
- Победитель в конце партии.

Для ввода и вывода желательно сделать общий инструмент
отрисовки, чтобы не дублировать код.

По цветам, оформлению и дополнительным клавишам
можешь придумать что-нибудь сам.

---

### Общие пожелания

- Всё должно работать на **Windows, macOS и Linux** это хочет герман.
- Не нужно заново писать уже существующую игровую логику.
- Если чего-то не хватает в существующих интерфейсах
  или инструментах, напиши мне.

Подключение всех реализаций через контейнер это вообще имба тема тыды знал ка квиденину они нравятся типа написать его не очев но юзать должно ыбть очень приятно
и дальнейшую работу над приложением я возьму на себя я еще хотел профили сделать там по требованиям к проекту надо и так по мелочам.
