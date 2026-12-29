---
links: [ ]
tags: 
date created: Tuesday, December 29th 2026, 7:57:08 pm
date modified: Tuesday, December 29th 2026, 8:10:32 pm
---
# Таймер-имитатор Нажатия Педали / Pedal Press Emulator Timer

Настраиваемый таймер, который по заданному интервалу замыкает внешний ключ и имитирует нажатие педали. Изначально делался для автоматизации фасовочного оборудования, но по сути является универсальным таймером-«нажимателем».

A configurable timer that closes an external switch at a set interval to emulate a pedal press. Originally built to automate packaging equipment, but essentially it's a universal "button-pusher" timer.

## Внешний Вид / Appearance

![Приборная панель / Control panel](images/single.jpg)

![Группа таймеров / Timer group](images/group.jpg)

---

<details>
<summary><b>🇷🇺 Русская версия</b> (нажмите, чтобы раскрыть)</summary>

## Описание

Небольшой проект настраиваемого таймера, который по заданному интервалу замыкает внешний ключ и имитирует нажатие педали. Корпус был переделан из корпуса мультиканального тестера батарей: форм-фактор оказался удобным. Проект небольшой, но с разделением кода на простейшие сервисы.

## Возможности

- Настройка интервала таймера кнопками «влево» / «вправо»
- Запуск, пауза и продолжение работы
- Имитация нажатия педали через MOSFET-модуль
- LCD1602 без I2C-платы — прямой вывод
- Большая красная кнопка сброса, подключённая к `RESET`
- Индикатор работы ключа на приборной панели
- Питание через круглый DC-разъём
- Подключение педали через XT60
- Корпус с открытым ребром и съёмной крышкой, напечатанный на 3D-принтере

## Аппаратная Часть

- Контроллер: Arduino / клон LGT8
- Дисплей: LCD1602, без интерфейсной платы
- Ключ: MOSFET-модуль
- Кнопки: промышленные, включая большую красную кнопку сброса
- Разъём педали: XT60
- Питание: круглый DC-разъём
- Корпус: 3D-печать

## Распиновка

| Назначение | Пин |
|---|---:|
| `BTN_PLAY` | 2 |
| `BTN_PAUSE` | 3 |
| `BTN_L` | 5 |
| `BTN_R` | 6 |
| `POWER_MOS` | 8 |
| LCD `rs` | 14 |
| LCD `en` | 15 |
| LCD `d4` | 16 |
| LCD `d5` | 17 |
| LCD `d6` | 18 |
| LCD `d7` | 19 |

Большая красная кнопка подключена к `RESET`.

## Логика Работы

Устройство имеет три состояния:

- `Stopped` — таймер остановлен, можно менять базовый интервал
- `Enabled` — таймер работает: идёт отсчёт, затем ключ нажимается на заданное время
- `Paused` — таймер поставлен на паузу

По умолчанию:

- базовый интервал — 10 секунд
- длительность нажатия — 2000 мс
- диапазон настройки интервала — 0…99 секунд

## Структура Кода

- `Timer_data.h` — прослойка данных между логикой и интерфейсом
- `Condition_switcher.h` — конечный автомат: состояния, кнопки, управление MOSFET-ключом
- `LCD_menu.h` — отображение статусов и времени на LCD1602
- основной скетч — инициализация и вызов `handle()` у сервисов

Код намеренно разбит на простейшие сервисы: таймер, интерфейс и данные. Получается чуть избыточно, зато читаемо.

## Сборка

1. Открыть скетч в Arduino IDE.
2. Установить зависимость `EncButton`.
3. Выбрать плату Arduino / совместимый клон LGT8.
4. Прошить контроллер.
5. Подключить LCD1602, кнопки, MOSFET-модуль и питание согласно распиновке.

## Статус

Проект рабочий. Первый прототип был передан заказчику, затем изготовлено ещё 4 устройства. Для серии контроллер заменён на более дешёвый клон LGT8; логика и конструкция остались прежними.

## Примечание

Проект описывает техническую реализацию таймера-имитатора нажатия. Автор не выступает за замену ручного труда подобными решениями — это просто инженерная задача автоматизации.

</details>

---

<details>
<summary><b>🇬🇧 English version</b> (click to expand)</summary>

## Overview

A small configurable timer that closes an external switch at a set interval to emulate a pedal press. The enclosure was reworked from a multichannel battery tester case — the form factor turned out to be very convenient. The project is small, but the code is split into simple services.

## Features

- Configurable timer interval via "left" / "right" buttons
- Start, pause and resume
- Pedal press emulation through a MOSFET module
- LCD1602 without an I2C board — direct pin wiring
- Large red reset button wired to `RESET`
- Switch activity indicator on the front panel
- Power via a round DC jack
- Pedal connected through an XT60 connector
- 3D-printed enclosure with an open edge and removable lid

## Hardware

- Controller: Arduino / LGT8 clone
- Display: LCD1602, no interface board
- Switch: MOSFET module
- Buttons: industrial-grade, including a large red reset button
- Pedal connector: XT60
- Power: round DC jack
- Enclosure: 3D-printed

## Pinout

| Purpose | Pin |
|---|---:|
| `BTN_PLAY` | 2 |
| `BTN_PAUSE` | 3 |
| `BTN_L` | 5 |
| `BTN_R` | 6 |
| `POWER_MOS` | 8 |
| LCD `rs` | 14 |
| LCD `en` | 15 |
| LCD `d4` | 16 |
| LCD `d5` | 17 |
| LCD `d6` | 18 |
| LCD `d7` | 19 |

The large red button is wired to `RESET`.

## Operation Logic

The device has three states:

- `Stopped` — timer is idle, the base interval can be adjusted
- `Enabled` — timer is running: counting down, then the switch is pressed for a set duration
- `Paused` — timer is paused

Defaults:

- base interval — 10 seconds
- press duration — 2000 ms
- adjustable interval range — 0…99 seconds

## Code Structure

- `Timer_data.h` — data layer between logic and UI
- `Condition_switcher.h` — state machine: states, buttons, MOSFET switch control
- `LCD_menu.h` — status and time rendering on the LCD1602
- main sketch — initialization and calling `handle()` on services

The code is deliberately split into simple services: timer, UI and data. Slightly verbose, but readable.

## Building

1. Open the sketch in Arduino IDE.
2. Install the `EncButton` dependency.
3. Select the Arduino board / compatible LGT8 clone.
4. Flash the controller.
5. Wire up the LCD1602, buttons, MOSFET module and power according to the pinout.

## Status

The project is functional. The first prototype was delivered to the customer, followed by 4 more units. For the batch, the controller was swapped for a cheaper LGT8 clone; the logic and construction stayed the same.

## Note

This project documents the technical implementation of a press-emulating timer. The author does not endorse replacing manual labor with such solutions — it's simply an engineering task in automation.

</details>