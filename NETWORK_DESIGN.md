# Дизайн: комуникация мрежа ↔ игра

Статус: **идея и дизайн, още не е имплементиран.** Изключение е стъпка 1, която е направена в работното копие, но още не е commit-ната. Дата: 2026-12-15, спрямо commit f933d86.

Документът описва накъде да върви връзката между мрежовия слой и играта. Не е нужно всичко да се направи наведнъж. В края има план по стъпки, при който архитектурата остава същата и всяка стъпка е малка.

Псевдокодът е опростен. Имената, които още не съществуват в кода, са отбелязани като **нови**.

Свързани документи:

- [CODE_REVIEW.md](CODE_REVIEW.md): находките, които този дизайн затваря.
- [CODE_REVIEW_NOTES.md](CODE_REVIEW_NOTES.md), раздел „Мрежа ↔ игра“: оценката на сегашния подход, от която тръгва дизайнът.

---

## 1. Как е сега

Всеки получен пакет минава по един и същи път, независимо какъв е:

```
NetworkEndpoint::ReceivePackets   хедър, дубликати, история; Accept за reliable пакети
  → ProcessPackets → ProcessPacket       (NetworkClient / NetworkManager)
  → XxxActionManager::GetInstance().Submit   (singleton)
      → PacketFactory: switch по типа → Deserialize в конкретен пакет
      → ConstructAction: втори switch по същия тип (на клиента и dynamic_cast)
      → new XxxAction(копие на данните)
  → опашка
  → Execute(Context)   ConnectingGameStateLayer / ExampleBaseGameLayer / Server::Run
```

Важно за всичко по-долу: **Accept се праща още в `ReceivePackets`, преди `ProcessPacket`** (NetworkEndpoint.h:192). Каквото реши `ProcessPacket`, подателят вече смята reliable пакета за доставен.

Какво е добро и остава:

- Пакетите не пипат играта при получаване. Прилагат се в определен момент от кадъра или тика, на една нишка, без locks.
- Транспортът (ACK, дубликати, повторения) е в `NetworkEndpoint` и играта не го вижда.
- Логиката получава контекста отвън (`Context&`) и не пази указатели.

Проблеми:

- **Всяко съобщение е Action, а съобщенията са от различен вид.** Ръкостискането не е игрово действие и има нужда от различна обработка (раздел 2). Самата идея за Action за игрово действие е добра и остава (раздели 5 и 6).
- **Действията не знаят в какво състояние е играта.** Снимка идва, преди светът да съществува, и клиентът пада (H4).
- **Ръкостискането е игрово действие.** Едно действие създава сесия, праща отговор и добавя играч. Затова при пълен сървър няма отказ, повторен connect добавя втори играч (M2), а клиентът няма timeout (M4).
- **Сървърът не знае кой праща.** Действието носи само адрес и всяко трябва само да намери сесията.
- **Цената на нов пакет е висока:** около 6 места за редакция, два switch-а, `dynamic_cast` на клиента и две копия на данните в Action-а.
- **Зависимостта е обърната.**
  - `NetworkManager` и `NetworkClient` пишат направо в singleton-а на ActionManager. L21 е за сървъра, но на клиента е същото.
  - Модулите зависят циклично: `NetworkManager.cpp` → `ServerActionManager.h` → `ServerContext.h` → `NetworkManager.h`. Аналогично е при `GameContext` ↔ `NetworkClient`.

---

## 2. Видове съобщения

| Вид                         | Примери                                                                        | Въпрос, на който отговаря       | Къде се обработва                                                  |
| --------------------------- | ------------------------------------------------------------------------------ | ------------------------------- | ------------------------------------------------------------------ |
| **Транспорт**               | Accept                                                                         | „стигна ли пакетът“             | `NetworkEndpoint` (както е сега)                                   |
| **Връзка**                  | ConnectToServer, ConnectionAccepted, ConnectionRejected, Heartbeat, Disconnect | „свързан ли е и кой е“          | Слой за връзката (раздел 4)                                        |
| **Снимка на света**         | WorldSimulation                                                                | „какво е състоянието в тик N“   | `SimulateWorldAction` → буфер за снимки в `GameWorld` (раздел 7)   |
| **Вход** (бъдещо)           | PlayerInput                                                                    | „какво натисна играчът в тик N“ | `PlayerInputAction` → буфер за вход по сесия на сървъра (раздел 8) |
| **Игрово събитие** (бъдещо) | заклинание, удар, смърт, чат                                                   | „какво се случи“                | Action, създаден от dispatcher-а (раздели 5 и 6)                   |

**Правило:** пакет, който отговаря на „свързан ли е и кой е“, принадлежи на слоя за връзката. Пакет, който променя играта, става Action чрез dispatcher-а.

---

## 3. Таблица PacketTraits и хедър

Слоят и надеждността на всеки тип са на едно място и се решават **локално**, а не от полето, което пише подателят.

```cpp
enum class PacketLayer { Transport, Connection, Game };       // ново

struct PacketTraits                                           // ново
{
    PacketLayer        eLayer;
    PacketSendStrategy eStrategy;
    PacketRetryPolicy  eRetryPolicy;
};

constexpr PacketTraits GetPacketTraits(const PacketTypes eType)
{
    switch (eType)
    {
    case PacketTypes::Accept:             return { PacketLayer::Transport,  Unreliable, Limited   };
    case PacketTypes::ConnectToServer:    return { PacketLayer::Connection, Reliable,   Unlimited };
    case PacketTypes::ConnectionAccepted: return { PacketLayer::Connection, Reliable,   Limited   };
    case PacketTypes::ConnectionRejected: return { PacketLayer::Connection, Reliable,   Limited   };   // нов тип
    case PacketTypes::WorldSimulation:    return { PacketLayer::Game,       Unreliable, Limited   };
    default:                              return { PacketLayer::Game,       Unreliable, Limited   };
    }
}
```

Таблицата се ползва на две места:

- **`SendPacket`** взема стратегията и политиката оттук, а не от конструктора на пакета.
- **`ReceivePackets`** решава дали да прати Accept по `GetPacketTraits(eType).eStrategy`, а не по полето от хедъра (NetworkEndpoint.h:192).

На същото място може да е и името за `GetPacketName`.

Всеки клас пакет казва сам какъв тип е. Това се ползва от dispatcher-а:

```cpp
class WorldSimulationPacket : public Packet
{
public:
    static constexpr PacketTypes Type = PacketTypes::WorldSimulation;   // ново
    ...
};
```

**Хедърът** се сменя веднъж, заедно с таблицата:

- **Ред:** magic, версия, тип, после останалото. Първите три полета не се местят никога. Сега първи е `RequestId`, а magic е на отместване 4 (L6).
- **Проверка на типа в `PacketHeader::Deserialize`.** Undefined и >= `PacketCount` се отхвърлят там. Сега това става в `Packet::Deserialize` (Packet.cpp:21), т.е. чак в `PacketFactory`, след историята и след Accept (M9).
- **`eSendStrategy` и `eRetryPolicy` не пътуват по мрежата**, защото получателят ги знае от таблицата.
- **`s_PROTOCOL_VERSION` се вдига.**

Това затваря M9 и частта от L6 за реда в хедъра.

---

## 4. Слой за връзката

Пакетите за връзката **не са Action**. Обработват се при получаване и им се отговаря веднага. Към играта стига само резултатът: „свърза се сесия X“, „X излезе“, „свързването не успя“. Това са събития без мрежова логика вътре, например `ServerWorld::AddPlayer(nSessionId)`.

**Светът не се създава при свързване.** `GameWorld` съществува от старта (4.3).

### 4.1. Минимална версия (в сегашната архитектура)

Сменят се двете съществуващи `ProcessPacket`. Те стават „портиер“: пакетите за връзката се обработват там, а игровите се пускат нататък само ако връзката е наред.

**Какво портиерът НЕ може.** Accept и записът в историята стават по-рано, в `ReceivePackets`. Затова:

- **Непознат адрес** (сървър) или **чужд източник** (клиент, L1) пак получава Accept и запис в историята (M8). Това се спира само с филтър в `ReceivePackets` (раздел 9).
- **Изхвърлен reliable игрови пакет е загубен завинаги**, защото подателят вече има ACK. Правило: сървърът праща **reliable** игрови пакети на сесия само след като е получил Accept за нейния ConnectionAccepted (сесия Pending → Confirmed). Unreliable снимките може да се пращат веднага. Днес всички игрови пакети са unreliable, затова правилото още не пречи.

**Сървър.** Собствеността се обръща:

- `SessionManager` става член на `Server` и се създава **преди** `NetworkManager`.
- `NetworkManager` го получава в конструктора.
- `ServerContext` държи референция към него.

Така `NetworkManager` не зависи от `ServerContext`. Цикълът изчезва напълно в стъпка 4, когато `NetworkManager` спре да вика `ServerActionManager`, който включва `ServerContext.h`.

```cpp
// server/source/Networking/NetworkManager.cpp
NetworkManager::NetworkManager(..., SessionManager& oSessions)            // ново: SessionManager&
    : NetworkEndpoint(...), m_oSessions(oSessions) {}

bool NetworkManager::ProcessPacket(const IN networking::ReceivedPacket& oPacket)
{
    const auto nSessionId = m_oSessions.FindByAddress(oPacket.oSocketAddress);   // ново

    if (GetPacketTraits(oPacket.ePacketType).eLayer == PacketLayer::Connection)
        return HandleConnectionPacket(oPacket, nSessionId);

    if (!nSessionId)
    {
        LOG_DEBUG(SERVER_LOG_PACKET_FROM_UNKNOWN_ADDRESS, ...);          // ново; съзнателно изхвърлен
        return true;                                                     // не е грешка → без WARN
    }

    // до стъпка 4: както днес
    return ServerActionManager::GetInstance().Submit(oPacket);
    // от стъпка 4: m_oGamePackets.push_back({ *nSessionId, oPacket });   (Server го подава на dispatcher-а, раздел 5)
}

bool NetworkManager::HandleConnectionPacket(const ReceivedPacket& oPacket, std::optional<SessionId> nSessionId)
{
    switch (oPacket.ePacketType)
    {
    case PacketTypes::ConnectToServer:
    {
        if (nSessionId)                                  // нов опит от същия адрес (нов RequestId)
            return SendConnectionAccepted(*nSessionId, oPacket.oSocketAddress);

        const auto nNewId = m_oSessions.CreateSession(oPacket.oSocketAddress);   // optional, проверява за пълен
        if (!nNewId)
            return SendConnectionRejected(RejectReason::ServerFull, oPacket.oSocketAddress);

        SendConnectionAccepted(*nNewId, oPacket.oSocketAddress);
        m_oConnectedSessions.push_back(*nNewId);         // ново; играта го взема в Server::Run
        return true;
    }

    // по-късно: Heartbeat (lastSeen), Disconnect (m_oDisconnectedSessions + RemoveSession)
    default:
        return true;
    }
}

// Server::Run, на всеки мрежов тик:
m_oNetworkManager->Update();
for (const auto nId : m_oNetworkManager->TakeConnectedSessions())       // ново, std::exchange
    m_oServerContext->oServerWorld->AddPlayer(nId);                    // ново (L64)
ServerActionManager::GetInstance().Execute(*m_oServerContext, ActionCategory::System);
```

**Повторенията на ConnectToServer.** Повторенията от опашката имат същия `RequestId`, затова `ReceivePackets` ги изхвърля като дубликат, преди `ProcessPacket` и без нов Accept (M3). Клонът `if (nSessionId)` се стига само при нов опит с нов `RequestId`, например бутон „Опитай пак“. Затова за надеждно ръкостискане M3 трябва да се оправи в същата стъпка.

**Клиент.** `NetworkClient` пази състоянието и ID-то на сесията. Отговорът на ConnectToServer е и неявно потвърждение, затова чакащият ConnectToServer се маха от опашката за повторение при Accepted, Rejected или timeout. Иначе е `Unlimited` и се праща вечно.

```cpp
// sandbox/source/Client/Network/NetworkClient.cpp
bool NetworkClient::ProcessPacket(const IN networking::ReceivedPacket& oPacket)
{
    if (GetPacketTraits(oPacket.ePacketType).eLayer == PacketLayer::Connection)
        return HandleConnectionPacket(oPacket);

    if (m_eConnectionStatus != ConnectionStatuses::Connected)
    {
        LOG_DEBUG(CLIENT_LOG_PACKET_BEFORE_CONNECTED, ...);              // ново; съзнателно изхвърлен
        return true;
    }

    // до стъпка 4: както днес
    return ClientActionManager::GetInstance().Submit(oPacket);
    // от стъпка 4: m_oGamePackets.push_back(oPacket);   (GameApplication го подава на dispatcher-а, раздел 5)
}

bool NetworkClient::HandleConnectionPacket(const ReceivedPacket& oPacket)
{
    if (m_eConnectionStatus != ConnectionStatuses::Connecting)
        return true;                                     // закъснял отговор след timeout или вече Connected → игнорира се

    switch (oPacket.ePacketType)
    {
    case PacketTypes::ConnectionAccepted:
        // Deserialize → m_nSessionId                     (ново поле, GetSessionId())
        m_eConnectionStatus = ConnectionStatuses::Connected;
        break;

    case PacketTypes::ConnectionRejected:
        // Deserialize → m_eRejectReason                  (ново поле)
        m_eConnectionStatus = ConnectionStatuses::Failed; // ново състояние
        break;

    default:
        return true;
    }

    m_oPendingPacketsQueueManager.Remove({ m_oServerAddress, m_nConnectRequestId });   // запомнен при ConnectToServer()
    return true;
}
```

`ConnectingGameStateLayer`:

- при `Connected` записва `m_oGameContext.nSessionId = pNetworkClient->GetSessionId()` **преди** `ChangeGameStateEvent`. Днес това го прави `ConnectionAccptedAction`, а `ExampleBaseGameLayer::Initialize` връща false при `nSessionId == 0`;
- при `Failed` или timeout за свързването (M4) показва грешка.

**Какво изчезва:** `ConnectToServerAction` и `ConnectionAccptedAction`.

**Какво трябва да се добави:**

- `using SessionId = uint32_t;` на едно място за сървъра, пакетите и `Player` (L15);
- `ConnectionRejectedPacket { RejectReason eReason; }` и `enum class RejectReason { ServerFull, VersionMismatch };`;
- `SessionManager::FindByAddress`, а `CreateSession` да връща `std::optional<SessionId>`;
- `NetworkManager::TakeConnectedSessions()`, `ServerWorld::AddPlayer`;
- `NetworkClient::GetSessionId()`, `ConnectionStatuses::Failed`, `m_nConnectRequestId`;
- логове `SERVER_LOG_PACKET_FROM_UNKNOWN_ADDRESS` и `CLIENT_LOG_PACKET_BEFORE_CONNECTED` (DEBUG).

**Предпоставки:**

- **стъпка 1** (`GameWorld` от старта). ConnectionAccepted и WorldSimulation може да дойдат в една партида и снимката минава портиера веднага след `Connected`, докато още е активен `ConnectingGameStateLayer`;
- **M3** (повторен Accept за дубликат);
- **M5:** `SendPacket` да връща true за reliable пакет, приет в опашката за повторение. Иначе резултатът от `SendConnectionAccepted` е подвеждащ.

### 4.2. Пълна версия (по-късно, ако networking трябва да е самостоятелен)

Слоят за връзката живее в networking и връща на играта списък от събития. Играта не вижда пакети за връзката, а мрежата не знае нищо за играта.

```cpp
enum class NetEventType { ClientConnected, ClientDisconnected,   // сървър
                          Connected, ConnectionFailed,           // клиент
                          GamePacket };                          // и двете

struct NetEvent
{
    NetEventType   eType;
    SessionId      nSessionId = 0;
    RejectReason   eReason{};            // при ConnectionFailed
    ReceivedPacket oPacket;              // само при GamePacket
};
```

**Сървър:**

```cpp
class ServerConnectionLayer                 // networking
{
    NetworkEndpoint  m_oEndpoint;
    SessionManager   m_oSessions;           // местен от server в networking
    vector<NetEvent> m_oEvents;

public:
    vector<NetEvent> Update()               // веднъж на тик
    {
        for (packet : m_oEndpoint.Receive())
            HandlePacket(packet);           // логиката от 4.1 + Heartbeat/Disconnect
        CheckTimeouts();                    // без пакет от сесията N секунди → ClientDisconnected
        return std::exchange(m_oEvents, {});
    }
};

void Server::Tick()
{
    for (auto& oEvent : m_oConnectionLayer.Update())
    {
        switch (oEvent.eType)
        {
        case NetEventType::ClientConnected:    m_oWorld.AddPlayer(oEvent.nSessionId);    break;
        case NetEventType::ClientDisconnected: m_oWorld.RemovePlayer(oEvent.nSessionId); break;
        case NetEventType::GamePacket:         m_oDispatcher.Dispatch(m_oContext.oActionQueue, oEvent.nSessionId, oEvent.oPacket); break;
        }
    }
    ...
}
```

**Клиент:**

```cpp
class ClientConnectionLayer                 // networking
{
    enum State { Disconnected, Connecting, Connected };
    // Connect(): Connecting + ConnectToServer (RequestId се запомня)
    // Update(): пакети + timeout при Connecting + Heartbeat всяка секунда при Connected
    //   ConnectionAccepted/Rejected → само при Connecting; махат чакащия ConnectToServer
    //   игрови пакети               → GamePacket само при Connected
};

void GameApplication::OnUpdate()            // веднъж на кадър, ПРЕДИ слоевете
{
    for (auto& oEvent : m_oContext.oNet.Update())
    {
        switch (oEvent.eType)
        {
        case NetEventType::Connected:        m_oContext.nSessionId = oEvent.nSessionId; RequestState(InGame); break;
        case NetEventType::ConnectionFailed: RequestState(ErrorScreen);                                     break;
        case NetEventType::GamePacket:       m_oDispatcher.Dispatch(m_oContext.oActionQueue, oEvent.oPacket); break;
        }
    }

    m_oContext.oActionQueue.Execute(m_oContext, ActionCategory::System);
    m_oContext.oActionQueue.Execute(m_oContext, ActionCategory::Gameplay);
    ApplyPendingStateChange();              // смяна на слоя тук, не по средата на OnUpdate на слоя
    Application::OnUpdate();                // слоевете само четат модела и рисуват
}
```

Какво дава пълната версия в повече от 4.1:

- networking може да се тества и ползва отделно;
- мрежата се обработва на едно място, без pump във всеки слой;
- heartbeat, timeout и disconnect имат естествено място (M1).

### 4.3. Реакцията на играта при свързване

- **Сървър:** нова сесия → `ServerWorld::AddPlayer(nSessionId)`, извикан от `Server::Run` чрез `TakeConnectedSessions()`, т.е. в определен момент от тика. При прекъсване → `RemovePlayer`. И двете капсулират `m_oPlayers` (L64).
- **Клиент:** при `Connected` се записва `nSessionId` в `GameContext` и се сменя състоянието. **`GameWorld` е член на `GameContext` от старта** и може да е празен. Слоят само чете от него. Това затваря H4 и не зависи от останалото.

### 4.4. Версия на протокола и отказ

Днес `PacketHeader::Deserialize` отхвърля пакет с друга версия, преди да стигне до `ProcessPacket` (PacketHeader.cpp:43). Затова клиент с друга версия не може да получи `ConnectionRejected(VersionMismatch)`, а неговият ConnectToServer е `Unlimited` и се праща вечно (L6).

Решение, заедно с новия ред в хедъра от раздел 3:

- magic, версия и тип са първи и не се местят. Затова и при друга версия типът се чете надеждно.
- **Сървър:** при различна версия хедърът се приема само за `ConnectToServer`, а слоят за връзката отговаря с `VersionMismatch`. Всичко друго с различна версия се изхвърля в хедъра.
- **Клиент:** същото правило за `ConnectionRejected`, иначе клиентът изхвърля самия отказ.
- **Форматът на `Accept` и `ConnectionRejected` се замразява**, за да ги чете и клиент с друга версия.
- Отказът работи само за клиенти от версията, която въвежда правилото, нататък. По-старите пак ще чакат до timeout (M4).

---

## 5. Dispatcher, който създава Actions

Решение (2026-12-15): **Actions остават за игровите действия, поне засега.** Едно действие е един клас, например `CastSpellAction` или `SimulateWorldAction`. Класът има име, данни и `Execute`, лесно се тества и логва, а по-късно може да се записва и преиграва (Command pattern).

Проблемите от раздел 1 не идват от самите Actions, а от три неща около тях. Dispatcher-ът решава и трите:

- **кои пакети стават Action:** само игровите, не тези за връзката (раздел 4);
- **как се създава Action:** два switch-а, `PacketFactory`, `dynamic_cast` и две копия на данните;
- **кой ги държи:** singleton, в който пишат `NetworkClient` и `NetworkManager` (L21).

**Какво прави dispatcher-ът.** Таблица, индексирана по `PacketTypes`, която казва „пакет X → Action Y“. Регистрира се веднъж за всеки тип. Регистрацията сама създава функцията, която:

1. десериализира в точния тип пакет;
2. създава Action-а, като **мести** пакета в него;
3. слага го в `ActionQueue`.

Затова `PacketFactory`, двата `ConstructAction` switch-а и `dynamic_cast` вече не са нужни.

**Кой притежава dispatcher-а.** Не `NetworkClient` / `NetworkManager`, а притежателят на контекста: `GameApplication` на клиента и `Server` на сървъра.

- `ProcessPacket` само класифицира. Пакетите за връзката се обработват там, а игровите се трупат във вектор, който се взема с `TakeGamePackets()`.
- Притежателят ги взема и вика `Dispatch` в определен момент от кадъра или тика.
- `ReceivedPacket` трябва да се **мести** във вектора, а не да се копира. Днес `ProcessPacket` получава `const ReceivedPacket&`, затова `push_back` би копирал payload-а. `ProcessPackets` да подава пакета като `ReceivedPacket&&`, защото опашката се чисти веднага след това.

Това е и формата на 4.2 и маха обърнатата зависимост към singleton-а (L21).

```cpp
// networking/Packets/PacketDispatcher.h   (ново)
template<class TContext, class... TArgs>          // TArgs: на сървъра SessionId, на клиента нищо
class PacketDispatcher final : public common::NonCopyableObject
{
    using Queue   = common::actions::ActionQueue<TContext>;
    using Creator = std::function<bool(Queue&, TArgs..., const ReceivedPacket&)>;

public:
    // TAction трябва да има конструктор (TArgs..., TPacket&&)
    template<class TPacket, class TAction>
    void On()
    {
        static_assert(std::is_base_of_v<common::actions::IAction<TContext>, TAction>);
        static_assert(std::is_nothrow_move_constructible_v<TPacket>);   // хваща пакет, който реално се копира

        m_oCreators[Index(TPacket::Type)] =
            [](Queue& oQueue, TArgs... oArgs, const ReceivedPacket& oReceived)
            {
                TPacket oPacket;
                common::PacketReader oReader(oReceived.oPacketPayload);
                if (!oPacket.Deserialize(oReader) || !oReader.IsFullyConsumed())   // L9: и излишни байтове са грешка
                {
                    LOG_WARN(NET_LOG_PACKET_DESERIALIZE_FAILED, GetPacketName(TPacket::Type),
                             oReceived.nRequestId, oReceived.oSocketAddress.ToString());
                    return false;
                }

                // точният тип, без cast; пакетът се мести, не се копира
                return oQueue.Enqueue(common::CreateScope<TAction>(oArgs..., std::move(oPacket)));
            };
    }

    bool Dispatch(Queue& oQueue, TArgs... oArgs, const ReceivedPacket& oReceived)
    {
        const size_t nIndex = Index(oReceived.ePacketType);
        if (nIndex >= m_oCreators.size() || !m_oCreators[nIndex])        // защита и преди M9
        {
            LOG_WARN(NET_LOG_NO_ACTION_FOR_PACKET, GetPacketName(oReceived.ePacketType));   // нов макрос
            return false;
        }
        return m_oCreators[nIndex](oQueue, oArgs..., oReceived);
    }

private:
    static size_t Index(const PacketTypes eType) { return static_cast<size_t>(eType); }

    std::array<Creator, static_cast<size_t>(PacketTypes::PacketCount)> m_oCreators{};
};
```

Новият `NET_LOG_NO_ACTION_FOR_PACKET` (с `LOG_WITH_FUNCTION`, в `NetworkingLogMessages.h`) заменя `CLIENT_LOG_NO_ACTION_FOR_PACKET` и `SERVER_LOG_NO_ACTION_FOR_PACKET`. `PacketReader::IsFullyConsumed()` е ново (L9).

**Пакетите трябва да могат да се местят.** Деклариран деструктор, дори `= default`, спира автоматичния move конструктор. Тогава `std::move(oPacket)` тихо копира целия пакет. Днес `WorldSimulationPacket` има `~WorldSimulationPacket() = default;` и затова `std::move` копира вектора с играчите. Правило: наследниците на `Packet` **не декларират деструктор**, защото виртуалният в `Packet` стига. Ако все пак е нужен, move операциите се добавят изрично с `= default`. `static_assert`-ът в `On<>` хваща нарушението при компилация, защото неявното копие на вектор не е `noexcept`.

Dispatcher-ът не изпълнява нищо и не държи контекст. Той само превръща пакет в Action и го слага в опашката. Затова не зависи от `GameContext` / `ServerContext` и може да е в networking.

**Регистрация и изпълнение:**

```cpp
// клиент, GameApplication::Initialize
m_oDispatcher.On<WorldSimulationPacket, SimulateWorldAction>();

// GameApplication.h: void OnUpdate() override;   (ново; днес GameApplication не го override-ва)
void GameApplication::OnUpdate()
{
    m_oGameContext->pNetworkClient->Update();                      // pump-ът се мести тук от слоевете
    for (const auto& oPacket : m_oGameContext->pNetworkClient->TakeGamePackets())
        m_oDispatcher.Dispatch(m_oGameContext->oActionQueue, oPacket);
    m_oGameContext->oActionQueue.Execute(*m_oGameContext, ActionCategory::System);
    m_oGameContext->oActionQueue.Execute(*m_oGameContext, ActionCategory::Gameplay);

    engine::Application::OnUpdate();                               // GameTime + слоевете
}

// сървър, в началото на Server::Run (или нов Server::Initialize); Action-ът знае кой е пратил
m_oDispatcher.On<CastSpellPacket, CastSpellAction>();

// Server::Run, на всеки мрежов тик:
m_oNetworkManager->Update();
for (const auto& [nId, oPacket] : m_oNetworkManager->TakeGamePackets())
    m_oDispatcher.Dispatch(m_oServerContext->oActionQueue, nId, oPacket);
m_oServerContext->oActionQueue.Execute(*m_oServerContext, ActionCategory::System);
// Gameplay се изпълнява в Simulate(), както днес
```

Pump-ът на мрежата и изпълнението на клиента се местят от слоевете (`ConnectingGameStateLayer`, `ExampleBaseGameLayer`) в `GameApplication::OnUpdate`. Слоевете вече не викат нито `pNetworkClient->Update()`, нито `Execute`. Така:

- пакет, получен в кадъра, се изпълнява в същия кадър, преди слоевете;
- слой, който е активен в момента, не може да изпусне или да изпълни Action, който не е за него.

`ConnectingGameStateLayer` още проверява състоянието на връзката и праща `ChangeGameStateEvent`. Отлагането на смяната на слоя (`ApplyPendingStateChange`) е в 4.2.

|                             | Сега                                  | С dispatcher + Actions                                                  |
| --------------------------- | ------------------------------------- | ----------------------------------------------------------------------- |
| Места за нов пакет          | около 6                               | 4: enum + traits, клас на пакета, клас на Action-а, ред `On<>`          |
| switch по типа              | 2                                     | 0                                                                       |
| `dynamic_cast`              | при всеки пакет на клиента            | няма                                                                    |
| Копия след десериализацията | 2 (в Action-а)                        | 0: пакетът се мести в Action-а (ако пакетът няма деклариран деструктор) |
| Заделяне на памет за пакет  | 2: пакетът в `PacketFactory` + Action | 1: Action; пакетът е на стека и се мести                                |
| `PacketReader`              | копира буфера (L52)                   | същото, докато не мине на `std::span`                                   |
| `PacketFactory`             | нужен                                 | не е нужен (L61 отпада)                                                 |
| Пакет без Action            | WARN в default на switch              | WARN в `Dispatch`                                                       |
| Кой държи опашката          | singleton                             | контекстът (`GameContext`, `ServerContext`)                             |

В dispatcher-а се регистрират **само игрови пакети**. Пакетите за връзката се обработват в `ProcessPacket` и не стигат до него.

---

## 6. Actions: какво са и как се изпълняват

**Какво е Action.** Едно игрово действие, получено по мрежата. Например заклинание, използване на предмет или нова снимка на света.

- Държи данните на пакета (преместен) и на сървъра `SessionId` на подателя. Не държи адрес, защото сесията вече е намерена в `ProcessPacket`.
- Получава контекста в `Execute(TContext&)`. Не пази указатели към неща от контекста, защото може да изчезнат (урокът от H4).
- Само казва **какво** и **кога**. Тежката логика, която върви на всеки тик (прилагане на вход, интерполация), е в света (`ServerWorld`, `GameWorld`), а Action-ът я вика.
- **Сесията може вече да я няма.** Gameplay Action чака до 100 ms за `Simulate()`, а междувременно играчът може да е излязъл (стъпка 7). Това е нормално: `Execute` връща true с DEBUG лог, а не false с WARN. Затова `SessionId` не се преизползва, докато в опашката може да има Actions за него (L17).

**Какво НЕ е Action:**

- пакетите за връзката: ConnectToServer, ConnectionAccepted, ConnectionRejected, Heartbeat, Disconnect (раздел 4);
- Accept (транспорт).

Снимките и входът минават през Action, но той **само слага данните в буфер**:

- `SimulateWorldAction` вика `GameWorld::SaveSnapshot` (раздел 7);
- `PlayerInputAction` вика `ServerWorld::QueueInput` (раздел 8).

Така всички игрови пакети минават по един път, а логиката на тика остава в света.

**Базовият клас** е започнатият `common::actions::IAction<TContext>`. Той замества `ClientAction` и `ServerAction`.

```cpp
// common/Actions/IAction.h
template<class TContext>
class IAction
{
public:
    virtual ~IAction() = default;

    virtual bool Execute(TContext& oContext) PURE;
    virtual void OnFailure(TContext& oContext) {}      // по избор; празна по подразбиране
    virtual ActionCategory GetCategory() const PURE;   // чрез ACTION_CATEGORY(...)
};

// server/source/Actions/CastSpellAction.h   (пример, бъдещо)
class CastSpellAction final : public common::actions::IAction<ServerContext>
{
public:
    ACTION_CATEGORY(Gameplay)

    CastSpellAction(SessionId nCaster, CastSpellPacket&& oPacket)
        : m_nCaster(nCaster), m_oPacket(std::move(oPacket)) {}

    bool Execute(ServerContext& oContext) override
    {
        // ServerWorld::CastSpell връща true и при изчезнала сесия (DEBUG), false само при истинска грешка
        return oContext.oServerWorld->CastSpell(m_nCaster, m_oPacket.nSpellId, m_oPacket.oTarget);
    }

private:
    SessionId       m_nCaster;
    CastSpellPacket m_oPacket;
};

// sandbox: SimulateWorldAction, преработен
class SimulateWorldAction final : public common::actions::IAction<GameContext>
{
public:
    ACTION_CATEGORY(Gameplay)

    explicit SimulateWorldAction(WorldSimulationPacket&& oPacket) : m_oPacket(std::move(oPacket)) {}

    bool Execute(GameContext& oContext) override
    {
        oContext.pGameWorld->SaveSnapshot(m_oPacket.oPlayers);   // GameWorld съществува от старта (стъпка 1)
        return true;
    }

private:
    WorldSimulationPacket m_oPacket;
};
```

**Опашката** е започнатият `common::actions::ActionQueue<TContext>`. Тя е член на контекста (`GameContext::oActionQueue`, `ServerContext::oActionQueue`), за да може Action да добави друг Action по време на `Execute`. Всяка категория има собствен вектор, така че M25 се затваря.

```cpp
// common/Actions/ActionQueue.h
template<class TContext>
class ActionQueue final : public NonCopyableObject
{
    using Action = Scope<IAction<TContext>>;

public:
    bool Enqueue(Action pAction)
    {
        if (!pAction)
            return false;

        auto& oQueue = m_oQueues[pAction->GetCategory()];
        if (oQueue.size() >= n_MAX_QUEUED_ACTIONS)                     // таванът остава (L2)
        {
            LOG_WARN(COMMON_LOG_ACTION_QUEUE_FULL, typeid(*pAction).name(), n_MAX_QUEUED_ACTIONS);
            return false;
        }
        oQueue.push_back(std::move(pAction));
        return true;
    }

    void Execute(TContext& oContext, const ActionCategory eCategory)
    {
        auto oActions = std::exchange(m_oQueues[eCategory], {});      // нов Action по време на Execute не чупи цикъла
        for (auto& pAction : oActions)
        {
            if (pAction->Execute(oContext))
                continue;

            pAction->OnFailure(oContext);
            LOG_WARN(COMMON_LOG_ACTION_FAILED, typeid(*pAction).name());
        }
    }

private:
    std::unordered_map<ActionCategory, std::vector<Action>> m_oQueues;
};
```

**Какво трябва да се оправи в започнатия код в `common/Actions`** (днес никой не го включва, затова билдът минава):

- `MAX_QUEUED_ACTIONS` не съществува. Константата е `common::n_MAX_QUEUED_ACTIONS` от `CommonConfig.h`, а `ActionQueue.h` трябва да го включва.
- `typeid(oAction->get())` не се компилира. Трябва да е `typeid(*pAction)`, за да даде името на конкретния клас.
- Обхождането и `clear()` върху същия вектор се заменят със `std::exchange`. Иначе Action, добавен по време на `Execute`, чупи итератора.
- `OnFailure` е `PURE` и връща `bool`, който никой не чете. По-удобно е `void` с празна реализация по подразбиране.
- Празните конструктор и деструктор може да са `= default`.

**Ограничения на опашката, които остават засега:**

- **Таванът е общ за категорията, не за сесия.** Един клиент, който праща много, може да запълни 256-те места за Gameplay и другите играчи да губят действия. Всеки изхвърлен Action е отделен WARN. По-късно: таван за сесия, проверен преди `Enqueue`, и WARN веднъж на N пъти.
- **Action, изхвърлен при пълна опашка, е загубен завинаги, ако пакетът е бил reliable.** Accept вече е пратен в `ReceivePackets`. Важи същото като за портиера в 4.1.

**Кога се изпълняват:**

- **Клиент:** в `GameApplication::OnUpdate`, веднага след `Dispatch` и преди слоевете. Изпълняват се и двете категории, System и после Gameplay, за да не остане забравен Action с другата категория.
- **Сървър:** System на всеки мрежов тик в `Server::Run`, а Gameplay в `Simulate()`. Двете честоти остават, докато сървърът не мине на един фиксиран тик (раздел 8). Тогава категориите може да се слеят, а Actions остават.

**Какво става със сегашните класове:**

- `ClientAction` и `ServerAction` се заменят с `IAction<GameContext>` и `IAction<ServerContext>`. `m_oClientAddress` от `ServerAction` се заменя със `SessionId`.
- `ActionCategory` на сървъра (`server/source/Actions/Base/ActionCategory.h`, с `Undefined`) и празният `ActionCatergory` на клиента (`sandbox/.../Actions/Base/ActionCategory.h`) се заменят с общия от `common/Actions`.
- `ClientActionManager` и `ServerActionManager` (singleton, `Submit`, `ConstructAction`) отпадат. Заменят ги dispatcher-ът и опашката в контекста.
- `ConnectToServerAction` и `ConnectionAccptedAction` отпадат още в стъпка 3. Тяхната работа е в слоя за връзката.
- `SimulateWorldAction` остава, преработен както е показано горе.

---

## 7. Снимки на света (когато има движение)

- `WorldSimulationPacket` носи `uint32 nTick`, номера на сървърния тик (L69).
- `GameWorld` пази буфер с последните 2–3 снимки по тик. Снимка с тик, по-малък или равен на последния приет, се изхвърля, затова UDP разместването не връща играчите назад.
- Рисуването интерполира между двете снимки около `сега − ~100 ms`, вместо да скача на 10 Hz.
- `SyncPlayers` маха обектите на играчи, които ги няма в снимката. За това е нужен `RemoveGameObject` в `BaseGameLayer` (L68).
- Буферът съществува от старта и може да е празен, така че редът на пристигане не може да доведе до срив.

---

## 8. Вход и сървърен тик (когато има вход)

- Сървърът има **един фиксиран тик за симулация** (30 или 60 Hz) и праща снимка на всеки N тика. Сега Gameplay се изпълнява само в `Simulate()` на 10 Hz, така че входът би чакал до 100 ms и би се прилагал на пачки.
- Входът е **данни**: `InputCommand { uint32 nSeq; uint16 nButtons; ... }`.
  - Праща се unreliable, като всеки пакет повтаря последните 3 входа.
  - `PlayerInputAction` (категория System) само слага входа в малък буфер за сесията (`ServerWorld::QueueInput`). Симулацията взема по един вход на тик. Входът не чака в опашката на Actions до `Simulate()`.
- Снимката връща последния обработен `nSeq` на всеки клиент. С това по-късно може да се добави предсказване на клиента без нов дизайн.

---

## 9. Други неща, които дизайнът изисква или отлага

- **Транспорт.** Предпоставка за надеждно ръкостискане, отделно от дизайна:
  - **M3:** повторен Accept за дубликат;
  - **M10:** прозорец за дубликати, който покрива времето за повторение;
  - **M5:** `SendPacket` = true за приет reliable пакет;
  - **L1 и M8:** филтър по източник в `ReceivePackets` преди Accept и историята. На клиента това е адресът на сървъра или `connect()` на сокета, а на сървъра историята се пази само за познати сесии и за ConnectToServer.
- **Heartbeat, timeout, Disconnect (M1, M4):** в слоя за връзката.
- **Подредени reliable събития.** Заклинание, удар, смърт и чат трябва да носят тика, в който са станали, или да минават по подреден reliable канал. Иначе „смърт“ може да дойде преди „удар“. Пращат се само на потвърдени сесии (4.1).
- **SessionId.** Един общ тип (L15), непредсказуем или с токен (L17).

---

## 10. План по стъпки

Колоната „Изисква“ показва зависимостите. Колоната „Затваря“ сочи находките в [CODE_REVIEW.md](CODE_REVIEW.md).

| #   | Стъпка                                                                                                                                                                                  | Какво се пипа                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                    | Изисква                                      | Затваря                                          |
| --- | --------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------- | ------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------ | -------------------------------------------- | ------------------------------------------------ |
| 1   | `GameWorld` е член на `GameContext` от старта. **Направено в работното копие, не е commit-нато.**                                                                                       | `GameContext`, `ExampleBaseGameLayer::Initialize`                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                | —                                            | H4                                               |
| 2   | Протокол: `PacketTraits`, `static constexpr Type`, нов ред на хедъра (magic, версия, тип), проверка на типа в хедъра, стратегията и политиката вън от wire формата, вдигане на версията | `PacketTypes.h`, `PacketHeader`, пакетите, `SendPacket`, `ReceivePackets` (решението за Accept)                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                  | —                                            | M9, L6 (редът), L10                              |
| 3   | Слой за връзката, минимална версия (4.1) + отказ по версия (4.4) + M3                                                                                                                   | двете `ProcessPacket`, `SessionManager` (собственост, `FindByAddress`), `Server::Run`, `ServerWorld::AddPlayer`, `NetworkClient` (ID, `Failed`, махане на чакащия connect), `ConnectingGameStateLayer`; махат се `ConnectToServerAction` и `ConnectionAccptedAction`                                                                                                                                                                                                                                                                                                                             | 1, 2 (без 2 класификацията е switch по типа) | M2, M3, M4 (клиент), M5, L6, L15, L64 (частично) |
| 4   | Dispatcher, който създава Actions, и `ActionQueue` в контекста (раздели 5 и 6)                                                                                                          | нов `PacketDispatcher`, `TakeGamePackets()`; довършване на `IAction` и `ActionQueue` в `common/Actions`; `ActionQueue` в `GameContext` и `ServerContext`; изпълнение в `GameApplication` и `Server::Run`; `SimulateWorldAction` на `IAction`; `GameApplication::OnUpdate` (override) с pump-а и изпълнението; от `ConnectingGameStateLayer` и `ExampleBaseGameLayer` се махат `Update()` и `Execute`; `ProcessPacket` мести `ReceivedPacket`; пакетите без деклариран деструктор; махат се `PacketFactory`, двата ActionManager-а, `ClientAction`, `ServerAction` и двата стари `ActionCategory` | 3                                            | M25, L21, L9 (за игровите пакети), L61           |
| 5   | Номер на тика, буфер за снимки, махане на изчезнали играчи (раздел 7)                                                                                                                   | `WorldSimulationPacket`, `GameWorld`, `SyncPlayers`, `BaseGameLayer::RemoveGameObject`                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                           | 1                                            | L69, L68                                         |
| 6   | Фиксиран сървърен тик и вход (раздел 8)                                                                                                                                                 | `Server::Run`, нов `PlayerInputPacket`, `QueueInput`                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                             | 4                                            | —                                                |
| 7   | Heartbeat, timeout, Disconnect; филтър по източник                                                                                                                                      | слоя за връзката, `ReceivePackets`                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                               | 3                                            | M1, M8, L1, L64                                  |
| 8   | По желание: пълна версия (4.2)                                                                                                                                                          | `SessionManager` в networking, игровите пакети в gameShared                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                      | 4, 7                                         | —                                                |

**Стъпки 1–3 стигат, за да е свързването надеждно.** Стъпки 5 и 6 стават нужни, когато се добавят движение и вход.

---

## 11. Взети решения

- Пакетите за връзката (ConnectToServer, ConnectionAccepted, ConnectionRejected, Heartbeat, Disconnect) **не са Action**. Обработват се в слоя за връзката: първо в `ProcessPacket` (4.1), по-късно в networking (4.2).
- Към играта отиват само игрови пакети, и то:
  - на сървъра само от позната сесия, с нейния `SessionId`;
  - на клиента само в състояние `Connected`.
- Съзнателно изхвърлен пакет е DEBUG и `return true`, не грешка.
- Слоят, надеждността и политиката на всеки тип се определят локално, от `PacketTraits`, и при изпращане, и при получаване.
- Хедърът започва с magic, версия, тип и това не се сменя никога.
- `ProcessPacket` само класифицира. Dispatch прави притежателят на контекста (`GameApplication`, `Server`).
- **Actions остават за игровите действия, поне засега** (2026-12-15). Един клас на действие, наследник на `common::actions::IAction<TContext>`. Пакетите за връзката не са Action.
- Dispatcher-ът създава Action-а от пакета (`On<TPacket, TAction>()`), мести пакета в него и го слага в опашката. Без switch, `PacketFactory` и `dynamic_cast`.
- `ActionQueue` е член на контекста (`GameContext`, `ServerContext`), с опашка и таван за всяка категория. Singleton-ите `ClientActionManager` и `ServerActionManager` отпадат.
- Action-ът казва какво и кога. Тежката логика на тика е в света (`GameWorld`, `ServerWorld`).
- Снимките и входът минават през Action, който само ги слага в буфер. Самият вход е данни в буфер по сесия.
- Reliable игрови пакети се пращат само на потвърдени сесии.
- `GameWorld` (моделът) живее колкото `GameContext`. Слоевете само го четат и рисуват.
- Реакцията на играта при свързване (`AddPlayer`) се изпълнява в `Server::Run` чрез `TakeConnectedSessions()`, а не вътре в `ProcessPacket`.
- `SessionId` е `uint32_t`, един тип за всички.
- Започва се от минималната версия (4.1). Пълната версия (4.2) е посоката, ако networking трябва да стане самостоятелен.

## 12. Отворени въпроси

- Две честоти на сървъра (System/Gameplay) или един фиксиран тик, при който категориите се сливат?
- Таван на опашката за всяка сесия и по-рядък WARN при пълна опашка: кога да се добавят?
- Ако Actions станат много или тежки (напр. вход на 60 Hz от много играчи): общ pool за заделянето или директен обработчик за някои типове. Засега не е нужно.
- Игрови пакети преди `Connected` на клиента: да се изхвърлят (сега) или да се буферират?
- Кога да стане пълната версия (4.2): преди или след входа и снимките?
