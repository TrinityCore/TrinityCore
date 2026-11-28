# Чек-лист: реальный клиент/сервер vs порт `new-content`

**Дата:** 2026-11-28  
**Целевая версия:** TrinityCore `master` `b2fdec1183`, клиент **12.1.5.70961**, БД **TDB 1210.26091**.

Источники «реального сервера»:
- клиентские DB2 → CSV сборки 12.1.5.70961 (`Creature.csv`, `SpellName.csv`, `Item.csv`, `ItemSparse.csv`, `AreaTrigger.csv`, `QuestV2.csv`, `BroadcastText.csv`);
- живая серверная БД `world` (TDB 1210.26091) как авторитетный источник шаблонов/текстов/лута.

Источник «у нас»: ветка `new-content`, скрипты `src/server/scripts/BrokenIsles/**` и SQL `sql/updates/world/master/*62*.sql`.

> Решение пользователя: если NPC присутствует в живой БД TDB 1210, этого достаточно для порта — absence in `Creature.csv` 70961 сама по себе не является основанием для удаления.

> Рабочий процесс: каждая новая реализация получает отдельную ветвь и отдельный чек-лист в `docs/checklists/`. После успешной реализации (VERIFY, сборка, in-game проверка) ветвь мержится в родительскую, а затем — в `new-content`. Пушить `origin/new-content` или любую другую ветвь без явного разрешения пользователя запрещено.

> Дополнительное разрешение пользователя (2026-11-28): для K'aresh разрешены правки `src/server/game/**` — реализуем всё необходимое там, фиксируя каждую правку в чек-листе `docs/checklists/karesh_mechanics.md`.

---

## 1. NPC / мировые боссы и помощники

| Entry | Имя | Клиент 70961 | БД TDB 1210 | Реализовано у нас | Статус |
|---:|---|---|---|---|---|
| 99929 | Flotsam | да | да | `boss_flotsam`, спавн, лут, текст | OK |
| 102075 | Withered J'im | **нет** | да | `boss_withered_jim`, спавн | Оставлено по решению пользователя |
| 106981 | Captain Hring | да | да | `boss_soultakers`, спавн | OK |
| 106982 | Reaver Jdorn | да | да | `boss_soultakers`, спавн | OK |
| 106984 | Soultrapper Mevra | да | да | `boss_soultakers`, спавн | OK |
| 107023 | Nithogg (alternate) | да | да | нет | Исключено намеренно |
| 107338 | Electrical Storm | **нет** | да | `npc_nithogg_electrical_storm` | Оставлено по решению пользователя |
| 107353 | Static Orb | **нет** | да | `npc_nithogg_static_orb` | Оставлено по решению пользователя |
| 107544 | Nithogg | да | да | `boss_nithogg`, спавн, текст | OK |
| 107569 | Cursed Crewman | **нет** | только шаблон, без спавна | нет | Исключено |
| 108678 | Shar'thos | да | да | `boss_sharthos`, спавн | OK |
| 108829 | Levantus | да | да | `boss_levantus`, спавн | OK |
| 108879 | Humongris | да | да | `boss_humongris`, спавн, реплики | OK |
| 109331 | Calamir | да | да | `boss_calamir`, спавн | OK |
| 109456 | Wrathful Flames | **нет** | да | `npc_calamir_wrathful_flames` | Оставлено по решению пользователя |
| 109943 | Ana-Mouz | да | да | `boss_ana_muz`, спавн | OK |
| 110321 | Na'zak the Fiend | да | да | `boss_nazak_the_fiend`, спавн | OK |
| 110378 | Drugon the Frostblood | да | да | `boss_drugon_frostblood`, спавн | OK |
| 112128 | Regurgitated Marshstomper | **нет** | да | `npc_flotsam_regurgitated_marshstomper` | Оставлено по решению пользователя |
| 117239 | Brutallus | да | да | `boss_world_brutallus`, спавн | OK |
| 117303 | Malificus | да | да | `boss_malificus`, спавн | OK |
| 117470 | Si'vash | да | да | нет | Исключено (другой босс) |
| 121124 | Apocron | да | да | `boss_apocron`, спавн | OK |

## 2. Пробелы по NPC (кандидаты на восполнение)

- [ ] **109946 Fel Geyser / 109948 Lesser Minion** — шаблоны в TDB есть, спавнов нет, в клиенте 70961 отсутствуют. Спеллы `218823`, `197217`, `197221/197222` в `SpellName.csv` подтверждены, но единственные координаты из дампов 7.3.5 относятся к `map 1009`, а не к `map 1220`. **Не добавлять** без авторитетных координат на Broken Isles.
- [ ] **AT `7965`** (Gaseous Cloud у Ana-Mouz) — отсутствует в клиентском `AreaTrigger.csv` и в TDB; кастом, исключён.

## 3. Spell-биндинги

Все 20 привязок `spell_script_names` present в `SpellName.csv` 70961 и добавлены в `_62`:

`212836`, `212837`, `212867`, `212889`, `216427`, `216817`, `217893`, `217986`, `219045`, `219493`, `220295`, `220340`, `220367`, `223357`, `223374`, `223614`, `233484`, `233566`, `233614`, `241498`.

Исключены как не дающие эффекта: `212841` (пустой `Register()`), `219591` (no-op), старая опечатка `220377` заменена на `220367`.

## 4. Реплики, лут, AreaTrigger

- **13 реплик:** BT-ID есть в hotfix-базе, но отсутствуют в клиентском `BroadcastText.db2` и `hotfix_blob` 70961 → `BroadcastTextId=0`, RU-текст перенесён в `creature_text_locale`. OK.
- **132 строки лута:** все положительные item ID есть в `Item.csv`/`ItemSparse.csv` 70961; отрицательная ссылка `1155` пропущена; `LootID = Entry` выставлен. OK.
- **AT `7053`, `7411`, `7480`, `7625`, `7630`, `7640`, `7650`, `7873`, `9466`:** в клиенте и TDB отсутствуют; AT-классы в коде есть, но не привязаны. Кастом-биндинги не добавляются.

## 5. Выполненные восполнения

- [x] Хумонгрис: восстановлены `Talk()` для Fire Boom / Ice Fist / Make Snow (`db2b9a3a94`).
- [x] Drugon: удалён кастомный `UNIT_FLAG_REMOVE_CLIENT_CONTROL` (`995bf28d51`).
- [x] Версия клиента в документации и SQL-комментариях исправлена на 12.1.5.70961 (`a570eb0ec5`).
- [x] Трёхсторонняя проверка ID (клиент / БД / код) выполнена.

## 6. Аудит веток `Nyr97/TrinityCore` — завершён

Проверено 59 веток (blobless-клон, `git grep`/`ls-tree`, без правок репозитория и БД). Применимого контента в границе `BrokenIsles/** + SQL _62` **не найдено**:

- 35 веток — чистые правки `src/server/game/**` поверх `6305a055da` (2026-11-15), без контента;
- контентные ветки (`master_MasteryGrace`, `master_Photosynthesis`, `master_FocusedMending`, `master_SpellDiminish`, `SOD_sylvanas_p1`, Silverpine, druid/priest) — либо уже есть в нашем `master`, либо лежат в `Spells/Shadowlands/EasternKingdoms` и требуют правок `game/**`;
- целевые ID в ветках форка отсутствуют; все 22 интересовавших нас ID уже покрыты нашими `_62`;
- ID `102075`, `107338`, `107353`, `107569`, `109456`, `112128` отсутствуют во **всех** CSV клиента 70961, а не только в `Creature.csv` — это записи живой БД/кастом; решение «оставить» для пяти из них сохраняется, `107569` исключён;
- AT `7053/7411/7480/7625/7630/7640/7650/7873/9466` в форке нет, в клиенте 70961 (`AreaTrigger.csv`, макс. ID 3707) и в TDB тоже нет; в `_62` они только в комментариях.

## 7. Инвентаризация и порт Ny'alotha / Castle Nathria — завершены

Источник: `Garona0125/Shadowlands-source-9.1` (`Nyalotha/` — 16 файлов, `Shadowlands/Revendreth/CastleNathria/` — 13 файлов) и DekkCore 10.1. В нашем `origin/master` оба рейда отсутствуют.

Ключевые факты по критериям порта:

| Проверка | Результат |
|---|---|
| NPC-ID из заголовков источников | 145 уникальных (`NPC_*`) |
| Присутствуют в клиентском `Creature.csv` 70961 | **2 из 145** (`158041` N'Zoth, `160291` Ashwalker Assassin) |
| Есть шаблоны в живой `world.creature_template` | 140 из 145, но все с пустым `ScriptName` |
| Спавны в живой `world.creature` | **0** |
| `creature_text` / `creature_loot_template` | 0 для проверенных боссов |
| `instance_template` для карт 2217 / 2296 | 0 строк |
| Клиентские `Map.csv` 2217 / 2296 | обе карты есть |
| Адаптация API 9.x → 12.1.5 | `EnterCombat`→`JustEngagedWith` (~42), `SELECT_TARGET_*`→`SelectTargetMethod` (~113), `DoModifyPlayerCurrencies`, `SetSummonerGUID`, `SetNativeDisplayId`, `DespawnCreaturesInArea`, `RegisterAreaTriggerAI`, `RemoveAllAreaTriggers` |
| Кастом-признаки в исходнике | `npc_wrathion_special` прямо помечен «used as custom mini event»; телепорты между лифтами |

**Итог по порту (по отдельному разрешению пользователя):** перенесены 22 boss-AI и 2 instance-скрипта, адаптация API 9.x → 12.x вынесена в `raid_port_helpers.h` без правок `src/server/game/**`; `ScriptLoader.cpp` не изменялся, регистрация идёт в `shadowlands_script_loader.cpp`. Сборка `scripts` проходит без ошибок. Применены `_62` SQL: `instance_template` для `2217/2296`, 772 спавна `gameobject` (2 + 770), 9 spell-биндингов; `VERIFY` на живой БД подтверждает ровно эти строки.

**Осталось без источника:** спавны NPC (в 9.x-дампе координат нет), тексты/лут, точные actor ID для разговоров Wrathion. `105602 Vindicator Boros` не портируется — авторитетного серверного C++/SQL в разрешённой зоне нет, `121756` из DekkCore — другой NPC. Кастомные `500501`/`500528`/`161720` из `nyalotha.cpp` не перенесены вместе с самим файлом: это не Blizzlike-механика.

## 8. Инвентаризация заглушек — завершена

- В-source 9.x: `zone_ardenweald.cpp`, `zone_bastion.cpp`, `zone_maldraxxus.cpp`, `zone_revendreth.cpp`, `zone_castle_nathria.cpp` (~737 байт) содержат только лицензию и пустое `void AddSC_...() {}` — переносить нечего.
- Много нулевых файлов (`Boss_*.cpp`, `*.h`, `zone_theater_of_pain.cpp`, `HallsOfAttonement/*`, `SanguineDepths/*`) — тоже пусты.
- `instance_nyalotha.cpp` содержит только телепорт при `DATA_WRATHION == DONE` и `RegisterInstanceScript(..., 2217)`; без шаблона инстанса и спавнов в БД не работает.
- В нашем `origin/master` в `Shadowlands/**` и `BrokenIsles/**` нет почти пустых заглушек (только заголовки и script loader) — восполнять нечего.

## 9. Текущая версия 12.1.5.70961: инвентаризация и адаптации

| Проверка | Результат |
|---|---|
| `playercreateinfo` в живой БД | 281 строка |
| Комбинаций раса/класс в клиенте | 308 |
| Реальные пропуски | только `24:6` и `29:12`; шаблоны скопированы из `26:6` и `10:12`, по 6 действий каждый |
| Классы `14`/`15` | client-only service псевдоклассы, не входят в `CLASSMASK_ALL_PLAYABLE`; строк не добавлено |
| `player_xp_for_level` | пустая таблица допустима: XP берётся из `sXpGameTable`/клиентских `gt/` |
| `quest_template` / `quest_template_addon` / `quest_details` / `quest_offer_reward` / `quest_objectives` / `quest_template_locale` | 48469 / 15251 / 11708 / 21113 / 61510 / 416867 строк |
| Квестовые хуки в `.cpp` | 29 файлов, 9 подклассов `QuestScript` |
| Диалоги квестов | `AcceptConversationID`/`RewardConversationID` добавлены в `quest_template_addon` и базовую схему; для всех существующих квестов `NULL`, поведение не меняется |
| Локаль | только `dbc/ruRU`; `worldserver.conf`: `DBC.Locale = 8`; enUS-база новых текстов хранится в SQL |
| Runtime | `dbc`/`maps`/`gt` скопированы, `vmaps` собраны из клиентских `Buildings`, `worldserver` доходит до `ready...`; фатальных ошибок по квесту `42269` нет |

Квест `42269` «The Soultakers»: Warcraft Wiki подтверждает `start=Automatic`, Epic Elite World Quest, +500 Valarjar и цели `106981/106984/106982`; в живой БД уже есть награда репутацией (`faction 1948`, `value 7`), в клиенте — `QuestV2CliTask 42269`, `QuestObjective 283998/283999/284000` и `QuestPOIBlob 42928/47332` на `map 1220`. Готовых записей в клиентском `BroadcastText.db2` и `hotfix_blob` нет; тексты есть в `hotfixes.broadcast_text` и `broadcast_text_locale`: `111177`/`111179` с EN-базой и RU-переводом. Дубли в `quest_request_items`/`quest_offer_reward` и их `*_locale` отсутствуют.

Поскольку ядро не заполняет `WorldQuestUpdateResponse`, добавлен `PlayerScript` `player_quest_42269_soultakers`: он выдает квест при `OnLogin`/`OnMapChanged`/`OnUpdateZone`, если игрок на `map 1220` в пределах 100 ярдов от подтверждённого спавна Soultrapper (`4878.42, 520.09`), квест не взят/не награждён и проходит `CanAddQuest`/`CanTakeQuest`. Новых NPC, координат и текстов нет. `SpecialFlags=4` отражает Automatic; диалоговые ID остаются `NULL`, потому что локальные DB2 не содержат `ConversationActor`/`ConversationTemplate`.

### 9.1. Стартовые цепочки рас

Полная инвентаризация по клиенту `12.1.5.70961` и живой БД `TDB 1210.26091` выполнена. Подтверждённые правки внесены в `2026_11_28_62_world_racial_start_chains.sql`:

- Zandalari: `55137 → 55138`. В живой БД не было ни `RewardNextQuest`, ни `quest_template_addon`; клиентский `QuestLineXQuest` задаёт порядок `0/1` в линии `918` «Союзники Орды», обе строки имеют race mask Zandalari.
- Dark Iron: у `51486` «Fer the Alliance» `RewardNextQuest` указывал на `50305` из цепочки Void Elf. По линии `783` «Союзники Альянса» и race mask `2048` правильное продолжение — `53500`; `quest_template_addon` уже имел `NextQuestID=53500`, у `53500` уже стояло `PrevQuestID=51486`.

Остальные расхождения не являются доказанными дефектами и не исправляются без источника:

- `84423 → 84424` (Dracthyr): клиентский task даёт `FiltCompletedQuest=84423`, но в репозитории цепочка прямо помечена неподтверждённой (`2026_11_27_49_world_dracthyr_evoker_followup_quest_links.sql:14-15`).
- `30987 → 30988` и `31013 → 31014` (Pandaren Alliance/Horde): в клиенте нет task/POI/QuestLine для продолжений.
- Отсутствующие стартеры у allied-race root-квестов (`49773`, `49933`, `51485`, `55137`, `58122` и др.) не восстанавливаются: в `Creature.csv` для них нет NPC, а создавать спавны по отсутствию записи запрещено.
- Пустые тексты `7493`/`7497` не выдумываются: этих ID нет в `QuestV2CliTask.csv`, авторитетного источника нет.
- Human/Northshire NPE, Gilneas, Earthen, Prayer Circle и квест `25839` остаются в неизменном виде.
- Haranir исключён по решению пользователя: в клиенте `12.1.5.70961` это NPC-раса `Harronir` (`ChrRaces 86/91`, без `PlayableRaceBit`), Wowhead-гайд относится к PTR `12.1.7`, а цепочка `86883–86898` является unlock-кампанией Harandar. Квесты есть в живой БД с `VerifiedBuild=69497`, но в реализацию не включаются.

## 10. K'aresh: редкие NPC, сокровища и книги лора

SQL `2026_11_28_62_world_karesh_rares_treasures.sql` применён к живой БД, `VERIFY` совпал.

| Проверка | Результат |
|---|---|
| Карта / зона | `map 2738`, `area 15336`; Тазавеш — подзона `15781` |
| Редкие NPC | 19 спавнов по `/way` Wowhead-гайда, `guid 2738000001..2738000019` |
| Объекты | 27 критериев `42741` + объект гайда `502485` + 10 книг `60890` = 38 спавнов, `guid 2738001001..2738001038` |
| Лут NPC / объектов | 8 / 47 строк; вероятности = `count/outof` карточек Wowhead |
| Шаблоны | 13 отсутствующих `gameobject_template` добавлены с `VerifiedBuild=69497`; `displayId 529539=105608` подтверждён карточкой |
| Локаль | 38 строк `gameobject_template_locale` для `ruRU`; базовые имена — enUS, дублей нет |

Источники координат: `/way` гайда авторитетнее пинов `[pin]`; X/Y пересчитаны по границам UiMap `#2371`/`#2472`, Z и `areaId` — из `.map` сборки 12.1.5.70961. Для дыр в тайлах (флаг `9`, нет массива высот) применён задокументированный `gridHeight=-456.8842`.

Раньше эти механики считались неподдерживаемыми ядром, и объекты/NPC спавнились в обычной фазе (`PhaseId=0`) как временное решение. По решению пользователя все они реализуются в одной ветви `karesh/phase-diving` с одним чек-листом `docs/checklists/karesh_mechanics.md`: фаза `phase-diving` и эффект «Скрытое за гранью», вызовы Warrant `239314`/`236967`, 4 баффа для Heka'tamos, прыжки Malek'ta, цепочка `233794 → 233799 → 503375`, spell `471549`, buff `1213857`, глайдер `109076`/предмет `242371`, механику 19 rare NPC. Правки `src/server/game/**` разрешены.

Серверная часть реализована и проверена: `_62` SQL `2026_11_29_62_world_karesh_mechanics.sql` применён, VERIFY совпал (13/13), `worldserver.exe` собран (`BUILD_EXIT=0`) и дошёл до `ready...`, ошибок загрузки новых скриптов/SQL нет. Остаются in-game тесты клиентом 12.1.5.70961 и открытые позиции без авторитетного источника (gossip/text ID для Ihya и братьев, use-spell для приманок, GO-ID для swirlies/платформ, Phase Orbs). Use-эффекты `109076 → 126389` и `242371 → 1231999 → 1214374` подтверждены клиентскими `ItemXItemEffect.csv`/`ItemEffect.csv`; `242371` — напиток для фазового доступа, а не глайдер. Подробности — в `docs/checklists/karesh_mechanics.md`.

Документированные расхождения: `387853` и `502485` — разные объекты с одним именем, оба заспавнены в точке `75.0 55.3`; гайд и текущие карточки Wowhead расходятся в луте `499082`/`499086`, взяты текущие карточки; `244915` у `232108` показан без доли и выдан гарантированно; у `529537`/`548010` сохранён `VerifiedBuild` исходных строк. Оба косметических посоха «Отвердевшая ветвь Джанаа» (`243006`) и «Отвердевший прут Феннада» (`243018`) входят в лут `529539`.

## 11. Открытые работы

- [x] Стартовые шаблоны `24:6` и `29:12` добавлены и проверены `VERIFY`.
- [x] Колонки `AcceptConversationID`/`RewardConversationID` добавлены в базовую схему и живую БД.
- [x] Квест `42269` получить/сдать можно через серверную адаптацию; SQL и текст проверены.
- [x] Стартовые цепочки рас: инвентаризация завершена, разрывы `55137 → 55138` и `51486 → 53500` исправлены и проверены `VERIFY`.
- [x] Haranir исключён: в `12.1.5` он не игровая раса, а гайд Wowhead — PTR `12.1.7` и unlock-цепочка.
- [ ] Неподтверждённые связи `84423 → 84424`, `30987 → 30988`, `31013 → 31014` и стартеры allied-race root-квестов — без авторитетного источника не добавлять.
- [ ] Полноценный world-quest UI (`WorldQuestUpdateResponse`), POI и actor/conversation ID для `42269` — нет авторитетного источника в доступных DB2.
- [ ] enUS-файлы `dbc` для локального сервера — локально доступен только `dbc/ruRU`.
- [ ] Проверка, что пять NPC без `Creature.csv` (102075, 107338, 107353, 109456, 112128) корректно отображаются в рантайме 12.1.5 (решение — оставить).
- [x] Решение по Ny'alotha / Castle Nathria: порт как новый контент разрешён и выполнен без правок `game/**` (локальные обёртки в `raid_port_helpers.h`), SQL применён.
- [ ] Если появится снифф 9.1.5: добавить спавны NPC, тексты/лут и actor ID для разговоров Wrathion.
- [x] `105602 Vindicator Boros`: не портировать — авторитетного серверного C++/SQL в разрешённой зоне нет; DekkCore `121756` относится к другому NPC.
- [ ] Что делать с 8 «живыми» спавнами Broken Isles с пустым `ScriptName`, но с лутом/репликами (91419, 91544, 93967, 97004, 102478, 105602, 105908, 111109; в клиенте 70961 только `105602`, а `105908` уже скриптуется в `zone_orderhall_rogue.cpp`).
- [ ] Проверка, что пять NPC без `Creature.csv` (102075, 107338, 107353, 109456, 112128) корректно отображаются в рантайме 12.1.5 (решение — оставить).
- [ ] Доработка чека по «живым» спавнам Broken Isles с пустым `ScriptName`, но с лутом/репликами (кандидаты 91419, 91544, 93967, 97004, 102478, 105602, 105908, 111109; из них в клиенте 70961 только `105602`, а `105908` уже скриптуется в `zone_orderhall_rogue.cpp`).
- [x] K'aresh: 19 редких NPC, 38 объектов и лут добавлены `_62` SQL, `VERIFY` на живой БД совпал.
- [x] Серверная реализация оставшихся механик K'aresh: ветвь `karesh/phase-diving`, чек-лист `docs/checklists/karesh_mechanics.md`, VERIFY и сборка пройдены.
- [ ] In-game тесты клиентом 12.1.5.70961 для phase-diving, Warrant, Ancient Coffer, Heka'tamos, Ihya, Mail Overflow, Malek'ta, глайдера и механик 19 rare NPC.
- [x] Phase-diving и «Скрытое за гранью», Warrant, Ancient Coffer, Heka'tamos, Ihya, Mail Overflow, Malek'ta, глайдер и механики 19 rare NPC — в одной ветви, без разделения на дополнительные ветви.
