# Vulpera — TODO по навыкам, талантам и контенту

Статус на 2026-11-29. Документ на русском; технические ID и имена полей — как в клиенте/ядре.

## 1. Ветка и политика

- [x] Создана ветка `vulpera/class-racial-skills` **строго от `upstream/master`** (`87c65d926c0492e10485dafd9734e4749d08f5cc`).
- [x] `upstream` ветки установлен на `upstream/master`.
- [x] `new-content` не используется как основа; в неё ничего не пушилось.
- [x] Рабочее дерево чистое на момент создания ветки.
- [ ] Push в любую ветку — только после отдельного явного разрешения пользователя.

## 2. Уже реализовано в другой ветке (не входит в текущую)

Ветка `vulpera/starting-content`, commit `911f2cd46725918d33c2ed35c4a075b2d6a3bd31`, запушена в `origin/vulpera/starting-content`.

- [x] Стартовые квесты Vulpera: `58122`, `58124`, `58435`.
- [x] Spawn-лист НПС: `3500000001` Nilsa `160452`, `3500000002` Ambassador Blackguard `133407`, `3500000003` Chromie `167032`, `3500000004` Hagashi `124108`.
- [x] Стартеры/ендеры: `160452/58122`, `133407/58124`, `133407/58122`, `160452/58124`, `124108/58435`.
- [x] RU-локализация трёх квестов добавлена без перезаписи существующих строк.
- [x] SQL-файл `sql/updates/world/master/2026_11_29_62_world_vulpera_starting_content.sql` применён к живой БД.
- [x] VERIFY: spawns `4`; starters `160452/58122`, `133407/58124`; enders `133407/58122`, `160452/58124`, `124108/58435`; quests `3`; `ruRU` locale rows `3`.
- [x] Полная сборка: `1306/1306`, без `error C` / `error LNK`.
- [x] `worldserver` вышел в состояние `ready...` (Rev. `909630541cf1+`, `vulpera/starting-content`).
- [x] Build-fix закоммичен отдельно: `ea643476b5 Core/Auras: restore upstream aura names after master merge`.

## 3. Текущая ветка `vulpera/class-racial-skills`: сделано

- [x] Ветка создана и проверена: `## vulpera/class-racial-skills...upstream/master`.
- [x] Фоновое исследование переключено с квестов на навыки/таланты Vulpera.
- [x] Создан этот TODO-файл `doc/VULPERA_TODO.md`.
- [x] Перенесён проверенный стартовый SQL из `vulpera/starting-content`: `sql/updates/world/master/2026_11_29_62_world_vulpera_starting_content.sql`.
- [x] Стартовый SQL применён к живой БД; VERIFY: spawns `4`, starters `160452/58122,133407/58124`, enders `133407/58122,160452/58124,124108/58435`, quests `3`, ruRU locales `3`.
- [x] Добавлен SQL финального квеста разблокировки `57448`: `sql/updates/world/master/2026_11_29_62_world_vulpera_unlock_quest.sql`.
- [x] SQL `57448` применён к живой БД; VERIFY: spawns `2` (`145424` Baine, `157693` Kiro), starter `145424/57448`, ender `157693/57448`, quest `57448/174066/69497`, ruRU locale `1`. Дополнительно исправлен `npcflag=0` у `157693`: Wowhead подтверждает его как сдатчика, поэтому установлен недостающий бит `UNIT_NPC_FLAG_QUESTGIVER` (`npcflag=2`) — иначе ядро писало ошибку `creature_questender` и квест не сдавался. `145416` (другой Kiro с флагом 2) в реализацию не взят: по Wowhead сдатчик — `157693`. После перезапуска `DBErrors.log` обновился, но новых ошибок `157693` не появилось (счётчик остался на двух старых строках до фикса).
- [x] Найден и закрыт реальный core-gap: проверка achievement разблокировки расы была закомментирована в `CharacterHandler.cpp`. Восстановлена через новый prepared statement `CHAR_SEL_ACCOUNT_ACHIEVEMENTS` (`characters` + `character_achievement`) для `EnumCharacters` и `CreateCharacter`; существующий конфиг `CharacterCreating.DisableAlliedRaceAchievementRequirement` продолжает работать как override.
- [x] Добавлены C++-константы/хелперы `src/server/game/Quests/VulperaContent.h` и QuestScript в `src/server/scripts/Kalimdor/zone_orgrimmar.cpp` (регистрация в `AddSC_orgrimmar()`). Vulpera — официальный контент, поэтому скрипт **не** помещается в `scripts/Custom/`.
- [x] Добавлен SQL биндинг скрипта `2026_11_29_62_world_vulpera_quest_scripts.sql`; применён к живой БД; VERIFY: `29` строк `ScriptName='quest_vulpera_chain'` (25 квестов QuestLine 796 + `50242` + `58122`/`58124`/`58435`).
- [x] Добавлены unit-тесты `tests/game/VulperaContent.cpp` на константы и множества ID.
- [x] Новый пакет файлов из `Downloads` (`vulpera_voh_spawns.sql`, `vulpera_id_validator.sql`, `vulpera_guide_trinitycore_1215.sql`, XLSX) **не импортирован в репозиторий** — причины в разделе 4.8.

## 4. Результаты исследования (подтверждено)

### 4.1 Расовые навыки Vulpera (DB2, клиент 12.1.5.70961)

| SkillLineAbility.ID | SkillLine | SpellID | Название (ruRU) | AcquireMethod | RaceMasks | ClassMask |
|---:|---:|---:|---|---:|---|---:|
| 43040 | 2775 | 317795 | Седельные сумки альпаки | 2 (AutomaticCharLevel) | [4096,0] | 16383 |
| 43041 | 2775 | 312411 | Набор хитростей | 2 | [4096,0] | 16383 |
| 43042 | 2775 | 312198 | Сопротивление огню | 2 | [4096,0] | 16383 |
| 43043 | 2775 | 312769 | Языки | 2 | [4096,0] | 0 |
| 43044 | 2775 | 312215 | Нюх на неприятности | 2 | [4096,0] | 16383 |
| 43045 | 2775 | 312425 | Встряхнуть сумку | 2 | [4096,0] | 16383 |
| 43054 | 2775 | 312370 | Разбить лагерь | 2 | [4096,0] | 16383 |
| 43055 | 2775 | 312372 | Вернуться в лагерь | 2 | [4096,0] | 16383 |
| 43242 | 2776 | 316614 | Вульперский язык | 2 | [4096,0] | 0 |

- `SkillRaceClassInfo.db2`: `2361` → Skill 2775, Race [4096,0], Class 16383, Availability 1, MinLevel 0; `2362` → Skill 2776, Race [4096,0], Class 65535, Availability 1, MinLevel 0.
- Все расовые spell'ы `BaseLevel/SpellLevel=0`, `ContentTuningID=0`.

### 4.2 10 классов Vulpera (CharBaseInfo.db2)

В `CharBaseInfo.db2` перечислены 10 комбинаций, включая Adventurer/Искатель приключений(14), **но class 14 в реализацию не взят**: в `playercreateinfo` нет строк с `class=14`, а `CLASSMASK_ALL_PLAYABLE` исключает class 14. Итог: поддерживаются Warrior(1), Hunter(3), Rogue(4), Priest(5), Death Knight(6), Shaman(7), Mage(8), Warlock(9), Monk(10). Паладин/друид/охотник на демонов/пробудитель и class 14 недоступны.

### 4.3 Порядок изучения (ядро TrinityCore)

1. `Player::Create` — `InitStatsForLevel`, `InitTaxiNodesForLevel`, `InitTalentForLevel`, `InitializeSkillFields`, `LearnDefaultSkills()`, `LearnCustomSpells()`.
2. Login/load — `_LoadSkills` загружает `character_skills`, затем `LearnSkillRewardedSpells` для каждого skill; после — `InitTalentForLevel(); LearnDefaultSkills(); LearnCustomSpells();`.
3. Level up — `UpdateSkillsForLevel(); LearnDefaultSkills(); LearnSpecializationSpells();`.
4. `LearnDefaultSkills()` берёт навыки из `PlayerInfo::skills`, построенного `ObjectMgr::LoadPlayerInfo` из `SkillRaceClassInfo` с `Availability==1` по race/class mask.
5. `LearnSkillRewardedSpells()` по `SkillLineAbility` с AcquireMethod 2/4 учит спеллы при наличии skill/race/class/level/conditions.

Вывод: расовые навыки Vulpera **уже DB2-driven** и учатся штатным путём ядра; ручной SQL-дубляж не нужен.

### 4.4 Таланты

- Vulpera-специфичных талантов в `Talent.db2` нет.
- `SkillLineXTraitTree` не содержит деревьев для 2775/2776.
- Trait/PlayerCondition без Vulpera race-bit; таланты классовые/спековые. Расовые talent-строки не добавлять.

### 4.5 Живая БД

- `world.playercreateinfo`: 9 строк race 35, классы 1,3,4,5,6,7,8,9,10 — **есть**.
- `world.playercreateinfo_action`: race 35 actions есть для всех 9 классов.
- `world.playercreateinfo_item`: race 35 строк нет.
- `world.playercreateinfo_spell_custom`: пусто (0 строк).
- `hotfixes.skill_race_class_info`: нет строк 2775/2776.
- `hotfixes.skill_line_ability`: нет строк для 2775/2776.

### 4.6 Разблокировка, достижения и награды (Wowhead 12.1.5 + клиент DB2)

- Wowhead `quest=57448` («New Allies Among Us»): **Start** — Baine Bloodhoof `npc=145424`, **End** — Kiro `npc=157693`, награда — `item=174066` Caravan Hyena; RU-название в TDB — «Новые союзники».
- Wowhead `achievement=13206`: награда «Vulpera Race Unlocked»; `achievement=14002`: награда «Vulpera Heritage Armor», условие — 50 уровень на новом персонаже-вульпере.
- Wowhead `achievement=13207` (скрытое достижение персонажа): критерий — квест `57448`, награда — «Vulpera Race Unlocked».
- Клиент `Achievement.db2` (ruRU): `13206` Criteria_tree `71330`, `13207` → `71333`, `14002` → `82836`, `13993` → `82808`, `12478` → `65783`, `12949` → `70670`.
- Деревья критериев (`CriteriaTree.db2`/`Criteria.db2`):
  - `71330` (13206): `71331` quest `57448`, `71332` «раса при входе в игру», `71335` achievement `13207`;
  - `71333` (13207): quest `57448`;
  - `82836` (14002): quest `58435`;
  - `82808` (13993): achievement `12478`;
  - `65783` (12478): 7 сюжетных цепочек Вол'дуна (`51364`, `47874`, `50561`, `49340`, `50550`, `50702` и `65784`).
- В этом ядре таблицы `achievement_criteria_data` **нет**: `CriteriaMgr` строит критерии из клиентских DB2; `achievement_reward` используется только для титулов и почтовых предметов. Дополнительный SQL для критерий/наград не требуется.
- `QuestPOIBlob.db2`/`QuestPOIPoint.db2` для `57448`: точки `1663,-4346,26` и `1657,-4349,26` (MapID 1, UiMapID 85) — использованы для спавнов; Z/zone/area сверены с живыми спавнами Оргриммара.
- Примечание: пользовательские XLSX-гайды (`Актуальность_вульперы_12.1.5.xlsx`, `Вульперы_финальный_гайд.xlsx`) использованы **только как указатели**, не как авторитетный источник; все внесённые ID подтверждены клиентом/TDB/Wowhead.
- Расхождение гайдов: они утверждают, что требования `12478`/`12949` отменены после 10.1.5; в клиенте 12.1.5 дерево `13993` всё ещё содержит `12478`, но дерево `13206` (разблокировка) зависит только от `57448`/`13207`. Гейтинг по `12478`/`12949` в реализацию **не добавлен**.

### 4.7 C++-составляющая

- `CharacterHandler.cpp`: восстановлена проверка achievement разблокировки расы. Источник данных — существующие таблицы `characters.account` и `character_achievement`; отдельной account-wide таблицы в схеме нет. Конфиг `CharacterCreating.DisableAlliedRaceAchievementRequirement` сохранён как override.
- `quest_vulpera_chain` (`QuestScript`, `zone_orgrimmar.cpp`) привязан через `quest_template_addon.ScriptName` к 29 подтверждённым квестам. Хук `OnQuestStatusChange` только логирует смену статуса: награды, критерии и трансмог остаются за ядром/DB2, SpellScript'ы расовых спеллов **не дублируются**.
- `HandleCharCreateOpcode`: проверка achievement выполняется синхронным `CHAR_SEL_ACCOUNT_ACHIEVEMENTS` **до** асинхронной цепочки создания персонажа — так порядок запросов в цепочке не меняется (первоначальная вставка доп. запроса в цепочку сдвигала callback'и и была исправлена).
- `VulperaContent.h` — единый набор констант для скрипта и тестов; `tests/game/VulperaContent.cpp` проверяет ID и множества квестов.

### 4.8 Пакет из `Downloads` — проверен и отвергнут как источник правок

Приложенные `README_vulpera_pack.txt`, `vulpera_voh_spawns.sql`, `vulpera_id_validator.sql`, `vulpera_guide_trinitycore_1215.sql`, `Вульперы_полный_пакет_1215.xlsx` **не импортированы** в репозиторий:

- `vulpera_voh_spawns.sql`: координаты прямо помечены как расчётные (`±15–20` ярдов), используют несуществующие в master колонки `spawnMask`/`phaseMask`, зоны `457/459` вместо живых `1637/5168/5356`, GUID `12000000/12000001` вместо принятого диапазона `3500000001…`. Для квеста `57448` Wowhead указывает сдатчика `157693`, а не `145416`; оба entry существуют в TDB, но в реализацию взят подтверждённый `157693`.
- `vulpera_id_validator.sql`: синтаксически битый (`('npc',Киро,'145416')` — неспециализированные идентификаторы вместо строк/чисел), содержит прочерки `—` вместо ID.
- `vulpera_guide_trinitycore_1215.sql`: создаёт отдельную таблицу `vulpera_guide` в `world` — дублирование данных, запрещённое политикой ветки.
- Идея валидатора сохранена в виде `-- VERIFY:`-блоков в концах наших `_62`-SQL-файлов; все ID в них подтверждены клиентом/TDB/Wowhead. Позднее присланный `vulpera_validator_reference.sql` использует несуществующую в master таблицу `item_template`, поэтому как есть не применяется; рабочая версия — `doc/VULPERA_ID_VALIDATOR.sql`.

### 4.9 Сверка ID маунтов (открытый пункт из `VULPERA_TODO_draft.md`)

Подтверждено по клиентскому `Mount.db2` сборки `12.1.5.70961` (`SourceSpellID` → Mount ID); Spell-ID предметов сверены с `ItemEffect.db2`:

| Item | Название | Spell | Mount ID | Название маунта |
|---:|---|---:|---:|---|
| `174066` | Вульперская гиена / Caravan Hyena | `306423` | `1286` | Вульперская гиена |
| `161773` | Поводья алебастровой гиены | `237287` | `926` | Алебастровая гиена |
| `163576` | Удила дюнного падальщика | `237286` | `928` | Дюнный падальщик |
| `161667` | Поводья вол'дунского дюнобрюха | `275840` | `1060` | Вол'дунский дюнобрюх |

- Важно: копия `client-db2-csv-fixed/Mount.csv` **переиндексировала** ID подряд (`6…1711`, без настоящих пропусков) — там «Вульперская гиена» значится как `807`, а `1286` уже другой маунт. Для ID использовать только исходный `client-db2-csv/Mount.csv` (настоящие ID `6…3144` с пропусками). Константа `MountCaravanHyena = 1286` в `VulperaContent.h` подтверждена исходным DB2 и остаётся.
- Маунты выдаются предметами через `ItemEffect → Spell 55884 (Learn Spell)`; отдельные SQL-строки в `world` не нужны.

## 5. Предстоит реализовать

### 5.1 Расовые навыки Vulpera

- [x] Подтверждено DB2: навыки `2775`/`2776`, SkillRaceClassInfo `2361`/`2362`, SkillLineAbility `43040-43045,43054,43055,43242`, спеллы `317795,312411,312198,312769,312215,312425,312370,312372,316614`.
- [x] Подтверждено ядром: `LearnDefaultSkills()`/`LearnSkillRewardedSpells()` + `ObjectMgr::LoadPlayerInfo`/`DB2Manager::GetSkillRaceClassInfo` уже учат эти навыки автоматически; `CharacterHandler.cpp` маппит `RACE_VULPERA -> 2776`.
- [x] Ручной SQL-дубляж в `playercreateinfo_spell_custom` **не нужен** (таблица пуста, путь зависит от `StartAllSpells` и дублировал бы DB2).
- [x] Хотфиксы `hotfixes.skill_race_class_info`/`hotfixes.skill_line_ability` для этих строк **не добавляем** без подтверждённой необходимости переопределения клиент DB2.
- [ ] При финальной сверке подтвердить, что `312769 Языки` (ClassMask 0) корректно обрабатывается в игре; при расхождении — минимальный точечный фикс.

### 5.2 Классовые навыки для 10 комбинаций Vulpera

- [x] `CharBaseInfo.db2` подтверждает 10 комбинаций: 1/3/4/5/6/7/8/9/10/14.
- [x] Class skill lines имеют универсальные `RaceMasks [-1,-1]`, Availability 1: Warrior 840, Hunter 795, Rogue 921, Priest 804, DK 796, Shaman 924, Mage 904, Warlock 849, Monk 829, Adventurer 2816.
- [x] Vulpera-only class SkillLineAbility не найдено; есть только неэксклюзивные общие маски (Mage teleport 3567, Shaman Bloodlust 2825, Hunter 138430) — ручные race-строки не добавлять.
- [ ] Финальная сверка живой БД/клиента: нет ли пропущенных class-action/skill reward строк именно для race 35.

### 5.3 Порядок изучения

- [x] Порядок подтверждён кодом: creation → `LearnDefaultSkills/LearnCustomSpells`; login → load skills + `LearnSkillRewardedSpells` + defaults/customs; level-up → `UpdateSkillsForLevel + LearnDefaultSkills + LearnSpecializationSpells`.
- [x] Дублирование в SQL не требуется для DB2-driven расовых/классовых навыков.
- [ ] Если in-game проверка покажет расхождение, подготовить минимальный core-патч с точным доказательством.

### 5.4 Таланты

- [x] Расовых талантов/trait-деревьев Vulpera в DB2 не найдено (`Talent.db2`, `SkillLineXTraitTree`, Trait/PlayerCondition проверки).
- [x] Таланты классовые/спековые; расовые строки не добавляем.
- [ ] In-game smoke-check для всех 10 классов Vulpera: открытие talent UI/trait, отсутствие ошибок.

### 5.5 SQL/core и проверка

- [x] Перенесён в текущую ветку стартовый контент `58122/58124/58435` (спавны, стартеры/ендеры); SQL применён, VERIFY пройден.
- [x] Отдельный `_62` SQL для расовых/классовых навыков **не создавался**, так как подтверждённых недостающих DB-строк не найдено; дублирование DB2-driven данных запрещено.
- [x] Подтверждённый gap `57448` закрыт минимальным idempotent SQL `_62` с верхним `-- VERIFY:` и ожидаемыми результатами в конце.
- [x] Core-gap achievement разблокировки восстановлен; unit-тесты `[vulpera]` проходят (30 assertion в 2 test case).
- [x] Добавлен справочный валидатор `doc/VULPERA_ID_VALIDATOR.sql` (только SELECT): VERIFY даёт `29` биндингов скрипта, `5` ruRU-локаль, `6` кастомных спавнов, все NPC/квесты найдены. Предметы не проверяются SQL — в master нет таблицы `item_template`, они живут в клиентском `Item.db2`.
- [x] CMake reconfigure (`-DBUILD_TESTING=ON`) + полная сборка через `vcvars64.bat`: `1407/1407`, без `error C`/`error LNK`.
- [x] Подтверждён `worldserver ready...` в `Server.log` после пересборки (ветка `vulpera/class-racial-skills`, rev `87c65d926c04`); невозможность in-game smoke-check зафиксирована в §5.3/5.4.
- [ ] Новые подтверждённые gap'ы закрывать тем же шаблоном; без авторитетного подтверждения ID/механики SQL не добавлять.
- [ ] In-game проверка порядка изучения навыков и талантов; при отсутствии клиентской сессии зафиксировать как ограничение.
- [x] `git diff --check` перед коммитом — чисто.
- [x] Коммит в `vulpera/class-racial-skills`; push в `origin/vulpera/class-racial-skills` выполнен после явного разрешения пользователя. `upstream` не трогался.

## 6. Projects / backlog

- [x] Уточнено: имелся в виду GitHub Project «Vulpera».
- [ ] GitHub Project **не создан**: в открытой вкладке GitHub текущий пользователь не авторизован, пользователь сообщил, что войти не может.
- [x] В качестве единственного доступного backlog остаётся этот файл: `doc/VULPERA_TODO.md`.
- [ ] Если авторизация появится позже — перенести пункты раздела 5 в GitHub Project с теми же ID/статусами.

## 6a. Масштаб текущей ветки

- [x] Реализация контента для **всех классов Vulpera** выполняется в этой же ветке `vulpera/class-racial-skills`, без создания отдельных веток на класс.
- [ ] Охватить 9 классов, реально поддерживаемых в реализации: воин, разбойник, монах, охотник, жрец, маг, чернокнижник, шаман, рыцарь смерти. «Искатель приключений» (class 14) есть в `CharBaseInfo.db2`, но исключён: нет строк в `playercreateinfo` и `CLASSMASK_ALL_PLAYABLE` его не содержит (см. §4.5).

## 7. Жёсткие ограничения

- Встроенный браузер OpenCode **не использовать**; все WEB-поиски и проверки — только через Yandex Browser: `C:\Program Files\Yandex\YandexBrowser\Application\browser.exe`.
- Только авторитетные источники: клиент `12.1.5.70961`, TDB `1210.26091`, Wowhead/Warcraft Wiki/Blizzard.
- Yandex AI quick answers не использовать; IDs `312426`, `312427`, `312428` отвергнуты как конфликтующие с wiki.gg.
- RU/EN локализация обязательна; уже существующие `ruRU` строки не перезаписывать.
- SQL: `_62`, `DELETE`+`INSERT`, русские комментарии, один верхний `-- VERIFY:`, ожидаемые результаты в конце, `VerifiedBuild=69497`, без placeholders.
- Не пушить в `upstream/master`; push требует явного разрешения.
- Haranir исключён: в клиенте это NPC-race `Harronir` (`ChrRaces 86/91`, без `PlayableRaceBit`).
