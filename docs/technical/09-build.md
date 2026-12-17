# 9. Сборка и зависимости

## 9.1. Требования к среде

| Компонент | Версия/условие |
|-----------|----------------|
| IDE | **Embarcadero (Borland) C++ Builder 6** (файл проекта `MeasureSQL.bpr`, `VERSION value="BCB.06.00"`) |
| ОС сборки | Windows (проект 32-бит, VCL) |
| Драйвер БД | MyDAC for CBuilder 6 (CoreLab) |
| Сторонние библиотеки | Полный набор из раздела 9.3 в каталоге `D:\Borland_LIB\` |

Собрать проект на другой IDE/версии без значительных доработок нельзя: используются библиотечные пакеты, существующие только под BCB6.

## 9.2. Структура проекта

- **`MeasureSQL/MeasureSQL.bpr`** — основной проект (`MeasureSQL.exe`); точка входа `MeasureSQL.cpp`, ресурс `MeasureSQL.res`.
- **`MeasureSQL/SaundersSQL.bpr`** — вспомогательный проект.
- Все модули перечислены в `.bpr` в секции `<FILE ...>`; формы (`FORMNAME`) связывают `.cpp`/`.dfm`.

## 9.3. Внешние библиотеки и пути

Из `MeasureSQL.bpr` (значения фактические, на момент коммита):

### Статические библиотеки (`<LIBRARIES>`)

```
lmd70_b6.lib, clinetsuiteb6.lib, dacvcl60.lib, mydacvcl60.lib, frxe6.lib,
FS6.lib, frxDB6.lib, FSDB6.lib, fqb60.lib, TeePro8C6.lib
```

### Пакеты времени выполнения (`<PACKAGES>`)

- стандартные BCB6: `vcl`, `rtl`, `dbrtl`, `adortl`, `vcldb`, `vclx`, `bdertl`, `vcldbx`, `ibxpress`, `dsnap`, `cds`, `bdecds`, `qrpt`, `visualclx`, `indy`, `bcb2kaxserver` и др.;
- MyDAC: `dac60`, `dacvcl60`, `CRControls60`, `mydac60`, `mydacvcl60`, `mySQLDACBCB6`;
- FastReport: `frx6`, `frxe6`, `frxDB6`, `frxcs6`, `FS6`, `FSDB6`, `fqb60`, `FSBDE6`, `frxBDE6`, `FSADO6`, `frxADO6`, `FSIBX6`, `frxIBX6`, `frxDBX6`;
- TeeChart 8: `Tee8C6`, `TeeUI8C6`, `TeePro8C6`, `TeeGL8C6`, `TeeDB8C6`, `TeeWorld8C6`, `TeeImage8C6`, `TeeQR8C6`, `TeeLanguage8C6`;
- UI: `RaizeComponentsVcl`, `RaizeComponentsVclDb`, `lmd70_b6` + LMD-пакеты, `ECLPackb6`, `acntBCB6_R` (AlphaControls), `AdvGlassButton` и др. (TMS Component Pack), `TVr*` (TMS Instrumentation Workshop), DevExpress (`cxLibraryVCLC6`, `dxThemeC6`, `cxEditorsVCLC6`, `cxDataC6`, `cxExtEditorsVCLC6`, `cxPageControlVCLC6`, `cxGridVCLC6`);
- прочее: `AbkStdCB6`, `AbkDBStdCB6` (Abbrevia), `QImport3RT_C6`, `QExport3RT_C6`, `vcwb6` (Clever Internet Suite), `vclZipForgeb6`, `adgrmc6`, пакеты `esbpcs_*` и `jpmopen*` (ESBPCS).

### Каталоги (`<INCLUDEPATH>`, `<LIBPATH>`)

Помимо стандартных каталогов `$(BCB)`:

```
D:\Borland_LIB\FasfReport\LibBCB6
D:\Borland_LIB\ESBPCS4\bcb6
D:\Borland_LIB\TMS Instrumentation Workshop v1.4.5\
D:\Borland_LIB\RC4\Lib\BCB6
D:\Borland_LIB\tmssoftware\TMS Component Pack
D:\Borland_LIB\CoreLab\MyDac for CBuilder 6\ (Include, Lib)
D:\Borland_LIB\TeeChart\Sources\Compiled\Builder6\ (Include, Lib, Lib\Obj)
D:\Borland_LIB\Clever Internet Suite\Lib\CB6 (Include)
```

> Если библиотеки расположены иначе — скорректируйте `INCLUDEPATH`/`LIBPATH` в `.bpr` либо положите библиотеки по указанным путям.

## 9.4. Опции компиляции

- `USERDEFINES = _DEBUG` (отладочный define проекта);
- `SYSDEFINES = NO_STRICT`;
- `CFLAG1`: `-Od -H=$(BCB)\lib\vcl60.csm -Hc -Q -Vx -Ve -X- -r- -a8 -6 -b -d -k -y -v` — отладочная конфигурация: без оптимизации (`-Od`), с отладочной информацией (`-y -v`), байт-выравнивание (`-a8`), компиляция под Pentium Pro (`-6`), `char` — signed (`-b`), `double` — 8 байт (`-d`);
- компоновщик — `ilink32`.

## 9.5. Порядок сборки

1. Установить Borland C++ Builder 6 и разложить библиотеки по путям из 9.3 (или поправить пути).
2. Открыть `MeasureSQL/MeasureSQL.bpr`.
3. Выполнить **Project → Make MeasureSQL** (или Build). Проект собирает ~85 `.cpp`-модулей; самые крупные — `Main.cpp` (~16 тыс. строк) и `PM.cpp` (~4.8 тыс.).
4. Результат — `MeasureSQL.exe` рядом с проектом.
5. Установить на АРМ: разместить exe, зарегистрировать версию в таблице `softversion` (`Program_ID = 9`, `Version`, `Size`, `md5`, BLOB `Bin` для автообновления) — см. [08-integration.md](08-integration.md).

## 9.6. Известные особенности репозитория, влияющие на сборку/работу

1. **Кодировка файлов — cp1251.** При просмотре/правке в современных редакторах и Linux-инструментах используйте перекодировку (`iconv -f cp1251 -t utf-8`), но сохраняйте обратно в cp1251, иначе BCB6 «поломает» русский текст в формах и комментариях.
2. **В репозитории лежат бинарные артефакты** (`.obj`, `*.~cpp`, `*.~h`, `*.~dfm`, `*.ddp`) — резервные копии редактора BCB и старые объектные файлы. При сборке они не мешают, но в репозиторий их вносить не следует (см. рекомендации по `.gitignore` ниже).
3. **Присутствуют «мёртвые» копии модулей** (`SpektrOLD.cpp`, `oldview.cpp`, `number.~cpp` и т.п.), не входящие в список компиляции `.bpr` — руководствуйтесь списком файлов в проекте.
4. **`.dfm` содержит параметры подключения по умолчанию** (сервер, учётная запись). Коммитить изменения этих полей нежелательно; используйте реестр АРМ для переопределения.
5. В репозитории несколько веток (`KH7700`, `Mes1`, `CL_Correction`, `PsiData_temp_Table`, `main`, `PM_ReMeasure_Correction`); активная разработка перемера ведётся в ветке `PM_ReMeasure_Correction`.

## 9.7. Рекомендации по `.gitignore` (для будущих коммитов)

```
*.obj
*.~*
*.ddp
*.local
*.tds
*.res
```

Это исключит резервные копии BCB и объектные файлы из истории (текущая история остаётся без изменений).

## 9.8. Развёртывание (сводка)

| Шаг | Действие |
|-----|----------|
| 1 | Создать/обновить БД `coordinator` (схема — см. [03-database.md](03-database.md)) |
| 2 | Завести пользователей в `пользователи` (`AccessLevel`: 0 — админ, 3 — оператор), для каждого — запись в `programs_options` (`пользователи.SaundersID`) |
| 3 | Заполнить справочники: `machines` (установки), `specification` (+`rnorm` для автонорм), `resonatortype`, температурные профили, шаблоны `print_data`/`print_protokol_types` |
| 4 | На АРМ прописать в реестре `HKCU\SOFTWARE\MORION\MeasureSQL`: `IP`, `Port`, `Login`, `Password` (сервер БД), `Version`, `Path` |
| 5 | Положить `MeasureSQL.exe` (и `MeasureStart.exe` при использовании лаунчера), настроить `programs_options` (каталоги, FTP) |
| 6 | Зарегистрировать версию в `softversion` (`md5` exe) — иначе программа потребует «обновление» |
