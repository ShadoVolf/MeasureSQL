# Техническая документация MeasureSQL

Техническая документация проекта **MeasureSQL** («Измерение резонаторов НПК-2») — АРМ обработки результатов автоматических измерений кварцевых резонаторов.

## Состав раздела

| Документ | Содержание |
|----------|-----------|
| [01-overview.md](01-overview.md) | Назначение системы, измеряемые параметры, состав функций |
| [02-architecture.md](02-architecture.md) | Общая архитектура, поток данных, временные таблицы, сессия пользователя |
| [03-database.md](03-database.md) | Схема базы данных `coordinator`: таблицы, поля, связи |
| [04-modules-reference.md](04-modules-reference.md) | Справочник модулей (форм) проекта с назначением и ключевыми файлами |
| [05-algorithms.md](05-algorithms.md) | Математическая библиотека: МНК, сплайны, Чебышёв, SVD, точка оборота ТКЧ |
| [06-remeasure-pm.md](06-remeasure-pm.md) | Модуль перемера (PM) и исправления ветки `PM_ReMeasure_Correction` |
| [07-reports.md](07-reports.md) | Протоколы: FastReport, шаблоны .fr3, хранение в БД, типы протоколов |
| [08-integration.md](08-integration.md) | Интеграции: FTP-выгрузка, e-mail, штрихкоды, термодатчики, автообновление |
| [09-build.md](09-build.md) | Сборка: Borland C++ Builder 6, внешние библиотеки, пути, ограничения |

## Ключевые факты о проекте

- **Платформа:** Embarcadero (Borland) C++ Builder 6, VCL, Windows (только 32-бит).
- **СУБД:** MySQL, доступ через MyDAC (CoreLab); база данных — `coordinator`.
- **Отчёты:** FastReport, шаблоны `.fr3` хранятся в таблицах БД (`print_data`, `print_files`), исходники — в каталоге [`Report/`](../../MeasureSQL/Report).
- **Версия текущей ветки:** 4.12.1 (см. [`Version_changes.txt`](../../Version_changes.txt)).
- **Кодировка исходников:** cp1251 (Windows-1251) — при работе с файлами в Linux-инструментах используйте перекодировку (`iconv -f cp1251 -t utf-8`).

## Полезные точки входа в код

| Что искать | Где |
|-----------|-----|
| Соединение с БД и переопределение параметров из реестра | `MeasureSQL/Data.dfm`, `MeasureSQL/Data.cpp` |
| Главный расчёт измерения (кнопка «Обработка») | `MeasureSQL/Main.cpp`, `TPMForm::btnWorkClick` (файл ~16 тыс. строк) |
| Перемер и безопасное чтение числовых полей | `MeasureSQL/PM.cpp` (`PM_CheckFloat`, `PM_SafeAsFloat`) |
| Вход в систему и уровни доступа | `MeasureSQL/Dostup.cpp` |
| Печать протоколов | `MeasureSQL/protokol.cpp` |
| Экспорт PDF на FTP и уведомление по почте | `MeasureSQL/Result.cpp` |
| Численные методы | `MeasureSQL/MathLib.h`, `MeasureSQL/MathLib.cpp` |
| Разбор маркировки типономинала | `MeasureSQL/StringFunction.cpp` |
