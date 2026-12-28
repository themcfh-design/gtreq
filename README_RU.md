# Vintage 560 — исходники для macOS (JUCE / VST3 / AU)

## Автоматическая сборка через GitHub Actions

В архив добавлен workflow `.github/workflows/build-macos.yml`.

1. Создай пустой репозиторий на https://github.com.
2. Загрузи туда всё содержимое папки `Vintage560_Source`, включая скрытую папку `.github`.
3. Открой вкладку **Actions** репозитория и разреши запуск Actions, если GitHub попросит.
4. При отправке файлов в ветку `main`/`master` сборка запустится автоматически. Её также можно запустить вручную через **Actions → Build Vintage 560 (macOS) → Run workflow**.
5. После успешного запуска открой завершённый workflow и скачай архив `Vintage560-macOS-Universal` в разделе **Artifacts**.

Workflow использует macOS runner, CMake, Ninja и JUCE 8.0.6. Он пытается собрать Universal Binary (Apple Silicon arm64 + Intel x86_64) в форматах VST3 и AU и публикует результат как GitHub Artifact.

## Локальная сборка на Mac

1. Установить Xcode Command Line Tools: `xcode-select --install`
2. Установить CMake: `brew install cmake`
3. Открыть Terminal, перейти в папку `Vintage560_Source`.
4. Выполнить: `./BUILD_MAC.command`
5. Готовые плагины появятся в `build/Vintage560_artefacts/Release/`.

## Установка VST3

Скопировать `Vintage 560.vst3` в `~/Library/Audio/Plug-Ins/VST3/`, затем в REAPER открыть Preferences → Plug-ins → VST → Re-scan.

## Состав

- `Source/PluginProcessor.*` — аудиопроцессор, параметры и DSP.
- `Source/PluginEditor.*` — Vintage Hardware GUI.
- `Original_JSFX.txt` — оригинальный JSFX для сверки.
- `CMakeLists.txt` — конфигурация JUCE.
- `.github/workflows/build-macos.yml` — автоматическая сборка на GitHub Actions.

## Важно о статусе

Workflow — это конфигурация автоматической сборки, а не гарантия успешной компиляции. Сборка должна пройти в GitHub Actions; если она завершится ошибкой, открой лог конкретного шага. DSP-перенос пока не является полностью эквивалентным портом JSFX: нужно отдельно сравнить АЧХ, переходные процессы, автоматизацию, A/B и все режимы в REAPER. GUI также требует дальнейшей доводки. Плагин пока не является готовым коммерческим релизом.
