# 3. Схема базы данных

База данных — **`coordinator`** (MySQL). Доступ через MyDAC, соединение `DataModule1->CoordinatorDB`. Ниже перечислены таблицы, выявленные по SQL-запросам, DDL в `Data.dfm` и обращениям `FieldByName(...)` в коде. Документ описывает *фактическое* состояние кода; полная каноническая схема DDL в репозитории отсутствует.

## 3.1. Результаты измерений

### `psidata` — основная таблица результатов

Одна строка — один резонатор в одном измерении. Заполняется при «Обработке» (`Main.cpp`, SQL собирается в несколько `Add(...)`, см. ~строки 6118–6151), при перемере (`PM.cpp`) и ручном вводе (`Rec.cpp`, `ManualRec.cpp`).

Основные группы колонок (перечислены фактические имена):

| Группа | Колонки |
|--------|---------|
| Идентификация | `MSK` (номер изделия), `N` (позиция), `MSK-M`, `Spc` (спецификация), `Nominal`, `Measure_ID`, `Protokol_ID`, `ProtokolN`, `Protokol_Date`, `Proverka_PSI_ID`, `Proverka_PH_ID`, `Proverke_PH_Date`, `Proverka_PH_Status` |
| Частоты | `F`, `Fmax`, `Fmin`, `Fmaxm`, `Fptp`, `Fptp_2`, `FT`, `FF`, `F0`–`Fl`, `Ft1`–`Ft4`, `Fn`, `REF_F`, `Ftgk`, `FL_Num`, `FL_Num_Virtual`, `FSpur1`–`FSpur3`, `intervalgf` |
| Сопротивления | `R`, `Rmax`, `Rmin`, `Rmax-Rmin`, `RcRb`, `R1R2`, `Rbmax`, `RR1`–`RR5`, `Rtgk`, `Rsp1`–`Rsp3`, `RSphere1`–`RSphere2` |
| Ёмкости/добротность | `C0`, `Cq`, `C1_2C0`, `C0_C1`, `Cn`, `L`, `Q`, `G`, `PMI` |
| ТКЧ | `Tmax`, `Tmin`, `TurnOver`, `Slope`, `Jmax`, `Jmin`, `Jptp`, `Jt`, `MonoT` |
| Аппроксимация | `A0`–`A4`, `B0`–`B5`, `dfB`, `D1r`, `D1s`, `D3`–`D5`, `Dit` |
| Старение | `Old1`–`Old3`, `Old` |
| Прочие параметры | `Mono`, `Spur`, `Shum`, `Shum_1`–`Shum_4`, `Imax`, `Imax_T`, `Iust`, `Uust_T1`–`Uust_T3`, `P_ust_t1`, `P_ust_t2`, `DF_Time_1`–`DF_Time_3_F` |
| Установка и персоналии | `MachineType`, `Machine_ID`, `Machine_Serial`, `Machine_Call_Date`, `PoverKa`, `M_Type`, `Operator`, `PH_ID`, `PH_Analyser`, `OCS`, `Analyser_SN` |
| Даты и файлы | `Date`, `DateR`, `Time`, `MakeDate`, `MakeDate1`, `File`, `Lot_Date`, `Factory`, `type`, `variant`, `Variant_1`–`Variant_3` |
| Статусы | `Status` («Годен»/«Брак»/«Аномал.»/«Незамер.»), `Status2` (`Good`/`BAD`), `PrintSelect`, `view`, `Rekv`, `Filtr_Freq` |
| Служебные | `Version` (версия программы), `ProtokolType_ID` и др. |

### `psidatatemp` — температурный ход

Точки зависимости параметров от температуры: `Temp`, `F`, `R`, `Rb`, `N`, `MSK`, `FL`, `Mono`, `File`, `C0`, `Cq`, `Q`, `L`, `pos`, `Status`, `ProtokolN`, `MSK-M`, `Status1`, `Measure_ID`, `Fn`, `variant_1`–`variant_3`, `SpurR`, `Spur` (см. вставку в `Main.cpp`).

### `psi` — задания/партии

`MSK`, `Nominal`, `Name`, `Begin`, `End`, `Number`, `Type`, `Status` («Передано»/«Сдано»).

### Реестры измерений

- **`psi_measure_id`** — реестр измерений: `MeasureID`, `MSK`, `File`, дата. Каждый акт обработки создаёт новый `MeasureID`.
- **`psi_measure_old_id`** — связь старых идентификаторов измерений с новыми (`Old_ID`, `Psi_Measure_ID`), используется при миграции данных.
- **`psi_measure_parameters`** — маппинг имён параметров на колонки `psidata` (`Name`, `Field`); основа ручного ввода (`Rec.cpp`) и универсальной сетки результатов.
- **`testtablessql`** — реестр имён временных таблиц сессии.

### Архив протоколов

- **`psi_protokol_archive`** — строки протоколов: `Measure_Protokol_ID`, `MSK`, `File`, `Measure_ID`, `N`, `MakeDate`, `MakeDate1`, `MSK-M`, `Status`, `Status2`, `Spc`, `PrintSelect`, `ProtokolType_ID`, `Graph_Picture`, `DNCH_Picture` (BLOB-изображения графиков, см. `protokol.cpp`).

## 3.2. Спецификации и нормы

### `specification` — спецификация типономинала

Центральный справочник допусков. Основные поля (см. `NewSpc.cpp`, `Spcdetail.cpp`, `addNorm.cpp`):

- Идентификация: `ID`, `Name` (имя файл-спецификации), `NameR` (тип, например «РК449»), `Text`, `Nominal`, `Type`.
- Профили: `Profile` → `temperatureprofile`, `PrintProfile` → `print_data`, `LoadType` (Series/Physical/EqReact — режим Saunders FR/FL).
- Флаги отображаемых колонок: `Number`, `position`, `Snumber`, `R`, `C0`, `Cq`, `Rmx`, `RR2`, `RR3` и др.
- Допуски: `Rmin`, `Rmax`, `Rmaxmin`, `C0min`, `C0max`, `Cqmin`, `Cqmax`, `Tc0`, `Tcq`, `Tpar`, `DopuskF`, `DopuskR`, `DopuskFi` (редактируются формой «Добавление норм», `addNorm.cpp`).
- Аппроксимация: `TCH_Approx_IST`, `Mono_Approx_Type`.
- Старение: `Old1`, `Old2`, `Old2n`, `Old3`.
- Дополнительно: `Ftgk_Measure`, параметры Spur (редактируются вкладкой нежелательных резонансов, `spc_spur_.cpp`, версия 4.12.1).

### `rnorm` — нормы по диапазонам

`Type`, `G`, `F(A)`, `F(B)`, `R25`, `Rmax`, `dr`, `C0`, `C0min`, `Cq`, `Tpar`. Используется `NewSpc.cpp` для автозаполнения новой спецификации по типу резонатора.

### Связанные справочники

- **`resonatortype`** — справочник типов резонаторов (`Type`).
- **`temperatureprofile`** — температурные профили: `Name`, `Temperatures`, `IntervalName`; **`profiledata`** — точки профиля: `Name`, `ProfileIndex`, `Temperature`, `N`.
- **`termo`** — табличная термокомпенсация: `Name`, `T`, `F`.
- **`spc_variant`**, **`spc_variant_data`** — варианты спецификаций (`SPC_ID`, `Name`; `spc_variant_id`, …), см. `Main.cpp`.

## 3.3. Номера изделий и маркировка

| Таблица | Назначение, поля |
|---------|------------------|
| `msk_rk` | Номера МСК: `мск` (базовый код), `мскРеал` (реальная маркировка), `КодНоменклатуры` (см. `NumberM.cpp`, `BarCodeMsk.cpp`) |
| `nomeklatura_rk` | Номенклатура РК, наименование |
| `nomeklatura_rk_psi` | Номенклатура с привязкой к имени спецификации (`SpcName`, `dialog1.cpp`) |
| `marker` | Маркировка по MSK |
| `numberall` | Привязка номеров к позициям: `Msk`, `Position`, `SNumber`, `N`, `File`, `Size`, `Machine` (`number.cpp`) |
| `LotNumbers` (Data_RQ) | Номера партий (Customer) |

## 3.4. Установки и термодатчики

| Таблица | Назначение, поля |
|---------|------------------|
| `machines` | Реестр установок: `ID`, `Name`, `IP`, `Type` (Saunders/Transat/KH7700), `Serial_N`, `M_Type` (1=W2200, 2=CNA-300, 3=KH7700), `Call_Date`, `PoverKa` (поверка), `Function`='Measure' |
| `machine_chambers` | Термокамеры: `Name` |
| `termo_datchik` | Термодатчики (ID, привязка к камере) |
| `termo_datchik_data` | Данные датчиков: `FileName`, значения температур |
| `transat`, `transatconfig` | Transat: сырые данные (`SETUPNUM`, `RINGID`, `RINGPOS`, `TEMP`, `SETPOINT`, `F0_MHZ`, `Q_K`, `R_OHMS`, `C0_PF`, `C1_FF`, `W_UW`, `L1_MH`, `F0L_MHZ`, `FL_MHZ`, `Profile`) и конфигурация (`SetupN`, `FirstTemp`, `Number`) |
| `KH7700_Temp` | Данные KH7700: `TEMP`, `XTALROW`, `FS…` |
| `KH7700_Config` | Конфигурация KH7700: `SetupN`, `Freq`, `FirstPosition`, `LastPosition`, `Temperature`, `FirstTemp` |
| `TTS100_*` | Таблицы установки TTS100 (`Data.dfm`) |
| `saunders` | Реестр файлов измерений Saunders: `FileName`, `Size`, `machine` (IP), `Archive` (0/1), `N` |

## 3.5. Фазовые шумы, старение, пары

| Таблица | Назначение, поля |
|---------|------------------|
| `Phaze_Noise` | Измерения ФШ: `MeasureID`, `MSK`, `Spc`, `Operator`, `Status` |
| `Phaze_Noise_Data` | Точки ФШ: `N`, `Freq`, `PN` |
| `Phase_Noise_Proverka` | Проверка ФШ: `ProtokolID`, `Serial`, `Status` ('Pass'), см. `Protokol_Proverke_PH.cpp` |
| `old` | Старение: `MeasureID`, `Msk`, `Spc`, флаги `M1`–`M5`, `Measure1`–`Measure5`, флаги уходов `Old1B` (`F2−F1`), `Old2B` (`F3−F1`), `Old3B` (`F3−F2`), `Old4B` (`F4−F1`), `Status`; заполняется `old.cpp` |
| `psi_par_data`, `psi_par_data_2` | Подбор пар резонаторов (`Par.cpp`) |

## 3.6. Печать и отчёты

| Таблица | Назначение, поля |
|---------|------------------|
| `print_protokol_types` | Типы протоколов: `Name`, `PMI` (0/1), `Print_Field` (имя колонки-селектора в `print_data`) |
| `print_data` | Шаблоны протоколов: `ID` (= `specification.PrintProfile`) + колонки-селекторы + BLOB с `.fr3`; загружается `frxReport1->LoadFromStream` (`protokol.cpp`, `Protokol_Print.cpp`) |
| `print_files` | Вспомогательные файлы отчётов: `Name`, BLOB (`Protokol_Print.cpp`) |
| `programs_options` | Настройки пользователя (см. [02-architecture.md](02-architecture.md)) |

## 3.7. Пользователи и служебные таблицы

| Таблица | Назначение, поля |
|---------|------------------|
| `пользователи` | Пользователи: `Name`, `Password` (открытый текст), `AccessLevel` (0=админ, 3=оператор, прочие — просмотр), `Допуск` («Администратор» и др.), `Fname`, `NName`, `PName` (ФИО), `SaundersID` (→ `programs_options`), `ID`, `PH_Login` (для ФШ) |
| `softversion` | Версии программ: `Program_ID` (9 = MeasureSQL, 16 = MeasureStart), `Version`, `Size`, `md5`, `Bin` (BLOB exe для автообновления) |
| `LOG_Measure_Start` | Лог запусков/обновлений: `_Date_`, `Version`, `User`, `Note`, `ProgramType` |
| `lianoz_new_<ID>` | Временная (ENGINE=MEMORY) буферная таблица результатов «Лианозово»: N, Msk, Operator, Spc, F, R, C0, Cq, RR, Fmaxm, Q, Intervalfg, FT, Spur, Slope, Rmax, Mono, Shum, RR1, Fptp, L, Tmin, Rc_Rb, Tmax, C0_C1, Old, Date, NN, Date1, Fmax, Fmin, Ftgk, Rtgk, Measure_Protokol_ID, `Customer`, `Dogovor` (добавлены для заказчика). DDL в `Data.dfm` |

## 3.8. Временные таблицы сессии

Создаются при входе пользователя, имя заканчивается на `_<ID пользователя>` (см. [02-architecture.md](02-architecture.md)): `numbercurrent_`, `transatconfig_`, `transat_temp_`, `lianoz_new_`, `post_process_data_`, `crystal_data_`, `setup_data_`, `configuration_`, `setup_file_headers_`, `Psi_stat_`, `KH7700_User_Config`, `PsiData_Temp_Table_`.

## 3.9. Замечания по работе со схемой

1. **Кодировка.** Соединение объявлено с `Options.Charset = 'cp1251'`; таблицы с русскими именами (`пользователи`) и русскими колонками (`мск`, `мскРеал`, `КодНоменклатуры`, `Допуск`) требуют экранирования обратными кавычками в SQL — так и сделано в коде.
2. **Нет внешних ключей/миграций.** Схема поддерживается кодом; DDL временных таблиц дублируется в `TMyScript` модуля `Data`. Изменения схемы вносятся вручную на сервере.
3. **Числа как строки.** Значения полей могут приходить как `"nan"`, пустые строки или с разделителем, отличным от локального; в новых модулях (перемер, ветка `PM_ReMeasure_Correction`) чтение выполняется только через строковые преобразования с проверкой (см. [06-remeasure-pm.md](06-remeasure-pm.md)).
