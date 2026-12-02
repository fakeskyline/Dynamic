# Dynamic Icon

**Dynamic Icon** is a Geometry Dash mod that provides icon and color unlock helpers and adds a small visual placeholder to the in-level pause screen.

**Current release:** 1.2.0  
**Target game:** Geometry Dash 2.2091  
**Target SDK:** Geode v6.1.0

> **Placeholder notice:** the red square in the pause menu is intentionally visual-only. It does not open the garage or perform any action yet.

## Features

- Reports all icon unlock checks as unlocked.
- Reports all color unlock checks as unlocked.
- Reports the Practice Music Sync item (GJItem 17) as unlocked.
- Adds a compact 20 × 20 px red square to the in-level pause screen.
- Keeps the pause-menu placeholder independent from the garage scene and gameplay update loop.

The mod uses the original Geometry Dash unlock-check methods and delegates all unrelated item checks to the original game implementation.

## Pause-menu placeholder

The former garage graphic has been replaced with a plain red square. It is deliberately small and has no click handler, so it cannot open another scene or interfere with the paused level.

The placeholder is positioned near the right side of the pause screen. Its current appearance is temporary and can be replaced when the actual button design is ready.

## Hooks and implementation

| Game class | Hooked method | Behaviour |
| --- | --- | --- |
| `PauseLayer` | `customSetup` | Creates and positions the red placeholder after the original pause menu is initialized. |
| `GameManager` | `isIconUnlocked` | Returns `true` for icon unlock checks. |
| `GameManager` | `isColorUnlocked` | Returns `true` for color unlock checks. |
| `GameStatsManager` | `isItemUnlocked` | Returns `true` for Practice Music Sync (GJItem 17); delegates all other checks to the original method. |

The pause-menu change does not replace the pause layer, resume/restart/exit handlers, or the game's garage implementation.

## Compatibility

| Platform | Architecture | Geode build target | Binary inside the universal package |
| --- | --- | --- | --- |
| Android 32-bit | ARMv7 | `Android32` | `fakeskyline.dynamic.android32.so` |
| Android 64-bit | ARM64 | `Android64` | `fakeskyline.dynamic.android64.so` |
| Windows | x86-64 | `Win64` | `fakeskyline.dynamic.dll` |

- Geometry Dash: **2.2091**
- Geode: **v6.1.0**
- Mod version: **1.2.0**

Each target is compiled independently with its corresponding Geode platform bindings and toolchain. The source code is shared across all three targets.

## GitHub Actions

The workflow in `.github/workflows/build.yml` builds Android32, Android64, and Win64 in separate jobs.

The build action uses the exact SDK version declared in `mod.json` (`v6.1.0`). After the platform builds finish, the official Geode combine action creates one universal `.geode` package.

Before upload, the workflow checks that:

1. The package exists and can be extracted.
2. All three platform binaries are present.
3. The Android32 binary is ELF32 for ARM.
4. The Android64 binary is ELF64 for AArch64.
5. The Windows binary is PE32+ for x86-64.

If validation fails, the universal artifact is not uploaded. A successful workflow run produces the artifact **Dynamic-Icon-All-Platforms**, retained by GitHub Actions for 30 days.

A build starts automatically when a commit is pushed to `main`. It can also be started manually from the repository's **Actions** tab.

## Building locally

Install the Geode CLI and the Geode v6.1.0 SDK, then install the platform binaries required for your target.

Example commands:

```sh
geode sdk install v6.1.0
geode sdk install-binaries -p android32 --version v6.1.0
geode build -p android32

geode sdk install-binaries -p android64 --version v6.1.0
geode build -p android64

geode sdk install-binaries -p win --version v6.1.0
geode build -p win
```

The resulting `.geode` package is generated in the project's build output directory.

## Troubleshooting

- **SDK version mismatch:** confirm that the installed SDK is v6.1.0 and that `mod.json` declares `"geode": "v6.1.0"`.
- **Missing platform binary:** check the corresponding Android32, Android64, or Windows build job before inspecting the combine job.
- **Universal package validation failed:** inspect the validation step's log. The artifact is uploaded only after all architecture checks pass.
- **The red square is visible but does nothing:** this is expected in v1.2.0; it is a temporary visual placeholder.

## License

This project is distributed under the MIT License. See [LICENSE](LICENSE).

---

# Русский

**Dynamic Icon** — мод для Geometry Dash, который добавляет проверки разблокировки иконок и цветов, а также небольшую визуальную заглушку в меню паузы во время прохождения уровня.

**Текущая версия:** 1.2.0  
**Целевая версия игры:** Geometry Dash 2.2091  
**Целевая версия SDK:** Geode v6.1.0

> **Внимание:** красный квадрат в меню паузы пока является только визуальной заглушкой. Он не открывает гараж и пока не выполняет никаких действий.

## Возможности

- Все проверки разблокировки иконок возвращают состояние «разблокировано».
- Все проверки разблокировки цветов возвращают состояние «разблокировано».
- Элемент Practice Music Sync (GJItem 17) считается разблокированным.
- В меню паузы во время уровня добавляется небольшой красный квадрат размером 20 × 20 px.
- Заглушка не связана со сценой гаража и циклом обновления игрового процесса.

Мод использует оригинальные методы Geometry Dash для проверки разблокировок. Проверки остальных предметов передаются исходной реализации игры.

## Заглушка в меню паузы

Прежняя иконка гаража заменена обычным красным квадратом. Он намеренно сделан маленьким и не имеет обработчика нажатия, поэтому не открывает другие сцены и не вмешивается в приостановленный уровень.

Заглушка расположена ближе к правой стороне меню паузы. Её внешний вид временный — позже его можно заменить готовым дизайном кнопки.

## Хуки и реализация

| Класс игры | Перехватываемый метод | Поведение |
| --- | --- | --- |
| `PauseLayer` | `customSetup` | Создаёт и размещает красную заглушку после инициализации оригинального меню паузы. |
| `GameManager` | `isIconUnlocked` | Возвращает `true` для проверок разблокировки иконок. |
| `GameManager` | `isColorUnlocked` | Возвращает `true` для проверок разблокировки цветов. |
| `GameStatsManager` | `isItemUnlocked` | Возвращает `true` для Practice Music Sync (GJItem 17); остальные проверки передаются оригинальному методу. |

Изменение меню паузы не заменяет сам PauseLayer, обработчики продолжения, перезапуска и выхода, а также оригинальную реализацию гаража.

## Совместимость

| Платформа | Архитектура | Цель сборки Geode | Библиотека в универсальном пакете |
| --- | --- | --- | --- |
| Android 32-bit | ARMv7 | `Android32` | `fakeskyline.dynamic.android32.so` |
| Android 64-bit | ARM64 | `Android64` | `fakeskyline.dynamic.android64.so` |
| Windows | x86-64 | `Win64` | `fakeskyline.dynamic.dll` |

- Geometry Dash: **2.2091**
- Geode: **v6.1.0**
- Версия мода: **1.2.0**

Каждая платформа компилируется отдельно с соответствующими привязками Geode и инструментами сборки. Исходный код общий для всех трёх платформ.

## GitHub Actions

Workflow в `.github/workflows/build.yml` собирает Android32, Android64 и Win64 в отдельных заданиях.

Сборочный action использует точную версию SDK, указанную в `mod.json` (`v6.1.0`). После завершения платформенных сборок официальный action Geode объединяет их в один универсальный файл `.geode`.

Перед загрузкой workflow проверяет:

1. Что пакет создан и успешно распаковывается.
2. Что внутри присутствуют все три платформенные библиотеки.
3. Что Android32 — это ELF32 для ARM.
4. Что Android64 — это ELF64 для AArch64.
5. Что Windows — это PE32+ для x86-64.

Если проверка завершается ошибкой, универсальный артефакт не загружается. При успешной сборке создаётся артефакт **Dynamic-Icon-All-Platforms**, который GitHub Actions хранит 30 дней.

Сборка запускается автоматически после отправки коммита в ветку `main`. Также её можно запустить вручную во вкладке **Actions** репозитория.

## Локальная сборка

Установи Geode CLI и SDK версии v6.1.0, затем установи бинарные файлы для нужной платформы.

Пример команд:

```sh
geode sdk install v6.1.0
geode sdk install-binaries -p android32 --version v6.1.0
geode build -p android32

geode sdk install-binaries -p android64 --version v6.1.0
geode build -p android64

geode sdk install-binaries -p win --version v6.1.0
geode build -p win
```

Готовый файл `.geode` появляется в каталоге результатов сборки проекта.

## Решение проблем

- **Несовпадение версии SDK:** проверь, что установлен SDK v6.1.0 и в `mod.json` указано `"geode": "v6.1.0"`.
- **Отсутствует библиотека платформы:** сначала проверь соответствующее задание Android32, Android64 или Windows, а уже затем этап объединения.
- **Не прошла проверка универсального пакета:** открой лог этапа проверки. Артефакт загружается только после успешного прохождения всех проверок архитектур.
- **Красный квадрат виден, но ничего не делает:** это ожидаемое поведение версии 1.2.0; сейчас он служит временной визуальной заглушкой.

## Лицензия

Проект распространяется по лицензии MIT. Подробности находятся в файле [LICENSE](LICENSE).
