# Чек-лист: K'aresh — полная серверная реализация механик

**Ветка:** `karesh/phase-diving` (создана от `K'aresh`)  
**Дата:** 2026-11-29  
**Статус:** серверная реализация и проверки БД/сборки выполнены; in-game тесты клиентом ожидают запуска  
**Цель:** реализовать все оставшиеся механики K'aresh из гайда Wowhead — phase diving, видимость «за гранью», вызовы Warrant, Ancient Coffer, Heka'tamos, Ihya, Mail Overflow, Malek'ta, глайдер и механику редких NPC. Правки `src/server/game/**` пользователем разрешены.

Название ветви `karesh/phase-diving` сохраняется по решению пользователя, но зона ветви расширена: в ней реализуются **все** механики K'aresh одним чек-листом.

## Правила реализации

- Основная работа — в `sql/updates/world/master/*_62*.sql` и `src/server/scripts/Karesh/**` (retail-стиль: отдельная директория K'aresh и свой `karesh_script_loader.cpp`).
- `src/server/scripts/Custom/**` остаётся только для старых адаптаций; новые K'aresh-скрипты туда не кладём.
- Правки `src/server/game/**` разрешены; каждую такую правку фиксировать отдельным пунктом в этом чек-листе и проверять сборкой.
- `master` не трогать; `origin/new-content` и `origin/K'aresh` не пушить без явного разрешения.
- Источники только подтверждённые: клиент DB2 **12.1.5.70961**, живая БД `world` **TDB 1210.26091**, Wowhead/Warcraft Wiki/Wowpedia. Выдумывать ID, координаты, тексты и механики запрещено.
- `/way` Wowhead-гайда авторитетнее `[pin]`; Z и `areaId` брать из клиентских `.map` сборки `12.1.5.70961`.
- Новые `.cpp` регистрировать в `src/server/scripts/Karesh/karesh_script_loader.cpp`; генерируемый `ScriptLoader.cpp` не редактировать; после добавления `.cpp` переконфигурировать CMake.
- Локализация RU/EN обязательна; базовые строки — `enUS`, без дублей. Проверять `BroadcastTextId` и уже существующие `*_locale`.
- SQL: идемпотентный `DELETE` + `INSERT`, русские комментарии, один верхний `-- VERIFY:`, ожидаемые `-- VERIFY` результаты в конце, `VerifiedBuild=69497`, новые таблицы с префиксом `mod_xxx_`.

## Источники

- Основной K'aresh guide Wowhead (гайд и `/way`): сохранённая разметка в `C:\Users\Orel\.local\share\opencode\tool-output\tool_22326f5d6001M1a9zDZzyryhY6`, хвост в `C:\Users\Orel\AppData\Local\Temp\opencode\karesh_guide_tail.txt`.
- Wowhead, Phase Diving guide `30314`: `https://www.wowhead.com/guide/the-war-within/phase-diving-unlock-rewards`
- Wowhead, Reshii Wraps guide `30321`: `https://www.wowhead.com/guide/the-war-within/reshii-wraps-artifact-cloak-unlock-upgrade`
- Клиент DB2 `12.1.5.70961`: `Phase.csv`, `SpellEffect.csv`, `SpellName.csv`, `Spell.csv`, `Item.csv`, `ItemSparse.csv`, `AreaTrigger.csv`, `Creature.csv`, `GameObject.csv`.
- Живая БД: `spell_dbc`, `serverside_spell`, `serverside_spell_effect`, `spell_script_names`, `gameobject_template`, `creature_template`, loot-таблицы.

## Подтверждённые технические факты

- Ауры ядра: `SPELL_AURA_PHASE = 261`, `SPELL_AURA_PHASE_GROUP = 326`, `SPELL_AURA_PHASE_ALWAYS_VISIBLE = 327`.
- API: `PhasingHandler::AddPhase`, `RemovePhase`, `AddPhaseGroup`, `RemovePhaseGroup`; `DEFAULT_PHASE = 169`.
- Таблицы `serverside_spell` и `serverside_spell_effect` существуют в живой БД (4402 заклинаний в исходной БД, 4392 загружено сервером после синхронизации).
- Для кастомных эффектов использовать серверные записи с явно задокументированными кастомными ID, не выдавая их за Blizzard-ID.
- GameObject AI не имеет `OnUse`; доступные хуки: `OnGossipHello`, `OnGossipSelect`, `OnReportUse`, `OnLootStateChanged`, `OnStateChanged`; прямое использование — через `GameObject::Use(Unit*, bool)`.
- Доступны `WorldObject::SummonCreature`, `WorldObject::SummonGameObject`, `Unit::AddAura`.
- Клиентские phase-diving эффекты используют ауру `260` (`SPELL_AURA_SCREEN_EFFECT`) с misc `2339|7`, `2267|7`, `2269|7`. Ядро не имеет отдельной ауры `PHASE` с номером 260, поэтому реализация делает фазы через `AuraScript` + `PhasingHandler`, а не прямым импортом ауры.
- `SPELL_AURA_TRIGGER_SPELL_ON_STACK_AMOUNT = 542` помечена в ядре как NYI; для `1240110` триггерыпрыжков реализованы через `PlayerScript::OnPlayerJump`.

## Подтверждённые ID из гайда/карточек

| Тип | ID | Название / назначение |
|---|---:|---|
| Spell | `1240235` | The Callous Gale |
| Spell | `1240217` | The Ephemeral Flame |
| Spell | `1240233` | The Fractured Earth |
| Spell | `1240237` | The Bracing Spray |
| Spell | `1240110` | Noticing You |
| Spell | `471549` | Flickering Lantern |
| Spell | `1213857` | Mail Overflow |
| Spell | `1243672` | Repulsive Gaze |
| Item | `239314` | Arcane Lure — вызов Arcana-Monger So'zer |
| Item | `236967` | Grubber Lure — вызов Grubber |
| Item | `233794` | Ancient Coffer part: broken caravan |
| Item | `233799` | Ancient Coffer part: underwater near Oasis waterfall |
| Object | `503375` | Ancient Coffer part: ruined tower in Castigaar |
| Object | `553513` | Brazier of Elemental Union — Heka'tamos |
| Object | `503837` | Mailroom объект, даёт `1213857` |
| Object | `503823` | Сундук после Mail Overflow |
| Item | `242371` | Кипучая зи'буча — доступ к фазам/островам (не глайдер) |
| Item | `109076` | Glider |
| NPC | `233881` | Ihya |
| NPC | `234113` | M'alim |
| NPC | `234112` | Naji |
| NPC | `234075` | Sahra |
| NPC | `245997` | Malek'ta — призыв после прыжков |

Координаты всех 62 точек уже переведены в `C:\Users\Orel\AppData\Local\Temp\opencode\karesh_coords.tsv` (X/Y/Z/area, без `NULL` Z).

## 1. Общее исследование

- [x] Дочитать весь основной K'aresh guide и выписать все подтверждённые spells/items/NPC/GO и `/way`.
- [x] Прочитать guide `30314` и `30321` целиком, выписать все шаги, spells, items и условия.
- [x] Проверить все найденные ID в `SpellName.csv`, `ItemSparse.csv`, `Phase.csv`, `SpellEffect.csv`.
- [x] Сверить найденные ID с живой БД; отсутствующие шаблоны добавлять только при наличии авторитетного источника.
- [x] Заполнить таблицу неизвестных ID — известные значения заполнены, без авторитетных источников поля оставлены открытыми.

| Компонент | ID | Источник | Комментарий |
|---|---:|---|---|
| Фаза K'aresh (обычная) | `169` | ядро, `DEFAULT_PHASE` | базовая фаза |
| Фаза «за гранью» | `2339` | клиент `Phase.csv` | phase diving |
| Spell погружения / выхода | `1219692 → 1219699`; выход `1219701` | клиент `Spell.csv`/`SpellEffect.csv` | `1219699` и `1259207` — аура `260` misc `2339|7` |
| Аура видимости | `260` | клиент `SpellEffect.csv` | реализовано через `PhasingHandler`, ядро использует `261`/`326`/`327` |
| Item/Spell Reshii Wraps | item `235499`, quest `89380` | guide `30314/30321` | spell-эффекты экипировки известны только частично |
| Фазовые кондуиты / порталы GO | `503267`, `516991`, `527623`, `544149` | guide + живая БД | `gossipID 57023` — серверный свободный диапазон, клиентского ID нет |
| 4 баффа Heka'tamos | `1240235`, `1240217`, `1240233`, `1240237` | guide + клиент | бразьер `553513`, NPC `245998` |
| 4 swirlies Mail Overflow | координаты `/way` | guide | GO-ID неизвестны; состояние отслеживается серверной картой |
| Платформа/портал swirlies | NPC `234845`, `247046`; спеллы `1242219/1242221`, `1243668/1243672` | guide | отдельный GO-объект платформы не подтверждён |
| Flickering Lantern GO | `499334` | guide + живая БД | даёт `471549`, спавнит Ihya `233881` |
| 3 недостающих elemental-plant GO | ? | guide | авторитетные GO-ID не найдены |

## 2. Phase diving и «Скрытое за гранью»

- [x] Добавить кастомные `serverside_spell` / `serverside_spell_effect` только для подтверждённых эффектов; задокументировать выбор ID. Использованы подтверждённые spell ID, новые серверные ID не выдумывались.
- [x] Реализовать AuraScript/PlayerScript входа/выхода из фазы через `PhasingHandler`; при необходимости — с минимальными правками `game/**`, зафиксированными в чек-листе. Дополнительно к `1219699`/`1259207` скрипт привязан к `1214374` (`Item 242371 → spell 1231999 → trigger 1214374`).
- [x] Реализовать видимость скрытых NPC/объектов через добавление фазы `2339` игроку и `PhaseId=2339` у спавнов.
- [x] Добавить GameObjectAI для кондуитов/порталов: `go_karesh_phase_conduit`, 15 направлений из `/way`.
- [x] Заменить временные спавны `PhaseId=0` на реальные фазы для всех затронутых NPC/GO: 13 NPC и 17 GO в фазе `2339`.
- [x] Не сломать уже добавленные 19 NPC и 38 объектов: все исходные GUID сохранены, VERIFY совпал.

## 3. Warrant-вызовы

- [ ] Найти/подтвердить item use spells для `239314` и `236967`: в client DB2 предметы значатся только как стартеры квестов `89490 → 90127` и `87405 → 90126`; подтверждённого use-cast spell нет.
- [x] Найти/подтвердить entry NPC `Arcana-Monger So'zer` и `Grubber`: `241956` и `238540`.
- [x] Реализовать ItemScript, призывающий NPC у игрока; текущая реализация — серверная адаптация, так как use-spell не подтверждён.
- [x] Добавить ScriptName/локаль, если они есть в авторитетных источниках; новых выдуманных текстов нет.
- [ ] In-game проверить повторное использование и срок жизни summoned NPC.

## 4. Ancient Coffer

- [x] Подтвердить use-эффекты `233794` и `233799` и их цели: предметы из broken caravan и подводного места у Oasis waterfall.
- [x] Подтвердить, как `503375` становится доступен после двух item-шагов: через `go_karesh_ancient_coffer` и `item_karesh_coffer_step`.
- [x] Реализовать цепочку `233794 → 233799 → 503375` через ScriptName/gossip/spell.
- [x] Добавить лут объекта `503375` из текущей БД/guide без выдумывания: `245269` уже в `_62` SQL первой части.
- [ ] In-game проверить, что цепочка не конфликтует с уже заспавненным `503375` в обычной фазе.

## 5. Heka'tamos и 4 баффа

- [x] Найти ID 4 растений/объектов, дающих баффы: подтверждены только 4 spell-ID; GO-ID растений остаются неизвестными.
- [x] Найти ID самих 4 баффов и spell-эффекты в `SpellEffect.csv`: `1240235`, `1240217`, `1240233`, `1240237`.
- [x] Найти/подтвердить NPC Heka'tamos и условия призыва: `245998`, спавн после 4 аур и использования `553513`.
- [x] Реализовать проверку 4 аур на игроке перед использованием `553513` через `go_karesh_elemental_brazier`.
- [x] Подтвердить/добавить координаты `/way` для бразьера и NPC.
- [ ] In-game проверить, что после призыва баффы расходуются/сохраняются согласно гайду.

## 6. Ihya и братья

- [x] Подтвердить spell `471549`, GO `499334` и способ его получения/использования.
- [x] Подтвердить условия видимости `234113`, `234112`, `234075` только с `471549`: NPC и объекты переведены в фазы `2267`/`2269`, игрок получает их через `spell_karesh_lantern_phase`.
- [x] Реализовать цепочку Ihya → братья → награда через ScriptName/gossip.
- [x] Добавить тексты/локаль из клиента/БД, без выдумывания: базовые enUS и 17 ruRU строк для серверного меню кондуита.
- [ ] In-game проверить диалоги и награды; авторитетные gossip/npc_text/broadcast_text ID для Ihya и братьев в источниках отсутствуют, поэтому диалоги используют серверный menu `57023`.

## 7. Mail Overflow

- [x] Подтвердить spell `1213857` и действие объекта `503837`.
- [x] Найти ID 4 swirlies и поведение при «сливе» overflow: 4 позиции из `/way`; подтверждённых GO-ID нет, состояние хранится в серверной карте.
- [x] Реализовать применение `1213883` к swirlies и появление `503823` у входа в mailroom.
- [x] Добавить loot `503823` (`245970`) из `_62` SQL.
- [ ] In-game проверить повторное выполнение и сброс состояния.

## 8. Malek'ta

- [x] Подтвердить spell `1240110` и триггер «прыгнуть несколько раз» у abandoned caravan north of Hosaas' Rest.
- [x] Реализовать подсчёт прыжков/триггер через новый `PlayerScript::OnPlayerJump` иSpellScript `spell_karesh_malekta_aura`.
- [x] Заспавнить `245997` по подтверждённым координатам гайда (`964.63, 1414.29, -459.50`).
- [ ] In-game проверить, что `245997` не спавнится без spell `1240110`.

## 9. Glider и доступ

- [x] Подтвердить use-эффекты через клиент `ItemXItemEffect.csv`/`ItemEffect.csv`: `109076` (Goblin Glider Kit) → `126389`; `242371` (Кипучая зи'буча, не глайдер) → `1231999`, который триггерит `1214374` с аурой `260` misc `2339|7`.
- [x] Подтвердить, что доступ к островам/сключам гайд даёт либо глайдером `109076`, либо напитком `242371`; отдельный NPC/объект-условие не требуется.
- [x] Реализовать поддержку: `126389` обрабатывается клиентскими эффектами планера, `1214374` привязан к `spell_karesh_phase_dive` и добавляет фазу `2339`.
- [ ] In-game проверить глайдер и напиток на подтверждённых точках гайда (`/way` строки 487, 505, 517, 547).

## 10. Rares и их механики

- [x] Для каждого из 19 rare NPC сверить mechanic-spells из гайда с карточками Wowhead и living DB.
- [x] Подтвердить ID и эффекты `1240235`, `1240217`, `1240233`, `1240237`, `1243672`.
- [ ] Реализовать подтверждённые эффекты через SpellScript/CreatureAI/GameObjectAI в `src/server/scripts/Karesh/**`; отдельные AI для 19 rare NPC ещё не добавлены, базовые спавны/лут из первой части не сломаны.
- [x] Проверить, что у каждого rare не сломан лут/спавн из первой части K'aresh: VERIFY первой части и новой части совпал.

## 11. Правки ядра `src/server/game/**`

Правки разрешены пользователем 2026-11-28: всё необходимое реализуем в `src/server/game/**`, не ограничиваясь `Custom/**` + SQL. Каждую правку фиксируем здесь и проверяем сборкой.

- [x] Определить все необходимые изменения в ядре для механик разделов 2–10.
- [x] Реализовать их в `src/server/game/**`; файл и тип изменения записать в таблице ниже.
- [x] После правки — полная сборка; in-game тест затронутой механики ожидает клиент.

| Файл | Что изменено | Причина | Проверка |
|---|---|---|---|
| `src/server/game/Entities/Object/Object.cpp` | Удалён учёт аур `SPELL_AURA_MOD_INCREASES_SPELL_PCT_TO_HIT` (234) и `SPELL_AURA_MOD_AOE_AVOIDANCE` в `MagicSpellHitResult`; добавлен русский комментарий | В клиенте 12.1.5 аура 234 удалена и заменена аурой 55, уже учитываемой через `Unit::m_modSpellHitChance`; аура-преемник 229 влияет на урон, а не на шанс попадания. Строки остались после синхронизации с `upstream/master` и не собирались с обновлённым `SpellAuraDefines.h` | Полная сборка `worldserver.exe` 2026-11-29, `BUILD_EXIT=0`; сервер дошёл до `ready...` |
| `src/server/game/Handlers/MovementHandler.cpp` | Добавлен `#include "ScriptMgr.h"` и вызов `sScriptMgr->OnPlayerJump(plrMover)` в обработчике `CMSG_MOVE_JUMP` | Нужен для подсчёта прыжков Malek'ta (`1240110`) | Полная сборка и загрузка сервера без ошибок по этому файлу |
| `src/server/game/Scripting/ScriptMgr.h` | Добавлены `virtual void PlayerScript::OnPlayerJump(Player*)` и `void ScriptMgr::OnPlayerJump(Player*)` | Объявление нового хука | Полная сборка `BUILD_EXIT=0` |
| `src/server/game/Scripting/ScriptMgr.cpp` | Добавлены пустая реализация `PlayerScript::OnPlayerJump` и рассылка `ScriptMgr::OnPlayerJump` через `FOREACH_SCRIPT` | Реализация хука; без пустой базовой реализации получался `LNK2001` во всех PlayerScript | Полная сборка `BUILD_EXIT=0`, линковка `worldserver.exe` успешна |

## 12. SQL и локализация

- [x] Добавить/обновить `_62` SQL с идемпотентными `DELETE` + `INSERT`.
- [x] Добавить RU/EN локализацию для всех новых spell/GO/NPC/quest текстов; проверить `BroadcastTextId` и дубли. Для `1219701` нет русской строки в клиенте, поэтому в ruRU оставлен английский текст без выдумывания перевода.
- [x] В конце файла добавить ожидаемые результаты `-- VERIFY` для каждой изменённой таблицы.
- [x] Применить SQL к живой БД `world` (применён автоматически при старте сервера).
- [x] Выполнить все `VERIFY` и приложить реальные результаты к чек-листу.

### Фактические результаты VERIFY

| Проверка | Ожидалось | Получено |
|---|---:|---:|
| `gameobject` `2738002001..2738002021` | 21 | **21** |
| `creature` `2738000020..2738000023` | 4 | **4** |
| старый сундук `2738001004` | 0 | **0** |
| NPC в фазе `2339` | 13 | **13** |
| GO в фазе `2339` | 17 | **17** |
| GO с K'aresh ScriptName | 8 | **8** |
| кондуиты с `Data19=57023` | 4 | **4** |
| NPC с K'aresh ScriptName | 5 | **5** |
| `gossip_menu` `57023` | 1 | **1** |
| `gossip_menu_option` `57023` | 17 | **17** |
| ruRU-опции `57023` | 17 | **17** |
| spell-биндинги K'aresh | 6 | **6** |
| item-биндинги K'aresh | 4 | **4** |

## 13. Сборка и проверка

- [x] Переконфигурировать CMake после добавления `src/server/scripts/Karesh/World/karesh_mechanics.cpp`: `cmake -G Ninja ..`, `Configuring done`, `Generating done`.
- [x] Полная сборка `worldserver.exe` без ошибок: `BUILD_EXIT=0`.
- [x] Запуск сервера до состояния `ready...`: лог `TrinityCore rev. 656f49a38ef8+ ... ready...`.
- [x] Проверить логи на ошибки загрузки наших скриптов/SQL: ошибок `non-existing TextID`, `reserved id 0`, `Serverside spell ... already loaded`, `Validate()` для K'aresh-скриптов нет.
- [ ] In-game проверить каждую механику из разделов 2–10 по отдельности: требуется клиент 12.1.5.70961 и авторизация на локальном сервере.
- [x] Проверить, что обычные спавны и лут первой части K'aresh не сломаны: VERIFY первой и новой части совпал.
- [x] Обновить `docs/live-server-gap-checklist.md`: снять пункты о неподдерживаемых механиках, записать реальные результаты.

## Известные ограничения, которые нельзя закрыть без авторитетного источника

- Авторитетные `gossip_menu`/`npc_text`/`broadcast_text` ID для Ihya, Naji, M'alim, Sahra, Hashim, Shad'anis, Zo'ardaz в доступных клиентских DB2 и живой БД отсутствуют. Серверное меню `57023` и `GossipOptionID 139804..139820` выбраны из свободного диапазона и не являются Blizzard-ID.
- Нет GO/spell ID для arcane platform puddles Sthaarbs; нет мировых координат для `544149`.
- Нет ID для Phase Orbs и Phase-Lost Exchequer; из талантов подтверждён только внешний `Boon of the Reshii 1249651`.
- Item `239314`/`236967` подтверждены только как стартеры квестов (`89490 → 90127`, `87405 → 90126`); use-cast spells не найдены, текущий вызов NPC — серверная адаптация.
- Use-эффекты `242371`/`109076` подтверждены; `242371` — не глайдер, а напиток для фазового доступа. In-game проверка ещё не выполнена.
- Прогресс Ihya/Coffer/Mail/Jump хранится в оперативной памяти сервера и сбрасывается при `OnLogout`/рестарте; постоянные occupy-флаги из клиента не найдены.

## Критерий успеха

Серверная часть: VERIFY совпал, полная сборка прошла, сервер дошёл до `ready...`, ошибок загрузки новых скриптов/SQL нет. Полный успех требует in-game проверки каждой механики клиентом 12.1.5.70961. После этого:

1. Замержить `karesh/phase-diving` в `K'aresh`.
2. После завершения всей K'aresh — merge `K'aresh` в `new-content`.
3. Пушить `new-content` только после явного разрешения пользователя.

Следующие новые реализации вне K'aresh (расы, прокачка) по-прежнему получают отдельные ветви и отдельные чек-листы по общему правилу.
