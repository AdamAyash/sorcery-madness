# Бележки от обсъжданията по ревюто

Допълнение към [CODE_REVIEW.md](CODE_REVIEW.md). Тук са решенията, обясненията и плановете от разговорите по поправките, за да не се губят между сесиите. Самите находки и статусът им са в CODE_REVIEW.md.

Последна актуализация: 2026-12-14.

## Как работим

- Кода го пише авторът. Ревюто проверява поправките, обяснява и поддържа CODE_REVIEW.md.
- Изключение: логовете при инициализацията (M13) са добавени в ревюто по молба на автора.
- Билдът и пускането са при автора. Нищо от бележките не е компилирано от ревюто.
- Лог съобщенията са винаги в папката `LogMessages/` на съответния проект, като макроси. Грешките и предупрежденията са с `LOG_WITH_FUNCTION`.

## Хронология

1. Проверка на поправките до commit db0c071. Махнати са 17 оправени находки, а частично оправените са пренаписани. Добавени са нови H3, M25 и L67 (регресии в поправките).
2. **H3 (BaseGameLayer трие чужди обекти):** оправено. Слоят притежава обектите чрез `Scope`, а `ExampleBaseGameLayer` държи суров указател `m_pPlayer`. Махнато заедно с L26.
3. Дизайн на SimulateWorldAction и GameWorld (виж по-долу).
4. Механизъм за действия: първо беше предложен общ механизъм в 5 стъпки, после е опростен до поправката на M25 (виж по-долу).
5. Грешка при компилация: `Renderer2D` е private, въпреки че уж е friend на `Application` (виж по-долу).
6. **L67:** авторът го прескача засега, защото кодът на WorldSimulation е в процес на писане.
7. **M13:** проверките при инициализация са с `if`. Ревюто намери три регресии, те са оправени, логовете са добавени и M13 е махнато.
8. Обяснение на L45 (`do { } while (0)` в `ASSERT`).
9. План за стъпка 3, протокола: M9 и L6–L10, заедно с magic числото.

## Renderer2D и friend Application

**Проблем:** forward декларацията `class Application;` беше в `namespace engine::graphics`. Така тя обявява нов празен клас `engine::graphics::Application`, а `friend Application;` дава достъп на него, не на `engine::Application`.

**Решение (прието):** forward декларацията е в `namespace engine`, а `Renderer2D` е във вложения `namespace graphics`. Така неквалифицираното `friend Application;` намира `engine::Application`.

**Защо отделна forward декларация:** `friend class engine::Application;` с квалифицирано име не обявява клас, само търси вече обявен. `Application.h` включва `Renderer2D.h` преди да обяви `Application`, затова без forward декларация името не е известно.

**Алтернатива (обсъдена, неприета):** без friend. Конструкторът става public, а `Draw()` става public `Flush()`, за да не се бърка с `Draw` на слоевете. Губи се само защитата, че слой може да извика `Flush()` по погрешка.

**Създаване:** `CreateScopeFromRaw(new Renderer2D())` работи с private конструктор, защото `new` се вика вътре в `Application`. С `CreateScope<Renderer2D>()` не става: конструкторът се вика от `std::make_unique`, а той не е friend.

## Механизъм за действия (M25)

**Истинският бъг (M25):** `ServerActionManager::Execute(category)` пропуска действията от другата категория, а после трие цялата опашка. Затова Gameplay действията изчезват на System тика (60 Hz). Default `Undefined` пропуска всичко.

**Решение (прието, минимално):** отделна опашка за всяка категория в `ServerActionManager`.
```cpp
std::unordered_map<ActionCategory, std::vector<common::Scope<ServerAction>>> m_oActionQueues;

// Submit
const auto eCategory = oAction->GetActionCategory();
m_oActionQueues[eCategory].push_back(std::move(oAction));

// Execute(ctx, ActionCategory eActionCategory)   - без default
auto oActions = std::exchange(m_oActionQueues[eActionCategory], {});
for (const auto& pAction : oActions)
{
	if (!pAction->Execute(oServerContext))
		LOG_WARN(SERVER_LOG_ACTION_FAILED, typeid(*pAction).name());
}
```
- Всеки тик взима само своята опашка.
- `std::exchange` първо изважда опашката. Действие, добавено по време на изпълнение, не чупи цикъла и се изпълнява на следващия тик.
- `Undefined` се маха от `ActionCategory`.
- Нужен е `<utility>`.

**Отложено засега:** singleton-ите, `switch` в `ConstructAction`, отделният `ClientActionManager`, общ шаблон в common и „мост към networking“.

**Какво е „мостът“ (`PacketActionManager`):** общ клас в networking, който прави `ReceivedPacket` → `PacketFactory` → действие → опашка, а сървърът и клиентът само регистрират „пакет X → действие Y“. Днес мостът е един ред от всяка страна (`NetworkManager.cpp:47`, `NetworkClient.cpp:82`) и дублирането е около 20 реда. Ще си струва, когато пакетите станат много или когато една и съща поправка се прави за трети път на двете места.

**Отхвърленият пълен план (за справка):**
1. `Action`, `ActionQueue`, `ActionCategory` в common.
2. `s_ePacketType` във всеки пакет.
3. `PacketActionManager` в networking.
4. Миграция на сървъра.
5. Миграция на клиента.

Отхвърлен е като твърде сложен за сегашния размер на проекта.

**Започнатият код в `common/Actions` (на автора, не е завършен).** Бележки, когато се стигне дотам:
- `Enqueue` никога не прави `push_back`.
- `const Action oAction` не може да се премести (`Scope` е move-only).
- `typeid(oAction->get()...)` трябва да е `typeid(*oAction).name()`.
- `Execute` обхожда опашката на място, без `std::exchange`.
- Липсват `<vector>` и `<typeinfo>`.
- `OnFailure` е PURE и връща `bool`, тоест задължителен е за всяко действие. По-добре е да е виртуален с празно тяло.
- `MAX_QUEUED_ACTIONS` идва от глобален define в `buildConfig.lua`.

## SimulateWorldAction и GameWorld (дизайн)

Разделение model/view: мрежата пише в `GameWorld` (модел), а слоят прави от него `GameObject`-и (изглед).

- `GameWorld` държи `std::unordered_map<uint32_t, gameShared::Player>` с `ApplySnapshot(players)` (изчиства и пълни наново) и `GetPlayers()`. Това вече е направено.
- `SimulateWorldAction` взима вектора по стойност и с `std::move`, и в `Execute` вика само `ApplySnapshot`.
- `pGameWorld` в `GameContext` трябва да се създаде в `GameApplication::Initialize`.
- Слоят има `SyncPlayers()` с `std::unordered_map<uint32_t, PlayerGameObject*>`: създава обекти за нови играчи и маха изчезналите. За махането трябва нов `BaseGameLayer::RemoveGameObject` със `std::erase_if`.
- Позицията от сървъра се пропуска за локалния играч (`nSessionId == GameContext.nSessionId`), докато няма input пакет.
- За по-нататък: номер на тика в snapshot-а (заради подредбата при UDP) и интерполация. M2 (дублиран играч при повторен connect) ще дава дубликати в света.

## M13: инициализация (оправено)

**Проблем:** `ASSERT` изчезва в Release, а беше единствената проверка за `glfwInit`, `glfwCreateWindow` и glad.

**Направено:**
- `Window` е с двуфазна инициализация: празен конструктор и `bool Initialize(props)`.
- `Application::Initialize`: първо прозорец, после `Renderer2D` (`OpenGLQuad` вика GL още в конструктора), после `LayerStack`.
- `NetworkClient::ConnectToServer` проверява `!m_bIsRunning`.
- Версията на OpenGL се проверява за 4.4, колкото се иска и в hint-овете.

**Намерени и оправени регресии:**
- `Renderer2D` се създаваше преди прозореца, а оттам и GL извиквания без зареден glad.
- `if (m_pWindow->Initialize(...))` беше без `!`.
- `if (m_bIsRunning)` в `ConnectToServer` беше без `!`.

**Логове (добавени от ревюто):**
- `ENGINE_LOG_WINDOW_INIT_FAILED` и `ENGINE_LOG_RENDERER_INIT_FAILED` в `Application::Initialize`.
- `ENGINE_LOG_GLFW_INIT_FAILED` и `ENGINE_LOG_WINDOW_CREATE_FAILED` с код и причина от `glfwGetError`. GLFW се логва само в `OpenGLContext`, вече не и в `Window`.
- `ENGINE_LOG_WINDOW_CREATING` е преименувано на `ENGINE_LOG_WINDOW_CREATED`, защото се логва след създаването.
- `CLIENT_LOG_CONNECT_NOT_RUNNING` в `ConnectToServer`.

**Поправка на по-ранно твърдение:** `glfwDestroyWindow(nullptr)` е позволено и не прави нищо, така че `Window::ShutDown` е наред и без проверка.

## L45: защо `do { } while (0)` в ASSERT

Сега `ASSERT` се разгъва до гол `if`. Тогава:
```cpp
if (bReady)
    ASSERT(pData);
else
    Reset();
```
не се компилира в Debug (`else` без `if`), а в Release се компилира. Без `;` пък `else` тихо се залепва към `if`-а в макроса.

`do { ... } while (0)` прави макроса една инструкция, която изисква `;`, също като извикване на функция.

В Release `((void)sizeof(x))` не изпълнява израза, но премахва C4189 (неизползвана променлива) и хваща счупени изрази.

Днес нищо не е счупено, защото никъде няма `ASSERT` в `if/else`. Това е предпазна мярка от един ред и не е спешно.

## Стъпка 3: протоколът (M9, L6–L10), план

Форматът се сменя веднъж, наведнъж. След това `PROTOCOL_VERSION` в `buildConfig.lua` се вдига на 2.

**1. Нов хедър, 12 байта, в този ред:**
```cpp
uint32_t nMagic = n_PROTOCOL_MAGIC;
uint16_t sProtocolVersion = ProtocolVersion::GetVersion();
PacketTypes ePacketType = PacketTypes::Undefined;   // по мрежата uint16_t
uint32_t nRequestId = 0;
```
`ePacketSendStrategy` и `eRetryPolicy` излизат от мрежата.

**2. Надеждността се определя локално по типа (M9).** Подателят вече не решава дали ще получи Accept.
```cpp
struct PacketTraits
{
	PacketSendStrategy eSendStrategy = PacketSendStrategy::Unreliable;
	PacketRetryPolicy eRetryPolicy = PacketRetryPolicy::Limited;
};

inline PacketTraits GetPacketTraits(const PacketTypes ePacketType)
{
	switch (ePacketType)
	{
	case PacketTypes::ConnectToServer:    return { PacketSendStrategy::Reliable, PacketRetryPolicy::Unlimited };
	case PacketTypes::ConnectionAccepted: return { PacketSendStrategy::Reliable, PacketRetryPolicy::Limited };
	default:                              return {};
	}
}
```
`SendPacket` и `ReceivePackets` ползват `GetPacketTraits`. Присвояванията в конструкторите на `ConnectToServerPacket` и `ConnectionAcceptedPacket` се махат.

**3. Цялата валидация е в `PacketHeader::Deserialize`.** Ред на проверките: magic, версия, тип (не е `Undefined` и е `< PacketCount`). Така лош пакет се отхвърля преди историята и Accept.
- `ValidatePacketHeader` остава само за дължината. Днес тя сравнява версията на нов, празен хедър, затова проверката никога не хваща разлика (L6).
- Проверката за тип в `Packet::Deserialize` става излишна.
- Лог за версията: WARN с двете версии и адреса, например `"Protocol version mismatch | Local: {0} | Remote: {1} | From: {2}"`.
- Лош magic: само `LOG_DEBUG`, за да не се пълни логът от чужд трафик.

**4. `PacketHeader::GetSize` с реалните типове (L10):** `sizeof(uint32_t) + sizeof(uint16_t) + sizeof(uint16_t) + sizeof(uint32_t)`.

**5. Accept (L7):** `if (!oReader.ReadInteger(nAcceptedPacketRequestId)) return false;`, а `GetSize` е `BASE::GetSize() + sizeof(uint32_t)`.

**6. Сериализацията връща резултат (L8):**
- `WriteObject` връща `bool`.
- `Packet::Serialize` връща неговия резултат.
- `SendPacket` проверява `if (!oPacket.Serialize(oPacketWriter) || oPacketWriter.GetBufferSize() == 0)`.
- Да се добави лог на `//TODO LOG` за прекалено голям пакет (`NetworkEndpoint.h:71`).

**7. Остатъчни байтове (L9):** `PacketReader::IsFullyConsumed()`. При остатък след успешен `Deserialize` в `PacketFactory` да има поне `LOG_WARN` с типа и броя излишни байтове.

Предложен ред: 1–4 (хедърът), после 5–7.

### Magic число

Фиксирано число в началото на всеки пакет. С него получателят разбира „това е пакет от моята игра“, преди да чете каквото и да е друго. UDP портът е отворен и на него идва и чужд трафик: скенери, други програми, стари клиенти. Без magic всичко с поне 12 байта се парсва като пакет и понякога минава за „валиден“ тип.

- Стойност: `constexpr uint32_t n_PROTOCOL_MAGIC = 0x534D4144;` ('SMAD') в `NetworkingConfig.h`.
- Пише се първо в `Serialize`, а в `Deserialize` се чете първо и се проверява веднага:
  ```cpp
  if (!oReader.ReadInteger(nMagic) || nMagic != n_PROTOCOL_MAGIC)
  {
  	LOG_DEBUG(NET_LOG_PACKET_BAD_MAGIC, nMagic);
  	return false;
  }
  ```
- Лог: `#define NET_LOG_PACKET_BAD_MAGIC LOG_WITH_FUNCTION("Packet dropped, unknown magic | Magic: {0:#010x}")`.
- Шансът случайни 4 байта да съвпаднат е 1 към 4 милиарда.
- Magic и версия не са едно и също:
  - **magic** казва „мой ли е?“ и никога не се сменя;
  - **версия** казва „мой е, но съвместим ли е?“ и се вдига при промяна на формата. При разлика се дава WARN и по-нататък отказ към клиента.
- Същото правят файловите формати: PNG започва с `\x89PNG`, ZIP с `PK`.
- Не е защита срещу атаки, защото magic-ът лесно се копира. Филтрира само случаен трафик.

## Дребни, отбелязани покрай работата

- `GetPacketName(WorldSimulation)` връща старото име `"ServerSimulation"` (вписано в L60).
- Пътят до `Assert.h` е сменен на `common/source/Common/Assert/Assert.h` (връзките в ревюто са обновени).

## buildConfig.lua и къде да стоят константите

**Идеята:** стойности като `PROTOCOL_VERSION` и `MAX_QUEUED_ACTIONS` се задават в `buildConfig.lua` и влизат в кода като `defines`.

**Проблем (M26):** buildConfig.lua се включва, докато `filter "configurations:Debug"` от premake5.lua е още активен. Затова дефинициите влизат само в Debug и Release не се компилира. Дефинициите влизат и във vendor проектите (GLFW).

**Защо defines не са добро място за такива константи:**
- Нямат тип и namespace. В кода не се вижда откъде идват.
- Смяна изисква повторно пускане на premake, а после всичко се прекомпилира, включително vendor.
- Конфигурацията се разделя на две места: lua и `NetworkingConfig.h`.
- Версията на протокола е част от формата на пакетите. Вдига се в същата промяна, в която се сменя кодът, затова е редно да е до него.

**Препоръка:** един конфигурационен хедър за всеки модул, с `constexpr`, тип, namespace и коментар за единица и смисъл.
```cpp
// networking/source/Networking/NetworkingConfig.h
namespace networking
{
	// Protocol
	constexpr uint32_t n_PROTOCOL_MAGIC   = 0x534D4144;   // 'SMAD', never changes
	constexpr uint16_t n_PROTOCOL_VERSION = 2;            // bump on every wire-format change
	...
}

// common/source/Common/CommonConfig.h
namespace common
{
	constexpr size_t n_MAX_QUEUED_ACTIONS = 256;   // per category, per tick
}
```
- Класът `ProtocolVersion` вече не трябва: достатъчна е константата.
- buildConfig.lua се маха или остава само за истински билд превключватели: неща, които се различават между конфигурации, платформи или CI (`DEBUG`, профилиране, номер на билда).
- Ако defines в premake останат, след всеки `filter` блок трябва `filter {}`.

## Ревю до commit f933d86 (2026-12-15)

**Оправено:**
- M26 (buildConfig.lua е махнат, константите са в NetworkingConfig.h и CommonConfig.h).
- L7.
- Сериализация на float. Преди `ntohf` получаваше float, който се преобразуваше по стойност в uint32_t, така че позициите пристигаха грешни. Сега се чете и пише uint32_t. Това не беше в ревюто, открито е при пускане.

**Частично оправено:**
- L6: magic и версията се проверяват в `PacketHeader::Deserialize`. Остават отказът към клиента, редът в хедъра и двойният лог.
- L67: остава броят на играчите в `WorldSimulationPacket::GetSize`.

**Нови находки:** H4, L68, L69.

**H4, накратко:** `GameWorld` е модел, затова трябва да живее с `GameContext`, а не със слоя. Това е разделението модел/изглед от раздела за SimulateWorldAction: слоят чете от модела, а действията пишат в него.

**Ред в хедъра.** Magic и версията да са първи и да не се местят никога:

```
magic (u32) | version (u16) | type (u16) | requestId (u32) | ...
```

Всичко след версията може да се сменя между версиите. Първите 6 байта са договорът, по който се разпознава чужда версия.

**common/Actions/ActionQueue.h (WIP, още не се включва никъде, затова билдът минава).** При първото ползване:
- `MAX_QUEUED_ACTIONS` вече не съществува. Трябва `common::n_MAX_QUEUED_ACTIONS` и `#include "../CommonConfig.h"`.
- `typeid(oAction->get())` не се компилира, защото IAction няма get(). Трябва `typeid(*oAction)`.
- Execute обхожда вектора с range-for. Ако действие добави ново действие по време на изпълнение, push_back инвалидира итераторите и поведението е недефинирано. Решение: `auto oActions = std::exchange(m_oActionQueues[eCategory], {});` и обхождане на локалното копие.
- `bool OnFailure` връща стойност, която никой не чете. По-добре `void`.
- Празните конструктор и деструктор могат да се махнат.

Когато ServerActionManager премине на тази опашка (по една на категория), M25 се затваря.

## Мрежа ↔ игра: оценка на подхода с Actions (2026-12-15)

Въпрос: добър и надежден ли е подходът с Actions като комуникация между мрежовия слой и играта. Освен моя прочит имаше три независими прегледа: надеждност и ред на изпълнение, архитектура при растеж до 20–40 типа пакети, и сравнение с практиката в мрежовите игри. И трите дават една и съща оценка: **приемливо, с промени**. Идеята е правилна, но още не е надеждна.

### Кое е правилно
- **Пакетите не пипат играта при получаване.** Решенията се поставят в опашка и се прилагат в определен момент от кадъра или тика, на една нишка, без locks.
- **Транспортът е отделен.** ACK, дубликати и повторения са в `NetworkEndpoint`, а играта не ги вижда.
- **Действието получава контекста отвън.** `Execute(Context&)` не пази указатели и се тества лесно.
- **Категориите на сървъра са добра идея за планиране:** System на 60 Hz, Gameplay на 10 Hz. Общата `ActionQueue<TContext>` с по една опашка на категория е правилната посока.

### Основният проблем: не всяко съобщение е действие

| Вид | Сега | Какво се прави обикновено |
|---|---|---|
| Транспорт (Accept) | в networking | ✔ правилно |
| Връзка (Connect, Accepted, Rejected, Disconnect) | действия в играта | Малък слой за сесии до `NetworkEndpoint`. Играта вижда само събития „клиент X се свърза/излезе“. |
| Снимки на света (WorldSimulation) | действие, което презаписва света | Не са действия. Буфер по номер на тик; по-старите се изхвърлят; рисуването интерполира между двете последни, с около 100 ms закъснение. |
| Вход от играча (още го няма) | ще стане Gameplay действие | Unreliable поток с пореден номер, последните 3 входа се повтарят. Сървърът държи малък буфер за всяка сесия и взема по един вход на тик. Снимката връща последния обработен номер, за да може по-късно да се добави предсказване на клиента. |
| Отделни събития (заклинание, удар, смърт, чат) | — | Тук действията пасват точно. |

Actions са стъпка към правилната посока. Стават задънена улица само ако снимките и входът продължат да минават през тях.

### Защо още не е надеждно
- **Действията не знаят в какво състояние е играта.** Една опашка-singleton изпълнява всичко срещу каквото има в контекста. Оттам идва H4: снимка идва, преди `GameWorld` да съществува.
- **ACK означава „получих“, а не „обработих“.** ACK-ът се праща в `ReceivePackets` преди десериализацията и преди действието. При пълен сървър `ConnectToServerAction` връща false и само се логва. Клиентът вече има ACK, не получава отказ и стои в Connecting завинаги (M2). Същото важи за `ActionQueue::Enqueue`, който изхвърля при пълна опашка вече потвърден пакет.
- **Изгубен ACK става дублирано действие.**
  - Дубликатът се отхвърля, без да получи нов ACK (M3), така че подателят продължава да праща.
  - Прозорецът от 64 ID изтича: при 10 Hz снимки за около 6.4 s (M10).
  - Повтореният пакет минава като нов. Повторен ConnectToServer връща съществуващата сесия като успех, но `ConnectToServerAction` добавя втори Player със същия session id.
- **Сървърът не знае кой праща.** `ServerAction` носи само адрес, а `SessionManager` няма търсене по адрес. Всяко бъдещо действие за вход или заклинание трябва само да намери сесията и да провери правата. Едно, което забрави, позволява на непознат адрес да управлява играта.
- **Gameplay се изпълнява само в `Simulate()`, на 10 Hz.** Това е честотата на снимките. Входът ще чака до 100 ms и ще се прилага на пачки, без ред по клиент.
- **Reliable съобщенията не са подредени и нямат тик.** Бъдещи „удар“ и „смърт“ може да пристигнат в обратен ред или преди интерполацията да е стигнала до момента, в който са станали.
- **Повторно влизане в Execute.** И трите Execute обхождат с range-for вектор, в който Submit добавя. Действие, което предизвика pump на мрежата (например чрез синхронно събитие), води до недефинирано поведение. Днес нито едно не го прави.
- **Pump-ът е на две места.** `ConnectingGameStateLayer` и `ExampleBaseGameLayer` викат поотделно `Update` и `Execute`. Шината за събития е синхронна, затова смяната на слоя става по средата на `OnUpdate` на стария слой, който след това продължава да изпълнява.

### Цената при растеж
- **Около 6 редакции за всеки нов пакет:** enum, `GetPacketName`, клас за пакета, switch в `PacketFactory`, втори switch плюс `dynamic_cast` в ActionManager, клас за действието със същите полета.
- **Данните се копират два пъти.** Пакетът е `const`, затова не може да се премести, а `SimulateWorldAction` взема вектора по стойност и го пази като `const` член.
- **Зависимостта е обърната.**
  - Networking пише направо в singleton-а на играта (`NetworkClient.cpp:86`, `NetworkManager.cpp:47`).
  - `WorldSimulationPacket` включва `GameShared/Player.h`.
  - Има цикъл на include-ите: `GameContext.h` → `NetworkClient.h`, а `NetworkClient.cpp` → `ClientActionManager.h` → `ClientAction.h` → `GameContext.h`.
  - Networking не може да се тества или ползва отделно.

### Какво да се смени (по приоритет за прототипа)
1. **Веднага:** `GameWorld` да живее в `GameContext` от самото начало. Поправя H4 и е правилно, независимо от всичко друго.
2. **Преди първия пакет с вход:** сървърът намира сесията преди обработката (`SessionManager::FindByAddress`). Обработчикът получава `(ServerContext&, Session&, const TPacket&)`. Без сесия минава само ConnectToServer. `ConnectToServerAction` добавя Player само при нова сесия.
3. **Таблица с обработчици вместо двата switch-а, `dynamic_cast` и Action клас за всеки пакет.** Например `dispatcher.On<WorldSimulationPacket>([](Ctx&, Sender, const WorldSimulationPacket&){ ... })`: по една регистрация на пакет, без cast и без копие. Обект Action остава само там, където е нужно отложено изпълнение (събития, а по-късно и вход за предсказване или повторение).
4. **Без singleton-и.** `GameApplication` и `Server` притежават диспечера или опашката и ги изпълняват по веднъж на кадър, преди слоевете. Networking връща списък с получени пакети или вика callback, вместо да знае за играта. Игровите съобщения се местят в gameShared, а в networking остават само транспортните.
5. **Отговор на ниво игра.** ConnectionRejected при неуспех, timeout при свързване в клиента, ACK само след успешна десериализация.
6. **Снимки:** номер на тик в `WorldSimulationPacket` (L69) и буфер в `GameWorld` вместо действие.
7. **Сървърен цикъл:** фиксиран тик за симулацията (30 или 60 Hz), снимка на всеки N тика, всички категории в един и същи тик.
8. **`ActionQueue` в common:**
   - да се оправят двете грешки при компилация (`n_MAX_QUEUED_ACTIONS`, `typeid(*oAction)`);
   - `std::exchange` преди обхождането;
   - събитията, които сменят състоянието, да се отлагат до след изпълнението на опашката.

**Продължение:** обсъждането след тази оценка (пакетите за връзката не са Action, dispatcher, който създава Actions, опашката в контекста) е оформено като дизайн с план по стъпки в [NETWORK_DESIGN.md](NETWORK_DESIGN.md).

**Решение (2026-12-15):** Actions остават за игровите действия, поне засега. Затова част от оценката по-горе е сменена:
- **Точка 2:** обработчикът става конструктор на Action-а `(SessionId, TPacket&&)`. `ConnectToServerAction` изчезва, защото връзката е в слоя за връзката.
- **Точка 3:** dispatcher-ът не заменя Action класовете, а ги създава от пакета (мести пакета, без switch и `dynamic_cast`) и ги слага в `ActionQueue` в контекста.
- **Точка 6 и опасението, че Actions стават задънена улица:** снимките и входът минават през тънък Action, който само ги слага в буфер. Логиката на тика остава в света, затова опасението не важи.

Пакетите за връзката пак не са Action. Подробностите са в NETWORK_DESIGN.md, раздели 5 и 6.
