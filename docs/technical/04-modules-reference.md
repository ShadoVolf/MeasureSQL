# 4. Справочник модулей (форм)

Все модули живут в каталоге [`MeasureSQL/`](../../MeasureSQL). Файл модуля: `*.cpp` (код) + `*.dfm` (описание формы) + `*.h` (заголовок). В таблице указаны имя формы в коде и назначение. Позиции в списке меню главного окна приведены в [руководстве пользователя](../user/02-getting-started.md).

## 4.1. Ядро и главное окно

| Модуль | Форма / класс | Назначение |
|--------|---------------|-----------|
| `MeasureSQL.cpp` | — | Точка входа (`WinMain`), создание форм |
| `Main.cpp` / `Main.h` | `MainForm` | Главное окно: кнопки этапов, LED-индикаторы, меню, центральный расчёт «Обработки» (~16 тыс. строк), создание временных таблиц, автообновление |
| `Data.cpp` / `Data.dfm` | `DataModule1` | Основной модуль данных: соединение `CoordinatorDB`, запросы, DDL временных таблиц |
| `data1.cpp` | `DataModule2` | Запросы печати/протоколов/справочников, вставка результатов |
| `data2.cpp` | `DataModule3` | Маппинг `psi_measure_parameters` |
| `Data_MeasureModule.cpp` | — | Скрипт массовой вставки `Insert_PSI` |
| `options.cpp` | `OptionsForm` | Настройки пользователя (цвета, каталоги, FTP) → таблица `programs_options` |
| `Modif.cpp` | — | Редактирование параметров (меню «Параметры → Редактировать») |
| `text.cpp` | `TextForm` | Простые текстовые диалоги ввода |
| `dialog1.cpp`, `dialog2.cpp` | `Dialog1Form`, … | Вспомогательные диалоги (выбор спецификации по номенклатуре РК и т.п.) |

## 4.2. Цикл измерения

| Модуль | Форма | Назначение |
|--------|-------|-----------|
| `FileSelect.cpp` | `FileSelectForm` | Выбор файла измерений из таблицы `saunders` (фильтр по установке и архивности); разбор файла во временные таблицы |
| `spc.cpp` | `SpcForm` | Список спецификаций; выбор текущей; установка температурного профиля Transat |
| `NewSpc.cpp` | — | Добавление новой спецификации (автозаполнение из `rnorm`) |
| `Spcdetail.cpp` | `SpcDetailForm` | Детали спецификации (допуски, профили) |
| `SpcOptions.cpp` | `SpcOptionsForm` | Опции спецификации |
| `SpcMore.cpp`, `SpcMore_1.cpp` | `FormMore` | Дополнительные справочники/данные спецификации |
| `spc_spur_.cpp` | — | Вкладка редактирования параметров нежелательных резонансов (новое в 4.12.1) |
| `SelectSpc.cpp` | — | Выбор спецификации |
| `addNorm.cpp` | — | «Добавление норм»: UPDATE допусков `DopuskF/DopuskR/DopuskFi` спецификации |
| `number.cpp` | `NumberForm` | Список номеров партии МСК, привязка «номер → позиция» |
| `NumberM.cpp` | `NumberMForm` | Работа с номерами МСК (таблица `msk_rk`) |
| `Tnumber.cpp` | — | Номера для термодатчиков |
| `LoadNumbers.cpp` | `LoadNumbersForm` | Загрузка номеров из файла |
| `BarCodeMsk.cpp`, `BarCodeEnter.cpp` | — | Ввод штрихкода: сопоставление реальной маркировки и МСК (`msk_rk`) |
| `PassportNumbers.cpp` | `PNForm` | Список номеров для выбора при перемере |
| `Result.cpp` | `ResultForm` | Сетка результатов, статусы, печати, экспорт PDF на FTP + e-mail |
| `SortResult.cpp` | — | Сортировка результатов при совмещении протоколов |
| `dataview.cpp` | `DataForm` | Просмотр данных (несколько таблиц на вкладках) |
| `Search.cpp` / `seacrh.cpp` | `SearchForm` | Быстрый поиск |
| `oldview.cpp` | — | Просмотр данных в старом формате |

## 4.3. Запись и ручной ввод

| Модуль | Форма | Назначение |
|--------|-------|-----------|
| `Rec.cpp` | `MRecForm` | Ручная запись значений параметров в `psidata` (по маппингу `psi_measure_parameters`) |
| `ManualRec.cpp` | `RecForm` | Ручная запись (упрощённая форма) |
| `WriteBD.cpp` | `WriteForm` | Импорт из Excel через OLE по типу протокола (начальная строка/колонка) |
| `WriteTable.cpp` | — | Запись таблиц из файла |
| `WriteProtokolInBD.cpp` | — | Запись протокола в БД |
| `AddMskReal.cpp` | — | Добавление протокола с реальной маркировкой (МСК реал) |
| `FileLoad.cpp` | — | (Администрирование) Загрузка шаблона `.fr3` в таблицу `print_data` |

## 4.4. Перемер и обслуживание измерений

| Модуль | Форма | Назначение |
|--------|-------|-----------|
| `PM.cpp` / `PM.dfm` | `PMForm` | «Перемер»: копирование результатов в новое измерение с разбросом значений; безопасное чтение чисел (`PM_CheckFloat`, `PM_SafeAsFloat`) — см. [06-remeasure-pm.md](06-remeasure-pm.md) |
| `PMN.cpp` | `PMNameForm` | Выбор спецификации/МСК для перемера |
| `PMDetail.cpp` | — | Детали перемера |
| `PassportNumbers.cpp` | `PNForm` | Выбор номеров, переносимых в перемер |
| `Machine_Change.cpp` | — | «Замена установки»: UPDATE `psidata` (Machine_ID, MachineType, Machine_Serial, Machine_Call_Date, PoverKa, M_Type, Operator) по `Measure_ID` |
| `protokolbuild.cpp` | `PrBuildForm` | Создание нового протокола (копия результатов в новый `Measure_ID`) |

## 4.5. Протоколы

| Модуль | Форма | Назначение |
|--------|-------|-----------|
| `protokol.cpp` | `ProtokolForm` | Печать протоколов: выбор типа (`print_protokol_types`), загрузка шаблона из `print_data`, заполнение, печать/экспорт; BLOB-графики в `psi_protokol_archive` |
| `Protokol_Select.cpp` | — | Подбор протоколов |
| `Protokol_Print.cpp` | — | «Печать протоколов» (пакетная печать по шаблону) |
| `ProtokolData.cpp` | — | Данные протокола |
| `Protokol_Proverke_PH.cpp` | — | Протоколы проверки ФШ (таблица `Phase_Noise_Proverka`) |

## 4.6. Анализ и графики

| Модуль | Форма | Назначение |
|--------|-------|-----------|
| `Graph.cpp` | — | Построение графиков (TeeChart): ТКЧ, зависимости по `psidata`/`psidatatemp` |
| `GraphOptions.cpp` | — | Опции графиков |
| `Config_View.cpp` | — | Просмотр/правка конфигурации KH7700 (`KH7700_Config`) |
| `old.cpp` | `OldForm` | Расчёт старения: уходы `F2−F1`, `F3−F1`, `F3−F2`, `F4−F1` → таблица `old` |
| `SpektrOLD.cpp` | — | Спектр старения |
| `Par.cpp` | — | Подбор пар резонаторов → `psi_par_data` |
| `termo.cpp` | `TermoForm` | Термокомпенсация: полином МНК по таблице `termo`, график |
| `temperature.cpp` | `TemperatureForm` | Редактор температурных профилей (`temperatureprofile`, `profiledata`) |
| `Tmain.cpp` | — | Модуль термодатчиков: обработка, TeeChartGrid |
| `Zapac.cpp` | `ZapacForm` | Работа с запасом/доп. данными спецификации |
| `PhazeNoise.cpp` | — | Измерения фазовых шумов (`Phaze_Noise`, `Phaze_Noise_Data`), экспорт XLS/RTF/JPG |
| `Spc_PhazeNoise.cpp` | — | Спецификация ФШ |
| `PHN.cpp` | — | Выбор номеров для ФШ |
| `New_Data4.cpp` | — | Дополнительная форма данных (в т.ч. используется перемером) |
| `TempData.cpp` | — | Модуль данных термодатчиков |
| `DataArchive.cpp`, `archive.cpp`, `archiveTable.cpp` | `ArchiveForm`, `archivedata`, `ArchiveTableForm` | Архив: поиск по `psidata` (MSK/Spc/DateR), статистика `Psi_stat_`, таблица архива |

## 4.7. Служебные и библиотечные модули

| Модуль | Назначение |
|--------|-----------|
| `MathLib.h/.cpp` (+ `ap.h`, `approx.h`, `spline3*`, `Mathem*`, `Matrix*`, `Vector2f/3f`) | Численные методы: МНК-полиномы, Чебышёв, сплайны, SVD — см. [05-algorithms.md](05-algorithms.md) |
| `StringFunction.cpp/.h` | `cutString` — разбор маркировки типономинала (ОСМ/ПМИ, РК###, подтипы, суффиксы); `changeDelimeter` (запятая↔точка); `isNumber` |
| `md5.cpp`, `md5wrapper.cpp/.h` | Подсчёт MD5 файла — только для контроля целостности exe при автообновлении (`softversion.md5`); пароли НЕ хешируются |
| `Dostup.cpp` / `Dostup.dfm` | `DostupForm` — вход: логин/пароль, уровни доступа, создание временных таблиц сессии |
| `Data_RQ.cpp` | `RQ_Data` — модуль данных номеров РК |
| `SaundersSQL.cpp`, `SaundersSQL.bpr` | Отдельный вспомогательный проект/SQL для данных Saunders |
| `SpcSelect.cpp`, `Spcdetail.cpp`, `dialog1/2` | Диалоги выбора |

## 4.8. Отчёты FastReport

Каталог [`Report/`](../../MeasureSQL/Report) содержит исходники шаблонов `.fr3` (загружаются в БД через «Администрирование → Добавить протокол»):

- `OTK_FULL_VER_*` — протоколы ОТК (актуальные версии);
- `ETK_VER_*`, `OLD_Ver_*` — протоколы ЕТК/ОЛД;
- `VP_*` — протоколы ВП (PSI, RK, ETK, Z);
- `P_`, `P_PMI_`, `PeR_`, `PR_`, `PAR_`, `PH_N_` — ПМИ, пары, ФШ;
- `Print_Short`, `Print_Long`, `Print_Short_PSI` — краткие/полные печатные формы;
- `Report/OLD/` — архив старых шаблонов под конкретные типономиналы (PK379, PK386MM-D3, RK449-278, RK507AT и др.).
