# Code review — sorcery-madness

Дата: 2026-12-11. Обхват: целият собствен код (`common`, `networking`, `engine`, `sandbox`, `server`, `gameShared`, premake скриптовете, `assets/shaders`). `vendor/` не е преглеждан.

Метод: 9 независими ревюъра (по модул + два напречни: протокол клиент↔сървър и живот на обектите). Всяка находка е проверена от двама скептици; остава само ако и двамата я потвърдят. От 212 потвърдени находки след обединяване на дубликатите остават 93.

## Обобщение

| Тежест | Брой |
|---|---|
| Критично | 1 |
| Високо | 2 |
| Средно | 24 |
| Ниско | 66 |

## Препоръчан ред за оправяне

1. Отблокиране на сървъра: C1 (опашката на ServerActionManager винаги се изпразва). Без това всяка друга сървърна поправка може да остане скрита зад блокирана опашка.
2. UB по нормален път в клиента: H1 (граници на InputManager), M6 (проверка на Initialize в OnAttach и guard за m_oSocket), M13 (VERIFY вместо ASSERT при init на GLFW/glad и Window::Initialize с резултат).
3. Сериализация и валидация на вход, преди нови протоколни функции: M9 (валидация на хедъра, махане на eRetryPolicy от мрежата), L7, L8, L9, L10, L11, M11 (лимит на размера при изпращане), L6 (magic + версия в хедъра и ConnectToServer). Протоколът се сменя веднъж и наведнъж.
4. Надеждност на транспорта: M3 (повторен Accept за дубликати), M10 (история само за reliable или sequence+bitmask), M7 (continue при WSAECONNRESET/WSAEMSGSIZE и SIO_UDP_CONNRESET), L5 (логика на retry политиките), M4 (callback при изхвърлен reliable пакет), M5 (SendPacket = true за приет reliable пакет), L3 (тип RequestId), L4, L13, L14, L2, L52.
5. Свързване клиент-сървър: H2 (ClientActionManager и ProcessPacket, записване на SessionId), след това M2 (ConnectionRejected и идемпотентен connect; зависи от новия тип пакет от стъпка 3), M4 от страна на клиента (timeout, Failed, преход към игрови слой), L1 (филтър по източник), L62, L63.
6. Жизнен цикъл на сесиите: M1 (Disconnect, timeout и heartbeat; зависи от стъпка 5), M8 (историята вързана към сесията), L15 (общ тип SessionId), L16, L17 (токен), L64, L21, L22.
7. Ред на унищожаване и собственост в engine: M17 (слоевете преди GameContext), L23 (Scope<ILayer>), L26, L24, L31, L18 (Logger::Init в main).
8. Графика и ресурси: M14 и M15 заедно (канали, собственост на stbi буфера, идемпотентни Destroy), M16 (GetResource без вмъкване), M21, M22, M20 (blending), M23 (per-draw uniform-и), M24 (layout във VertexArray), L29, L30, L33, L34, L35, L36, L37, L28, L27.
9. Събития и слоеве: M18 (слоевете да получават събития), M19 (ред на Draw), L25, L32.
10. Билд конфигурация: L38 (externalincludedirs и чужди предупреждения; после може да се включи /WX), L39, L40, L41, L42, L43, L44, L45, L59 (условия за /WX).
11. Хигиена и почистване: L49, L50, L48, L46, L47, L51, L53, L54, L55, L56, L57, L60, L61, L65, L66, L19, L20. Накрая L58 (масово преименуване в една отделна промяна, за да не се смесва с логически промени).

## Критично (C)

### C1. Едно неуспешно действие блокира опашката с действия на сървъра завинаги

**Модул:** server · **Къде:** [server/source/Actions/ServerActionManager/ServerActionManager.cpp:35](server/source/Actions/ServerActionManager/ServerActionManager.cpp:35)
**Също:** [server/source/Actions/ServerActionManager/ServerActionManager.cpp:32](server/source/Actions/ServerActionManager/ServerActionManager.cpp:32), [server/source/Server.cpp:57](server/source/Server.cpp:57), [server/source/Networking/NetworkManager.cpp:46](server/source/Networking/NetworkManager.cpp:46)

Execute прави `return false` при първото неуспешно действие и не стига до `m_oActionQueue.clear()` (ред 39). Server::ProcessActions пренебрегва резултата и на всеки тик (10 Hz) пуска същата опашка отначало. Вече успелите действия се изпълняват повторно и също започват да се провалят („already connected“). Обработката спира за всички клиенти, а опашката расте без граница. Задейства се с един повторен ConnectToServer от същия адрес или с 6-и клиент.

**Поправка:** Опашката винаги да се изпразва: `auto oQueue = std::exchange(m_oActionQueue, {});`, после всяко действие да се изпълни, грешката да се логне и да се продължи със следващото. Да се добави горна граница на опашката. Резултатът да се обработва в Server::ProcessActions.


## Високо (H)

### H1. Запис извън m_oKeys при GLFW_KEY_MENU (348) и GLFW_KEY_UNKNOWN (-1)

**Модул:** engine · **Къде:** [engine/source/Engine/InputManager/InputManager.cpp:27](engine/source/Engine/InputManager/InputManager.cpp:27)
**Също:** [engine/source/Engine/InputManager/InputManager.h:5](engine/source/Engine/InputManager/InputManager.h:5), [engine/source/Engine/InputManager/InputManager.cpp:22](engine/source/Engine/InputManager/InputManager.cpp:22), [engine/source/Engine/Core/Application/Window.cpp:60](engine/source/Engine/Core/Application/Window.cpp:60)

KEYBOARD_KEYS_ARRAY_SIZE е 348, а GLFW_KEY_LAST == GLFW_KEY_MENU == 348. Освен това GLFW подава -1 за клавиши без код. Window.cpp подава nKey директно, а SetKeyPressed/IsKeyPressed индексират std::array без проверка. Резултатът е UB при обикновено натискане на клавиш: в Release се поврежда статична памет, в Debug има assert.

**Поправка:** Размер `GLFW_KEY_LAST + 1` и проверка `if (nKeyCode < 0 || nKeyCode >= (int)m_oKeys.size()) return;` в SetKeyPressed и IsKeyPressed. Невалидните кодове да се филтрират и още в callback-а.

### H2. Клиентът изхвърля всички получени пакети и никога не става Connected

**Модул:** client · **Къде:** [sandbox/source/Client/Network/NetworkClient.cpp:78](sandbox/source/Client/Network/NetworkClient.cpp:78)
**Също:** [sandbox/source/Client/GameApplication/Actions/ClientActionManager/ClientActionmanager.cpp:12](sandbox/source/Client/GameApplication/Actions/ClientActionManager/ClientActionmanager.cpp:12), [sandbox/source/Client/GameApplication/Actions/ClientActionManager/ClientActionmanager.cpp:17](sandbox/source/Client/GameApplication/Actions/ClientActionManager/ClientActionmanager.cpp:17), [sandbox/source/Client/GameApplication/Actions/Implementations/ConnectionAcceptedAction.cpp:11](sandbox/source/Client/GameApplication/Actions/Implementations/ConnectionAcceptedAction.cpp:11), [networking/source/Networking/NetworkEndpoint.h:193](networking/source/Networking/NetworkEndpoint.h:193)

NetworkClient::ProcessPacket само връща true, след което ProcessPackets изчиства опашката. ClientActionManager::Submit/Execute са празни заглушки, а ConstructAction и m_oActionQueue никога не се ползват. Клиентът потвърждава ConnectionAccepted с Accept, затова сървърът спира повторните опити, но клиентът остава в Connecting завинаги. Освен това ConnectionAccptedAction::Execute не записва m_nSessionId никъде.

**Поправка:** ProcessPacket да вика `ClientActionManager::GetInstance().Submit(oReceivedPacket)`. Submit: ConstructAction + push_back в опашката. Execute: изпълняване, логване на грешките, clear. Execute да се вика от ConnectingGameStateLayer::OnUpdate с GameContext. Session id-то да се пази в NetworkClient/GameContext.


## Средно (M)

### M1. Сесиите и играчите никога не се освобождават: няма Disconnect, timeout или heartbeat

**Модул:** server · **Къде:** [server/source/Sessions/SessionManager.cpp:15](server/source/Sessions/SessionManager.cpp:15)
**Също:** [server/source/Sessions/SessionManager.h:19](server/source/Sessions/SessionManager.h:19), [sandbox/source/Client/Network/NetworkClient.h:22](sandbox/source/Client/Network/NetworkClient.h:22), [server/source/ServerContext/ServerWorld.h:13](server/source/ServerContext/ServerWorld.h:13), [networking/source/Networking/NetworkingConfig.h:13](networking/source/Networking/NetworkingConfig.h:13)

SessionManager има само CreateSession/GetSession, а лимитът от 5 сесии важи за целия живот на процеса. Всеки рестарт на клиента идва от нов ephemeral порт и заема нов слот. ServerWorld::m_oPlayers също само расте. Клиентът няма Disconnect/Stop и не праща нищо при изход. След 5 стартирания на клиента сървърът отказва всички, а заедно с C1 блокира и опашката.

**Поправка:** Да се добавят DisconnectPacket, RemoveSession (с премахване на Player), време на последна активност в Session и периодично почистване по timeout (keep-alive). NetworkClient да има Stop()/Disconnect(), който се вика и при изход.

### M2. Отказан или повторен connect не получава отговор и клиентът виси

**Модул:** server · **Къде:** [server/source/Actions/Implementations/ConnectToServerAction.cpp:17](server/source/Actions/Implementations/ConnectToServerAction.cpp:17)
**Също:** [server/source/Sessions/SessionManager.cpp:20](server/source/Sessions/SessionManager.cpp:20), [networking/source/Networking/Packets/PacketTypes.h:5](networking/source/Networking/Packets/PacketTypes.h:5)

Когато CreateSession върне nullopt (пълен сървър или адресът вече има сесия), действието само връща false. Клиентът не получава нито ConnectionAccepted със съществуващия SessionId, нито пакет за отказ, защото такъв тип пакет няма. Повторното свързване не е идемпотентно, а освен това захранва C1.

**Поправка:** При съществуваща сесия да се изпрати пак ConnectionAccepted със същия SessionId и да се върне true. При пълен сървър да се изпрати нов пакет ConnectionRejected(reason). Нито един от двата случая не трябва да е фатална грешка за опашката.

### M3. Дубликат на reliable пакет се отхвърля, без Accept да се изпрати отново

**Модул:** networking · **Къде:** [networking/source/Networking/NetworkEndpoint.h:151](networking/source/Networking/NetworkEndpoint.h:151)
**Също:** [networking/source/Networking/NetworkEndpoint.h:180](networking/source/Networking/NetworkEndpoint.h:180)

Проверката IsPacketInHistory прави continue преди блока, който праща AcceptPacket (редове 180-185). Ако първият Accept се загуби, всеки повторен опит на изпращача се отхвърля мълчаливо. Изпращачът изчерпва опитите и логва фалшиво „dropped“, макар пакетът да е доставен и обработен. Reliable слоят не може да се възстанови от загубено потвърждение.

**Поправка:** При дубликат с ePacketSendStrategy == Reliable да се изпрати AcceptPacket отново и чак след това continue. Payload-ът да не се обработва повторно.

### M4. Няма timeout или състояние Failed при свързване; reliable слоят изхвърля пакетите тихо

**Модул:** client · **Къде:** [sandbox/source/Client/GameApplication/GameStates/ConnectingGameState/ConnectingGameStateLayer.cpp:17](sandbox/source/Client/GameApplication/GameStates/ConnectingGameState/ConnectingGameStateLayer.cpp:17)
**Също:** [networking/source/Networking/PendingPacketsQueueManager/PendingPacketsQueueManager.cpp:40](networking/source/Networking/PendingPacketsQueueManager/PendingPacketsQueueManager.cpp:40), [sandbox/source/Client/Network/NetworkClient.cpp:49](sandbox/source/Client/Network/NetworkClient.cpp:49)

OnUpdate проверява само за Connected и няма timeout, Failed състояние или преход към игрови слой след свързване. PendingPacketsQueueManager изтрива изчерпаните reliable пакети само с LOG_WARN (а при Unlimited без лог) и няма callback към горния слой. Когато сървърът не е пуснат, клиентът остава в Connecting завинаги, без съобщение.

**Поправка:** Да се добави callback/събитие OnReliablePacketFailed(type, requestId, address) или GetPacketsToRetry да връща и изхвърлените пакети. Клиентът да мине в Disconnected/Failed при неуспешен ConnectToServer или след N секунди. При Connected да се смени слоят с игровия.

### M5. Неатомарно свързване: сесията остава при грешка, а SendPacket връща false, макар пакетът да е в опашката за повторение

**Модул:** server · **Къде:** [server/source/Actions/Implementations/ConnectToServerAction.cpp:22](server/source/Actions/Implementations/ConnectToServerAction.cpp:22)
**Също:** [networking/source/Networking/NetworkEndpoint.h:81](networking/source/Networking/NetworkEndpoint.h:81), [networking/source/Networking/NetworkEndpoint.h:87](networking/source/Networking/NetworkEndpoint.h:87)

Сесията се създава преди изпращането. Ако SendPacket върне false, Player не се добавя и сесията не се отменя. NetworkEndpoint::SendPacket добавя reliable пакета в pending опашката преди sendto, затова при грешка връща false, но ConnectionAccepted пак ще бъде доставен. Клиентът получава SessionId, който сървърът смята за провален. Слотът е зает завинаги, а действието захранва C1.

**Поправка:** За reliable пакети SendPacket да връща true (пакетът е приет за доставка) или при неуспешно първо изпращане да прави Remove от pending. В действието сесията и играчът да се добавят заедно, или при грешка сесията да се отмени.

### M6. OnAttach пренебрегва резултата от Initialize(): слоят работи с невалиден NetworkClient

**Модул:** engine · **Къде:** [engine/source/Engine/Layers/BaseGameLayer.cpp:16](engine/source/Engine/Layers/BaseGameLayer.cpp:16)
**Също:** [sandbox/source/Client/GameApplication/GameStates/ConnectingGameState/ConnectingGameStateLayer.cpp:31](sandbox/source/Client/GameApplication/GameStates/ConnectingGameState/ConnectingGameStateLayer.cpp:31), [sandbox/source/Client/GameApplication/GameStates/ConnectingGameState/ConnectingGameStateLayer.cpp:24](sandbox/source/Client/GameApplication/GameStates/ConnectingGameState/ConnectingGameStateLayer.cpp:24), [networking/source/Networking/NetworkEndpoint.h:107](networking/source/Networking/NetworkEndpoint.h:107)

BaseGameLayer::OnAttach вика Initialize() без проверка и слоят влиза в LayerStack и при провал. Ако WSAStartup се провали, NetworkClient::Start излиза преди да създаде m_oSocket. После OnUpdate вика Update(), а ReceivePackets дереферира nullptr (NetworkEndpoint.h:107). При неуспешен Open() логът се пълни на всеки кадър.

**Поправка:** `if (!Initialize()) { LOG_ERROR(...); return false; }` преди LoadContent. NetworkEndpoint::Update/ReceivePackets да не работи при !m_bIsRunning или m_oSocket == nullptr.

### M7. Всяка грешка от recvfrom, различна от WSAEWOULDBLOCK, спира приемането за тика

**Модул:** networking · **Къде:** [networking/source/Networking/NetworkEndpoint.h:115](networking/source/Networking/NetworkEndpoint.h:115)
**Също:** [networking/source/Networking/Socket/Base/BaseSocket.cpp:119](networking/source/Networking/Socket/Base/BaseSocket.cpp:119), [networking/source/Networking/Socket/Base/BaseSocket.cpp:100](networking/source/Networking/Socket/Base/BaseSocket.cpp:100)

При WSAECONNRESET (ICMP port unreachable след sendto към затворен клиент, понеже SIO_UDP_CONNRESET не е изключен) и при WSAEMSGSIZE (datagram > 1024 байта) ReceivePackets прави return. BaseSocket::Receive логва ERROR всеки път. Сървърът с един сокет за всички клиенти се забавя при повторения към изключил се клиент, а нападател може да го забавя с големи datagram-и.

**Поправка:** При WSAECONNRESET, WSAEMSGSIZE и WSAENETRESET да се прави continue. В BaseSocket::Open да се извика WSAIoctl(SIO_UDP_CONNRESET, FALSE). Кодът на грешката да се връща от Receive, а не да се чете втори път с WSAGetLastError.

### M8. Историята на получените пакети расте неограничено по адреси и не се нулира при ново свързване

**Модул:** networking · **Къде:** [networking/source/Networking/RevievedPacketsHistory/RecievedPacketsHistory.cpp:36](networking/source/Networking/RevievedPacketsHistory/RecievedPacketsHistory.cpp:36)
**Също:** [networking/source/Networking/NetworkEndpoint.h:178](networking/source/Networking/NetworkEndpoint.h:178)

За всеки нов IP:port, изпратил валиден 10-байтов хедър, се създава deque, който никога не се трие, при това преди каквато и да е проверка за сесия. Ограничена е само дължината (64), но не и броят адреси. Броячът на request id започва от 1 при всеки процес, така че рестартиран клиент на същия порт може да бъде отхвърлен като дубликат.

**Поправка:** Историята да се обвърже с жизнения цикъл на сесията (създава се и се трие заедно с нея) или да има LRU/timeout с горна граница на адресите. По желание: epoch/salt на връзката в хедъра.

### M9. Полетата на хедъра от мрежата не се валидират, а подателят решава дали да получи Accept

**Модул:** networking · **Къде:** [networking/source/Networking/Packets/PacketHeader.cpp:31](networking/source/Networking/Packets/PacketHeader.cpp:31)
**Също:** [networking/source/Networking/Packets/PacketHeader.cpp:40](networking/source/Networking/Packets/PacketHeader.cpp:40), [networking/source/Networking/Packets/PacketHeader.cpp:49](networking/source/Networking/Packets/PacketHeader.cpp:49), [networking/source/Networking/Packets/PacketHeader.cpp:10](networking/source/Networking/Packets/PacketHeader.cpp:10), [networking/source/Networking/NetworkEndpoint.h:127](networking/source/Networking/NetworkEndpoint.h:127), [networking/source/Networking/NetworkEndpoint.h:77](networking/source/Networking/NetworkEndpoint.h:77)

Deserialize прави static_cast на произволни uint16_t към PacketRetryPolicy/PacketSendStrategy/PacketTypes без проверка (не е UB, защото типът е фиксиран). Пакет с тип Undefined или 0xFFFF влиза в историята и в опашката и чак после factory-то го отхвърля. Дали се праща AcceptPacket зависи от полето, което задава подателят. eRetryPolicy пътува по мрежата, макар получателят никога да не го чете.

**Поправка:** В Deserialize да се връща false за Undefined или тип >= Count, както и за стратегия или политика извън диапазона. Надеждността да се определя локално от таблица PacketTypes -> PacketSendStrategy. eRetryPolicy да се махне от wire формата и да се пази само в PendingPacket.

### M10. Прозорецът за дубликати (64 ID) е по-кратък от времето за повторение и включва unreliable пакети

**Модул:** networking · **Къде:** [networking/source/Networking/NetworkEndpoint.h:178](networking/source/Networking/NetworkEndpoint.h:178)
**Също:** [networking/source/Networking/RevievedPacketsHistory/RecievedPacketsHistory.cpp:43](networking/source/Networking/RevievedPacketsHistory/RecievedPacketsHistory.cpp:43)

AddToHistory записва всеки пакет, включително unreliable, а историята пази само последните 64 ID на пир. Първото повторение идва след 3 s, така че при повече от около 21 пакета/s оригиналното ID вече е изпаднало и повторението се обработва втори път. Днес трафикът е малък, но с гейм трафика проблемът ще се прояви. Търсенето е и линейно.

**Поправка:** В историята да влизат само reliable пакети, или да се ползва sequence number с битова маска. Прозорецът да покрива поне max retry timeout × максималния пакетен rate.

### M11. При изпращане не се проверява n_MAX_PACKET_SIZE; size_t се стеснява до int

**Модул:** networking · **Къде:** [networking/source/Networking/NetworkEndpoint.h:84](networking/source/Networking/NetworkEndpoint.h:84)
**Също:** [networking/source/Networking/Socket/Base/BaseSocket.cpp:100](networking/source/Networking/Socket/Base/BaseSocket.cpp:100)

SendPacket подава GetBufferSize() (size_t) към SendPacketInternal(int) без да го сравни с n_MAX_PACKET_SIZE (1024). Получателят чете в буфер с точно този размер, така че по-голям пакет води до WSAEMSGSIZE, губи се и спира приемането (M7). Reliable пакетът се повтаря, докато не бъде изхвърлен. Ограничението се спазва само от едната страна.

**Поправка:** Преди Submit: при GetBufferSize() > n_MAX_PACKET_SIZE да се логва грешка и да се връща false. static_cast<int> да се прави едва след проверката.

### M12. m_oSocketAddress е отсрещният адрес за клиента, но собственият bind адрес за сървъра (капан в API-то)

**Модул:** networking · **Къде:** [networking/source/Networking/NetworkEndpoint.h:79](networking/source/Networking/NetworkEndpoint.h:79)
**Също:** [networking/source/Networking/Socket/Base/BaseSocket.cpp:73](networking/source/Networking/Socket/Base/BaseSocket.cpp:73), [networking/source/Networking/NetworkEndpoint.h:55](networking/source/Networking/NetworkEndpoint.h:55), [networking/source/Networking/Socket/ServerSocket.cpp:22](networking/source/Networking/Socket/ServerSocket.cpp:22)

Когато pSocketAddress == nullptr, SendPacket и BaseSocket::Send използват адреса на сокета. За клиента това е сървърът, а за ServerSocket е 127.0.0.1:3000, тоест самият сървър. Сървърен SendPacket без адрес би изпратил пакета и повторенията му до себе си. Днес всички сървърни извиквания подават адрес, затова проблемът е латентен.

**Поправка:** Да се разделят понятията (GetLocalAddress/GetRemoteAddress) или адресът да е задължителен за NetworkEndpoint<ServerSocket> (отделен overload или ASSERT за nullptr), а клиентът да има SendToServer.

### M13. ASSERT изчезва в Release, а е единствената проверка за грешки при инициализация на GLFW/прозорец/glad

**Модул:** common/engine · **Къде:** [common/source/Common/Assert.h:13](common/source/Common/Assert.h:13)
**Също:** [engine/source/Engine/Core/Application/Window.cpp:32](engine/source/Engine/Core/Application/Window.cpp:32), [engine/source/Engine/Core/Application/Window.cpp:39](engine/source/Engine/Core/Application/Window.cpp:39), [engine/source/Engine/Graphics/OpenGL/OpenGLContext.cpp:19](engine/source/Engine/Graphics/OpenGL/OpenGLContext.cpp:19), [engine/source/Engine/Graphics/OpenGL/OpenGLContext.cpp:36](engine/source/Engine/Graphics/OpenGL/OpenGLContext.cpp:36), [engine/source/Engine/Core/Application/Application.cpp:22](engine/source/Engine/Core/Application/Application.cpp:22), [sandbox/source/Client/Network/NetworkClient.cpp:47](sandbox/source/Client/Network/NetworkClient.cpp:47)

В Release `ASSERT(x)` се разгъва до нищо и изразът не се изчислява. InitializeOpenGLContext винаги връща true (glfwInit се проверява само с ASSERT), m_pWindow и InitializeGlad също се проверяват само с ASSERT, а Application::Initialize винаги връща true. На машина без OpenGL 4.4 core (RDP, VM) следва null deref в glfwSetWindowUserPointer и GL извиквания през празни glad указатели, вместо ясна грешка. Същото важи за NetworkClient::ConnectToServer, който се пази само с ASSERT.

**Поправка:** Да се отделят ASSERT (инварианти) и VERIFY/CHECK (изпълнява се и в Release). За runtime грешки да се ползва `if` с обработка. Window::Initialize да връща bool, а Application::Initialize да връща false преди да създаде Renderer2D.

### M14. Текстурата се качва винаги като RGBA, а stbi_load зарежда с произволен брой канали

**Модул:** engine · **Къде:** [engine/source/Engine/Graphics/OpenGL/Texture2D.cpp:23](engine/source/Engine/Graphics/OpenGL/Texture2D.cpp:23)
**Също:** [engine/source/Engine/ResourceManager/ResourceManager.cpp:59](engine/source/Engine/ResourceManager/ResourceManager.cpp:59)

ResourceManager::LoadTexture2D вика stbi_load(..., 0) и пренебрегва nChannels. glTexImage2D винаги чете w*h*4 байта (GL_RGBA), а GL_UNPACK_ALIGNMENT не се задава. При първия RGB/grayscale/JPG файл ще има четене извън heap буфера. Сегашният Player.png е RGBA и затова засега работи.

**Поправка:** `stbi_load(..., STBI_rgb_alpha)` или подаване на nChannels и избор на GL_RED/GL_RGB/GL_RGBA, плюс `glPixelStorei(GL_UNPACK_ALIGNMENT, 1)`.

### M15. Texture2D скрито притежава stbi буфера, а публичните Destroy() не са идемпотентни

**Модул:** engine · **Къде:** [engine/source/Engine/Graphics/OpenGL/Texture2D.cpp:43](engine/source/Engine/Graphics/OpenGL/Texture2D.cpp:43)
**Също:** [engine/source/Engine/Graphics/OpenGL/Texture2D.cpp:40](engine/source/Engine/Graphics/OpenGL/Texture2D.cpp:40), [engine/source/Engine/Graphics/OpenGL/Shader.cpp:45](engine/source/Engine/Graphics/OpenGL/Shader.cpp:45), [engine/source/Engine/Graphics/OpenGL/VertexArray.cpp:32](engine/source/Engine/Graphics/OpenGL/VertexArray.cpp:32), [engine/source/Engine/Graphics/OpenGL/Texture2D.h:28](engine/source/Engine/Graphics/OpenGL/Texture2D.h:28)

Конструкторът приема суров PBYTE, а Destroy() вика stbi_image_free, тоест буфер от std::vector или new[] ще бъде освободен с чужд allocator. Пикселите стоят в RAM през целия живот на текстурата. Destroy() е public, не нулира указателя (той е `BYTE* const`) и не нулира m_nObjectID. Ръчно извикване плюс деструктора дава double free и glDelete* на рециклирано име. Shader и VertexArray имат същия проблем с ID-то.

**Поправка:** stbi буферът да се освобождава в ResourceManager веднага след Generate (unique_ptr с deleter stbi_image_free), а Texture2D да не пази указател. Всеки Destroy да проверява и нулира m_nObjectID, както VertexBuffer::Destroy. По-добре Destroy да е protected.

### M16. GetResource вмъква nullptr в картата и „отравя“ следващите Load* извиквания

**Модул:** engine · **Къде:** [engine/source/Engine/ResourceManager/ResourceManager.h:44](engine/source/Engine/ResourceManager/ResourceManager.h:44)
**Също:** [engine/source/Engine/ResourceManager/ResourceManager.cpp:30](engine/source/Engine/ResourceManager/ResourceManager.cpp:30), [engine/source/Engine/ResourceManager/ResourceManager.cpp:49](engine/source/Engine/ResourceManager/ResourceManager.cpp:49), [engine/source/Engine/ResourceManager/ResourceManager.cpp:77](engine/source/Engine/ResourceManager/ResourceManager.cpp:77), [engine/source/Engine/ResourceManager/ResourceManager.cpp:83](engine/source/Engine/ResourceManager/ResourceManager.cpp:83)

`m_ResourcesMap[strResourceName]` вмъква празен запис при липсващо име. Load* проверяват само contains() и връщат true с „already loaded“, без да създадат ресурса. Самият LoadMaterial трови така имената на шейдър или текстура, ако те още не са заредени. Всички типове са в една карта, а Load* за същото име с други пътища мълчаливо връща старото.

**Поправка:** GetResource да ползва find() и да връща nullptr без вмъкване (и да стане const). Load* да проверяват, че стойността не е null и е от очаквания тип, или да се ползват отделни карти за всеки тип. При различни пътища за същото име: LOG_WARN и false.

### M17. Слоевете се унищожават след членовете на наследника, затова GameContext& в слоя виси

**Модул:** engine/client · **Къде:** [engine/source/Engine/Core/Application/Application.h:47](engine/source/Engine/Core/Application/Application.h:47)
**Също:** [sandbox/source/Client/GameApplication/GameApplication.h:16](sandbox/source/Client/GameApplication/GameApplication.h:16), [sandbox/source/Client/GameApplication/GameStates/ConnectingGameState/ConnectingGameStateLayer.h:23](sandbox/source/Client/GameApplication/GameStates/ConnectingGameState/ConnectingGameStateLayer.h:23), [engine/source/Engine/Layers/LayerStack.cpp:75](engine/source/Engine/Layers/LayerStack.cpp:75)

LayerStack е член на базовия Application и вика OnDetach/delete на слоевете чак след ~GameApplication. Тогава m_oGameContext (заедно с NetworkClient) вече е унищожен, а ConnectingGameStateLayer пази GameContext&. Днес OnDetach е празен, но първият Disconnect при изход ще е use-after-free. ResourceManager::Clear също се изпълнява преди слоевете.

**Поправка:** Слоевете да се изчистват изрично в края на Run() или чрез protected Application::ClearLayers(), извикан от ~GameApplication преди членовете. Друг вариант е GameContext да живее в Application.

### M18. Application консумира WindowClose/WindowResize и слоевете никога не получават събития

**Модул:** engine · **Къде:** [engine/source/Engine/Core/Application/Application.cpp:85](engine/source/Engine/Core/Application/Application.cpp:85)
**Също:** [engine/source/Engine/Core/Application/Application.cpp:80](engine/source/Engine/Core/Application/Application.cpp:80), [engine/source/Engine/Layers/LayerStack.cpp:36](engine/source/Engine/Layers/LayerStack.cpp:36)

OnWindowClose и OnWindowResize връщат true, Dispatch записва това в bIsHandled, а LayerStack::OnEvent спира веднага. Това са единствените типове събития, така че ILayer::OnEvent на практика е мъртъв код и слой не може да реагира на resize или close.

**Поправка:** Събитието първо да се подава на LayerStack, или OnWindowResize/OnWindowClose да връщат false.

### M19. Draw обхожда слоевете отгоре надолу: overlay/HUD се рисува под играта

**Модул:** engine · **Къде:** [engine/source/Engine/Layers/LayerStack.cpp:57](engine/source/Engine/Layers/LayerStack.cpp:57)

Renderer2D рисува в реда на Submit, без depth test. LayerStack::Draw тръгва от последния слой, затова HUD, добавен последен, се submit-ва първи и играта го покрива. Днес има един слой, затова грешката още не се вижда.

**Поправка:** Draw (и OnUpdate) да обхождат от 0 до size()-1, а в обратен ред да остане само OnEvent.

### M20. Blending не е включен никъде: прозрачността на спрайтовете се губи

**Модул:** engine · **Къде:** [engine/source/Engine/Graphics/Renderer2D/Renderer2D.cpp:42](engine/source/Engine/Graphics/Renderer2D/Renderer2D.cpp:42)
**Също:** [assets/shaders/FragmentShader.glsl:10](assets/shaders/FragmentShader.glsl:10)

Няма glEnable(GL_BLEND)/glBlendFunc. Player.png е RGBA и около 82% от пикселите му са с alpha=0, но се рисуват като непрозрачно черно. Ще има черен квадрат около играча, щом ExampleBaseGameLayer се включи.

**Поправка:** Веднъж след инициализацията на glad: `glEnable(GL_BLEND); glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);`.

### M21. Material::Bind дереферира m_pTexture без проверка

**Модул:** engine · **Къде:** [engine/source/Engine/GameObjects/Material.cpp:41](engine/source/Engine/GameObjects/Material.cpp:41)
**Също:** [engine/source/Engine/GameObjects/Material.h:31](engine/source/Engine/GameObjects/Material.h:31)

Проверява се само шейдърът, а текстурата по подразбиране е nullptr. Материал, създаден директно без SetTexture (например само с цвят), води до access violation в Renderer2D::Draw. Днес LoadMaterial винаги подава текстура, затова проблемът е латентен.

**Поправка:** `if (m_pTexture) m_pTexture->Bind();` или бяла текстура по подразбиране, или текстурата да е параметър на конструктора.

### M22. constexpr inline GetWidth/GetHeight/GetSize са дефинирани само в .cpp

**Модул:** engine · **Къде:** [engine/source/Engine/Graphics/OpenGL/Texture2D.h:20](engine/source/Engine/Graphics/OpenGL/Texture2D.h:20)
**Също:** [engine/source/Engine/Graphics/OpenGL/Texture2D.cpp:46](engine/source/Engine/Graphics/OpenGL/Texture2D.cpp:46)

Inline функция трябва да е дефинирана във всеки TU, който я ползва. При първото извикване извън Texture2D.cpp (например за размер на спрайт) ще има LNK2019 или грешка в constexpr контекст. Днес никой не ги вика.

**Поправка:** Дефинициите да се преместят в хедъра или да се махне `constexpr inline`.

### M23. Renderer2D записва per-draw uniform-и в споделения Material от ResourceManager

**Модул:** engine · **Къде:** [engine/source/Engine/Graphics/Renderer2D/Renderer2D.cpp:38](engine/source/Engine/Graphics/Renderer2D/Renderer2D.cpp:38)
**Също:** [engine/source/Engine/GameObjects/Material.cpp:44](engine/source/Engine/GameObjects/Material.cpp:44)

modelMatrix и projectionMatrix се записват в m_oMatrixUniformsMap на материала, който е общ за всички обекти с това име. Картата се качва цялата при всеки Bind и никога не се чисти. Работи само защото set и Bind са един след друг. Всеки uniform, зададен за един обект, изтича към всички останали.

**Поправка:** Per-draw uniform-ите да се подават директно на шейдъра след Bind, а Material да държи само постоянни параметри. Друг вариант е MaterialInstance за всеки обект.

### M24. VertexBufferLayout зависи от скрито GL състояние, а индексите на атрибутите се броят за всеки буфер

**Модул:** engine · **Къде:** [engine/source/Engine/Graphics/OpenGL/VertexBuffer.cpp:83](engine/source/Engine/Graphics/OpenGL/VertexBuffer.cpp:83)
**Също:** [engine/source/Engine/Graphics/OpenGL/VertexBuffer.cpp:24](engine/source/Engine/Graphics/OpenGL/VertexBuffer.cpp:24), [engine/source/Engine/Graphics/OpenGL/VertexArray.cpp:36](engine/source/Engine/Graphics/OpenGL/VertexArray.cpp:36)

AddLayout веднага вика glVertexAttribPointer върху текущо вързаните VAO и VBO, без да ги проверява. m_nBufferLayoutCounter започва от 0 за всеки VertexBuffer, затова втори буфер в същото VAO презаписва атрибути 0 и 1. VertexBufferLayout наследява OpenGLObject, а не е GL обект.

**Поправка:** Layout логиката да се премести във VertexArray::AddVertexBuffer (Bind на VAO и буфера, брояч на ниво VAO). VertexBufferLayout да е обикновена структура с описание.


## Ниско (L)

| # | Модул | Къде | Проблем | Поправка |
|---|---|---|---|---|
| L1 | networking/client | [networking/source/Networking/NetworkEndpoint.h:107](networking/source/Networking/NetworkEndpoint.h:107) | **Клиентът приема пакети от произволен източник** — Клиентският UDP сокет не е свързан с connect(), а ReceivePackets не сравнява подателя с адреса на сървъра. Accept се връща на всеки подател. Щом H2 бъде поправен, фалшив ConnectionAccepted от мрежата ще мине. Филтърът по адрес е само частична защита, защото адресът също се подправя. | Пакети с източник, различен от m_oSocket->GetAddress(), да се отхвърлят преди Accept, или connect() на UDP сокета. По-късно: токен в ConnectionAccepted (виж L17). |
| L2 | networking | [networking/source/Networking/NetworkEndpoint.h:102](networking/source/Networking/NetworkEndpoint.h:102) | **Неограничен цикъл на приемане и неограничени опашки** — `while (true)` чете, докато сокетът не се изпразни, без лимит на кадър. m_oReceivedPacketsQueue и опашката на ServerActionManager нямат таван, а за всеки reliable пакет синхронно се праща Accept. Поток от валидни 10-байтови пакети задържа сървъра в ReceivePackets и Simulate не се изпълнява. | Лимит на брой datagram-и на кадър (например 256) и максимален размер на опашките. |
| L3 | networking | [networking/source/Networking/NetworkEndpoint.h:59](networking/source/Networking/NetworkEndpoint.h:59) | **SendPacket променя RequestId на пакета на извикващия; типовете на request id не са съгласувани** — ID се записва в подадения Packet само ако е 0, затова повторно изпратен обект към същия адрес отива със старото ID и се отхвърля като дубликат. m_nnNextRequestId и PendingPacketKey са __int64, а в хедъра и пакетите е uint32_t (стесняване C4244). Проверката `<= 0` за unsigned всъщност е `== 0`. | `using RequestId = uint32_t;` навсякъде. ID-то да се присвоява винаги наново (или да се пише само в сериализирания буфер, а пакетът да е const&). Превъртането да се обработва изрично. |
| L4 | networking | [networking/source/Networking/Socket/Base/BaseSocket.cpp:42](networking/source/Networking/Socket/Base/BaseSocket.cpp:42) | **BaseSocket::Open: изтичане на сокет при неуспешен ioctlsocket и при повторен Open** — При грешка от FIONBIO се прави continue без closesocket. Ако това е последният addrinfo, Open връща true с блокиращ сокет и празен адрес, и recvfrom ще блокира цикъла. Повторен Open() презаписва m_oSocket. Сравнението `== SOCKET_ERROR` на ред 52 е излишно, а грешките от getaddrinfo не се логват. | `closesocket(m_oSocket); m_oSocket = INVALID_SOCKET; continue;`, Close() в началото на Open, махане на сравнението със SOCKET_ERROR и логване на кода от getaddrinfo. |
| L5 | networking | [networking/source/Networking/PendingPacketsQueueManager/PendingPacketsQueueManager.cpp:49](networking/source/Networking/PendingPacketsQueueManager/PendingPacketsQueueManager.cpp:49) | **Unlimited всъщност е ограничена политика, а Limited изхвърля пакета без да изчака последния ACK** — При Unlimited timeout-ът расте с 2 s до 30 и после пакетът изчезва без лог, след около 255 s. При Limited проверката на лимита (ред 37) е преди проверката на времето, затова пакетът се трие в кадъра след третия опит, без да се изчака Accept-ът, и се логва фалшиво „dropped“. | Политиката да се преименува (Extended) или да е наистина неограничена с таван на backoff-а. Лимитът да се проверява след изтичане на timeout-а. Всяко изхвърляне да се логва и да се съобщава (виж M4). |
| L6 | networking | [networking/source/Networking/Version/ProtocolVersion.h:14](networking/source/Networking/Version/ProtocolVersion.h:14) | **Версия на протокола, magic и checksum липсват в обмена** — ProtocolVersion само се логва. Хедърът (10 байта) няма magic или версия, ConnectToServerPacket няма payload, а ServerActionManager подава на действието само адреса. Клиент и сървър с различен формат ще се свържат без грешка, а случаен трафик се парсва като пакети. | Magic (uint32) и MAJOR в хедъра, пълна версия в ConnectToServerPacket, проверка на сървъра и ConnectionRejected при несъвпадение. |
| L7 | networking | [networking/source/Networking/Packets/Impementations/AcceptPacket.cpp:31](networking/source/Networking/Packets/Impementations/AcceptPacket.cpp:31) | **AcceptPacket::Deserialize пренебрегва ReadInteger, а GetPacketSize не брои payload-а** — Отрязан Accept (само хедър) се приема с nAcceptedPacketRequestId = 0. GetPacketSize връща 10 байта, а Serialize пише 14. ConnectionAcceptedPacket прави и двете неща правилно. | `if (!oReader.ReadInteger(nAcceptedPacketRequestId)) return false;` и `return BASE::GetPacketSize() + sizeof(uint32_t);`. |
| L8 | networking | [networking/source/Networking/Serialization/PacketWriter.cpp:25](networking/source/Networking/Serialization/PacketWriter.cpp:25) | **Резултатът от Serialize се губи; празен буфер се ползва като знак за грешка** — Write(const ISerializable&) е void и изхвърля bool-а, Packet::Serialize винаги връща true, а SendPacket не проверява Serialize. За грешка се приема `GetBufferData() == nullptr`, което стандартът не гарантира за празен vector. Днес никой Serialize не връща false. | Write да връща bool, а Packet::Serialize и SendPacket да проверяват резултата. Вместо указателя да се проверява GetBufferSize() == 0. Да се махне `const` от връщания size_t. |
| L9 | networking | [networking/source/Networking/Packets/PacketFactory.h:30](networking/source/Networking/Packets/PacketFactory.h:30) | **Не се проверява дали целият payload е изчетен** — След успешен Deserialize останалите байтове не се проверяват, а nPacketSize не се сравнява с GetPacketSize(). Пакет с излишни байтове се приема мълчаливо. Няма риск за паметта, но се губи диагностиката при разминаване на формата. | PacketReader::GetRemaining()/IsFullyConsumed() и отхвърляне (или поне предупреждение) при остатък. |
| L10 | networking | [networking/source/Networking/Packets/PacketHeader.cpp:56](networking/source/Networking/Packets/PacketHeader.cpp:56) | **GetPacketSize смята със sizeof(enum), а по мрежата се пише uint16_t** — Двете съвпадат само докато базовият тип на трите enum-а е uint16_t. При смяна на uint8_t ValidatePacketHeader ще пропуска непълни хедъри. | `sizeof(uint32_t) + 3 * sizeof(uint16_t)` или static_assert(sizeof(PacketTypes) == sizeof(uint16_t)) за трите enum-а. |
| L11 | networking | [networking/source/Networking/Serialization/PacketWriter.h:18](networking/source/Networking/Serialization/PacketWriter.h:18) | **Write(uint32_t)/Write(uint16_t) са overload-и, а reader-ът ползва ReadInteger/ReadShort** — При int, size_t или bool извикването е двусмислено. Типът по жицата не се вижда от името, затова разминаване writer/reader (cast към uint16_t, а отсреща ReadInteger) не се хваща от компилатора. | Симетрични имена WriteUInt32/ReadUInt32 и WriteUInt16/ReadUInt16, или шаблон Write<T>/Read<T> със static_assert. |
| L12 | networking | [networking/source/Networking/Socket/SocketAddress.cpp:7](networking/source/Networking/Socket/SocketAddress.cpp:7) | **SocketAddress пази sockaddr (16 байта), а размерът идва от ai_addrlen** — При IPv6 адресът ще се отреже, а sendto/bind ще четат 12 байта извън обекта. operator==, GetIpAddress и GetUniqueId предполагат sockaddr_in. Днес AF_INET е твърдо зададен, затова е латентно. | sockaddr_storage + memcpy на min(ai_addrlen, sizeof) или ASSERT/проверка за AF_INET, докато IPv6 не се поддържа. |
| L13 | networking | [networking/source/Networking/NetworkEndpoint.h:42](networking/source/Networking/NetworkEndpoint.h:42) | **Повторен Start() вика WSACleanup, докато сокетът е жив; WinsockContext::Initialize не е идемпотентен** — m_oWinsockContext се презаписва безусловно и старият контекст вика WSACleanup преди сокета. Двойно Initialize дава два WSAStartup срещу един WSACleanup. Днес Start се вика само веднъж на нов обект. | Guard в Start (или първо нулиране на m_oSocket) и early-return в Initialize при m_bIsInitialized. |
| L14 | networking | [networking/source/Networking/PendingPacketsQueueManager/PendingPacketsQueueManager.h:27](networking/source/Networking/PendingPacketsQueueManager/PendingPacketsQueueManager.h:27) | **GetPacketsToRetry връща референция към вътрешен буфер; Submit е IN, а мутира аргумента** — Референцията се инвалидира при следващото извикване (clear()). Submit приема неконстантна референция и записва oLastSentTimeStamp, така че маркерът IN подвежда. | Връщане по стойност или OUT параметър; Submit(const PendingPacket&) или по стойност. |
| L15 | server/gameShared | [server/source/Sessions/Session.h:17](server/source/Sessions/Session.h:17) | **SessionId е int в сървъра и uint32_t в пакета и Player** — Session и SessionManager ползват int (и std::optional<int>), а ConnectionAcceptedPacket и gameShared::Player ползват uint32_t. В ConnectToServerAction има неявни signed/unsigned преобразувания. В Session.cpp параметърът се казва nPlayerId, а в декларацията nSessionId. | Общ `using SessionId = uint32_t;` в gameShared/networking, ползван навсякъде. |
| L16 | server | [server/source/Sessions/SessionManager.h:23](server/source/Sessions/SessionManager.h:23) | **unordered_map<int, Session> с непълен тип; GetSession хвърля out_of_range** — Session е само forward-декларирана, а стандартът позволява непълен тип само за vector/list/forward_list. С MSVC STL работи случайно. GetSession ползва .at() и при непознато id от мрежата ще хвърли необработено изключение. Днес никой не я вика. | #include "Session.h" или Scope<Session> в картата. GetSession да връща const Session* или optional, или да се махне, докато не потрябва. |
| L17 | server | [server/source/Sessions/SessionManager.cpp:27](server/source/Sessions/SessionManager.cpp:27) | **Предсказуеми последователни SessionId и идентификация само по адрес** — ID-тата са 1, 2, 3..., а сесията е вързана само с IP:port, без тайна. Щом се добавят gameplay пакети, подправен UDP адрес ще позволява действия от името на друг играч. | Случаен 64-битов токен в ConnectionAccepted, изискван във всеки следващ пакет заедно с адреса. |
| L18 | common/server | [common/source/Common/Logger/Logger.h:25](common/source/Common/Logger/Logger.h:25) | **LOG_* дереферират празен логер преди Logger::Init; на сървъра Init е скрит в NetworkManager::Start** — s_oLogger е празен до Init, а макросите (и ASSERT) викат ->info без проверка. На сървъра Init се вика в NetworkManager::Start, след конструирането на NetworkManager и ServerContext. Всеки бъдещ лог в конструктор ще е null deref. Днес нищо не логва преди Init. | Logger::Init първо в main() на всеки изпълним файл и махане от мрежовия слой. По желание fallback към spdlog::default_logger() в GetLogger. |
| L19 | server | [server/source/Server.cpp:41](server/source/Server.cpp:41) | **Главният цикъл наваксва пропуснатите тикове без clamp и не може да спре контролирано** — След пауза (breakpoint) Update/Simulate се изпълняват серийно без sleep, докато времето се изравни. m_bIsRunning никога не става false: няма Stop и обработка на Ctrl+C, а деструкторите не се изпълняват. | При изоставане с повече от N стъпки nextTick = currentTime + стъпка. Stop() и SetConsoleCtrlHandler, които свалят m_bIsRunning. |
| L20 | server/client | [server/source/main.cpp:9](server/source/main.cpp:9) | **Кодовете за грешка се губят: Run е void, main връща 0, ProcessActions винаги true** — При неуспешен Start/Initialize процесът завършва с код 0. Server::ProcessActions изхвърля резултата от Execute и връща true без условие, а Simulate не го проверява. | Run да връща bool/int, а main да връща EXIT_FAILURE. ProcessActions да е void или да логва неуспеха. Ненужният <iostream> в server/main.cpp да се махне. |
| L21 | server | [server/source/Server.h:25](server/source/Server.h:25) | **ServerActionManager е глобален singleton, до който мрежовият слой стига директно** — NetworkManager::ProcessPacket вика ServerActionManager::GetInstance(), а опашката и PacketFactory надживяват Server. Зависимостта е скрита и прави невъзможни два сървъра в процес или изолирани тестове. | ServerActionManager да е член на Server и да се подава на NetworkManager чрез референция или callback. |
| L22 | server/client | [server/source/Server.cpp:19](server/source/Server.cpp:19) | **Твърдо зададен адрес 127.0.0.1:3000 и в сървъра, и в клиента** — Сървърът се bind-ва само на loopback, а клиентът се свързва само с localhost. Няма конфигурация или argv, така че LAN тест изисква прекомпилиране на двете страни. Стойностите са дублирани. | Общи константи в NetworkingConfig плюс конфигурация/argv; сървърът по подразбиране на 0.0.0.0. |
| L23 | engine | [engine/source/Engine/Layers/LayerStack.cpp:17](engine/source/Engine/Layers/LayerStack.cpp:17) | **PushLayer приема суров ILayer* с неясна собственост** — При неуспешен OnAttach слоят не се добавя и не се изтрива, а GameApplication пренебрегва резултата, така че паметта изтича и играта тръгва с празен екран. Няма проверка за nullptr. Clear() прави delete на всеки указател, затова слой, който не е създаден с new, води до UB. | PushLayer(common::Scope<ILayer>) и std::vector<Scope<ILayer>>; GameApplication да проверява резултата. |
| L24 | engine | [engine/source/Engine/EventSystem/EventBus.cpp:42](engine/source/Engine/EventSystem/EventBus.cpp:42) | **EventBus пази сурови слушатели без автоматично отписване и итерира живата карта** — ~IEventListener не се отписва. Register/UnRegister от OnEvent по време на Submit инвалидира итератора (UB). Днес единственият слушател е Application и той се отписва коректно. | ~IEventListener да вика UnRegister(this), а Submit да итерира копие или да отлага промените. |
| L25 | engine | [engine/source/Engine/EventSystem/EventDispatcher.h:32](engine/source/Engine/EventSystem/EventDispatcher.h:32) | **Dispatch презаписва bIsHandled и винаги връща true; макросите имат ';' и относителен namespace** — `bIsHandled = callback(...)` може да нулира вече обработено събитие, а върнатото true е безсмислено. static_assert-ът дублира концепта. SUBMIT/REGISTER/UNREGISTER завършват с ';' (чупят if/else) и ползват `events::` без `::engine::`. | `bIsHandled \|= ...`, връщане дали типът е съвпаднал, премахване на static_assert. Макросите без ';' с `::engine::events::` или inline функции. |
| L26 | engine | [engine/source/Engine/Layers/BaseGameLayer.h:36](engine/source/Engine/Layers/BaseGameLayer.h:36) | **AddGameObject пази суров указател към референция и мълчаливо пропуска провал** — Локален обект или елемент на реалокиран контейнер ще остави висящ указател в m_oGameObjects. При неуспешен Initialize() обектът тихо не се добавя (void, TODO LOG). OnDetach не чисти списъка. | Собственост чрез Scope<GameObject> или изрично документиран непритежаващ API; връщане на bool и лог. |
| L27 | engine | [engine/source/Engine/Core/Application/GameTime.cpp:17](engine/source/Engine/Core/Application/GameTime.cpp:17) | **Огромна delta в първия кадър и след блокиране; няма glfwSwapInterval** — m_dLastFrame започва от 0 и dt не се ограничава, затова първият кадър и кадърът след влачене на прозореца получават секунди. VSync не се задава, така че поведението зависи от драйвера и може да натовари ядро до 100%. | m_dLastFrame = glfwGetTime() преди цикъла, clamp на dt (например 0.1 s) и glfwSwapInterval(1) след make current. |
| L28 | engine | [engine/source/Engine/Core/Application/Window.cpp:52](engine/source/Engine/Core/Application/Window.cpp:52) | **WindowResizeEvent се праща преди обновяване на viewport; NaN проекция при минимизиран прозорец** — Handler, който чете GraphicsContext по време на resize, вижда старите размери. При минимизиране viewport е 0x0 и glm::ortho дели на нула. Проекцията се смята в double на всеки кадър. | Първо glViewport + SetViewport, после SUBMIT_EVENT. При 0 ширина или височина рисуването да се пропуска, а проекцията да се смята във float само при промяна. |
| L29 | engine | [engine/source/Engine/Graphics/Renderer2D/Renderer2D.cpp:40](engine/source/Engine/Graphics/Renderer2D/Renderer2D.cpp:40) | **Неясен договор на Bind/UnBind: draw след неуспешен Bind, празен Shader::UnBind, твърдо зададени 6 върха** — Material::Bind е void и при липсващ шейдър glDrawArrays рисува със стария шейдър и текстура. Shader::UnBind е празен, а Material::UnBind не отвързва текстурата. Броят 6 върха разчита на геометрията на OpenGLQuad, чийто VertexArray е публичен, а триъгълниците са CW (изчезват при GL_CULL_FACE). | Bind да връща bool и при неуспех да се прави continue. glUseProgram(0) в UnBind. OpenGLQuad::Draw()/GetVertexCount(), private VAO и CCW върхове. |
| L30 | engine | [engine/source/Engine/Graphics/OpenGL/VertexArray.cpp:7](engine/source/Engine/Graphics/OpenGL/VertexArray.cpp:7) | **Йерархията на OpenGLObject подвежда: виртуални Generate/Destroy от ctor/dtor, липсващ override, Material не е GL обект** — Виртуалните методи се викат в конструктори и деструктори (статичен диспеч), а VertexArray, VertexBuffer, Texture2D и Shader не са final. Texture2D::Generate няма override. Material и VertexBufferLayout наследяват OpenGLObject без GL handle, само за да влязат в ResourceManager. | Класовете да са final или да викат невиртуални private помощни функции. `void Generate() override;`. Отделен IResource за ResourceManager. |
| L31 | engine | [engine/source/Engine/Core/Application/Window.h:33](engine/source/Engine/Core/Application/Window.h:33) | **Window може да се копира, а притежава GLFWwindow* и вика glfwTerminate; GetNativeWindow връща const** — Копие ще унищожи прозореца и ще терминира GLFW два пъти, а user pointer-ът е адресно зависим. Животът на цялата GLFW библиотека е вързан с един прозорец. `const GLFWwindow*` е неизползваем за GLFW API без const_cast. | Наследяване на common::NonCopyableObject, връщане на GLFWwindow*, glfwInit/glfwTerminate в обект с живот на приложението. |
| L32 | engine | [engine/source/Engine/FileSystem/FileSystem.cpp:14](engine/source/Engine/FileSystem/FileSystem.cpp:14) | **tellg() == -1 става SIZE_MAX; read не се проверява** — При неуспешен tellg resize(SIZE_MAX) хвърля необработено изключение. Частично четене връща нули, а празен файл и грешка дават еднакъв резултат. Връща се `const std::string`, което пречи на move. | Проверка tellg() < 0 и gcount(); връщане на std::optional<std::string> без const. |
| L33 | engine | [engine/source/Engine/GameObjects/Transform.cpp:16](engine/source/Engine/GameObjects/Transform.cpp:16) | **GetModelMatrix игнорира oRotation** — Публичното поле oRotation тихо не прави нищо: матрицата е само translate * scale. Pivot-ът на quad-а е в долния ляв ъгъл. | glm::rotate между translate и scale и центриран quad (-0.5..0.5) или компенсираща транслация. |
| L34 | engine | [engine/source/Engine/Graphics/OpenGL/Shader.h:38](engine/source/Engine/Graphics/OpenGL/Shader.h:38) | **Кешът за uniform location е GLuint, а location е GLint; липсващ uniform не се логва** — -1 се пази като 0xFFFFFFFF и се връща обратно. Грешно име на uniform минава мълчаливо. Има двойно търсене contains + operator[]. | unordered_map<std::string, GLint>, еднократно find() и LOG_WARN при -1 (веднъж за име). |
| L35 | engine | [engine/source/Engine/Graphics/OpenGL/OpenGLContext.cpp:51](engine/source/Engine/Graphics/OpenGL/OpenGLContext.cpp:51) | **Несъгласувани версии на OpenGL: hint 4.4, проверка >= 4.3, шейдъри 330** — Hint-ът иска 4.4 core, проверката „Version4“ е за 4.3, а шейдърите са #version 330. На GPU с 4.3 прозорецът изобщо не се създава, макар че всичко би работило. Проверката винаги минава и е мъртва. | Една минимална версия в константи за hint-а и проверката; функцията да се преименува на CheckIfMinimumOpenGLVersionIsSupported. |
| L36 | engine | [engine/source/Engine/Graphics/OpenGL/VertexBuffer.cpp:24](engine/source/Engine/Graphics/OpenGL/VertexBuffer.cpp:24) | **size_t stride към GLsizei, ред на init листа и параметри; Pack приема неконстантна референция** — Има стесняване (C4267). Init листът е в различен ред от декларацията, а редът на параметрите на AddLayout и на конструктора се различава. Pack(std::vector<T>&) не приема const vector или временен обект. | static_cast<GLsizei>, подреждане по декларацията и уеднаквени параметри. `Pack(std::span<const T>, GLenum)`. |
| L37 | assets | [assets/shaders/VertexShader.glsl:13](assets/shaders/VertexShader.glsl:13) | **Позицията на върха е с z = 1.0, точно на near равнината** — С ortho(-1..1) z_ndc = -1, без никакъв запас. Ненулево oPosition.z, oScale.z > 1 или смяна на near/far правят спрайтовете невидими без сигнал. Обвиването vec4(texture(...)) във fragment шейдъра е излишно. | `vec4(oPosition, 0.0, 1.0)`. |
| L38 | build | [premake5.lua:41](premake5.lua:41) | **externalincludedirs/externalwarnings попадат в проекта GLFW под filter Dist и нямат ефект** — Блокът е след include "vendor/GLFW" и наследява неговия scope и филтър. Затова spdlog, glm, glad и stb се подават като обикновени /I и предупрежденията им излизат при /W4 във всеки TU. glad.c и stb_image (включен като .cpp в ResourceManager.cpp) се компилират с /W4. server/premake5.lua ползва твърди пътища вместо IncludeDirectories[...]. | Блокът да се премести преди първия filter/include (или да има filter {} преди него), а чуждите пътища да се подават чрез externalincludedirs във всеки модул. glad и stb в отделни vendor проекти. |
| L39 | build | [premake5.lua:13](premake5.lua:13) | **В Release няма NDEBUG и символи; DEBUG се дефинира повторно в Sandbox** — assert() в glm, stb и fmt остава активен в Release, а PDB не е гарантиран. Sandbox дефинира DEBUG втори път. | `filter "configurations:Release" defines { "NDEBUG" } symbols "On"` на ниво workspace; да се махне sandbox/premake5.lua:33. |
| L40 | build | [premake5.lua:4](premake5.lua:4) | **startproject "Client" сочи към несъществуващ проект** — Клиентът е `project "Sandbox"`, затова VS не получава стартов проект и F5 не пуска играта. | `startproject "Sandbox"` или проектът да се преименува на Client. |
| L41 | build | [engine/premake5.lua:16](engine/premake5.lua:16) | **links и includedirs са в filter "system:windows"; празни и мъртви linux филтри** — Engine остава без include пътища за друга система. В common има празен windows филтър, а в networking и gameShared има linux филтри (links Common се дублира) за неподдържана платформа. GameShared добавя GLM, без да го ползва. | includedirs и links извън филтъра (само opengl32 под windows), премахване на празните/linux филтрите и на GLM от gameShared. |
| L42 | build | [sandbox/premake5.lua:17](sandbox/premake5.lua:17) | **Клиентът не линква и не включва GameShared** — Сървърът ползва gameShared::Player, а клиентът няма достъп до него. Общият модел не е общ и протоколът лесно ще се разминава. | "GameShared" в links и IncludeDirectories["GameShared"] в includedirs. |
| L43 | build | [dependencies.lua:4](dependencies.lua:4) | **Include пътят на GLM сочи вътрешната папка vendor/glm/glm** — Кодът пише `"glm.hpp"`/`<gtc/...>` вместо `<glm/...>`, а файлове с общи имена (common.hpp, matrix.hpp) влизат в include пътя. | `%{wks.location}/vendor/glm` като externalincludedirs и `#include <glm/glm.hpp>`. |
| L44 | build | [dependencies.lua:6](dependencies.lua:6) | **Пътищата се различават по главни/малки букви от реалните папки** — Common/Engine/Networking/GameShared/Glad/GLAD срещу common/engine/networking/gameShared/glad. Работи само защото NTFS не различава регистъра по подразбиране. | Регистърът да съвпада точно с имената на папките. |
| L45 | common | [common/source/Common/Assert.h:6](common/source/Common/Assert.h:6) | **ASSERT е гол if без do { } while (0)** — `if (a) ASSERT(b); else ...` не се компилира в Debug, а в Release се компилира. Release вариантът оставя неизползвани локални променливи (C4189). | `do { if (!(x)) { ... } } while (0)` и в Release `((void)sizeof(x))`. |
| L46 | common | [common/source/Common/NonCopyableObject.h:11](common/source/Common/NonCopyableObject.h:11) | **Публичен невиртуален деструктор в mixin база** — Изтриване на наследник през NonCopyableObject* е UB. Днес никъде не се прави, така че е само защита за в бъдеще. | `protected: ~NonCopyableObject() = default;`. |
| L47 | common | [common/source/Common/Common.h:16](common/source/Common/Common.h:16) | **Глобален макрос BASE с общо име** — `#define BASE __super` заменя всеки идентификатор BASE (enum стойност, константа) във всеки файл, който включва Common.h, включително в чужди хедъри. | Префиксирано име (SM_BASE) или `using Base = Parent;` в класа. |
| L48 | common/gameShared | [common/source/Common/Common.h:6](common/source/Common/Common.h:6) | **Common.h влачи spdlog във всеки TU; Player.h го включва само за uint32_t** — Без PCH всеки файл с Scope/Reference парсва spdlog/fmt. Player.h включва Common.h вместо <cstdint>, а празните ctor/dtor в Player.cpp правят типа нетривиален. constexpr на CreateReference е подвеждащ. | Common.h да се раздели (Memory.h, Log.h), в Player.h да се ползва <cstdint>, ctor/dtor = default или премахнати, да се махне constexpr от CreateReference. |
| L49 | all | [networking/source/Networking/Packets/PacketTypes.h:13](networking/source/Networking/Packets/PacketTypes.h:13) | **Хедъри, които се компилират само заради транзитивни include-и** — std::string/uint16_t в PacketTypes.h, PacketRetryPolicy.h и PacketSendStrategy.h, <string> в EventTypes.h, <concepts> в EventDispatcher.h, <array> в InputManager.h, <unordered_map> в ReceivedPacketsQueueManager.h, <cstring> в PacketReader.cpp, <algorithm> в Server.cpp, <vector> в ServerWorld.h, <cstddef> в NetworkingConfig.h. PBYTE и FALSE идват от windows.h през spdlog, а GLFW_KEY_* през Shader.h. | Всеки хедър да включва това, което ползва. GL/стандартни типове вместо PBYTE/FALSE. KeyCode enum в InputManager. |
| L50 | all | [engine/source/Engine/InputManager/InputManager.cpp:2](engine/source/Engine/InputManager/InputManager.cpp:2) | **Излишни include-и, които свързват модулите** — Window.h в InputManager.cpp, Application.h в Renderer2D.cpp и ResourceManager.cpp, GLFW в Shader.h, Shader.h в Renderer2D.h, Packet.h в NetworkClient.h, OpenGLQuad.h в ExampleBaseGameLayer.cpp, ExampleBaseGameLayer.h в GameApplication.cpp. | Да се махнат и да се ползват forward declarations. |
| L51 | all | [networking/source/Networking/NetworkEndpoint.h:123](networking/source/Networking/NetworkEndpoint.h:123) | **Подвеждащи, празни или наводняващи логове** — Логът за повреден пакет винаги казва „Not implemented packet type“ (хедърът още не е десериализиран). ProcessPendingPackets логва „sent for retry“ и при неуспех. PacketReader логва LOG_ERROR(""). Shader логва времето като WARN. Всеки непознат тип пакет дава ERROR, а „Successfully connected“ се пише на всеки кадър. Много места са само //TODO LOG. | Логване на размер и подател; continue при неуспешно изпращане; смислен текст; LOG_INFO/TRACE; rate limit или debug ниво за непознати типове; лог само при прехода към Connected. |
| L52 | networking | [networking/source/Networking/Serialization/PacketReader.h:29](networking/source/Networking/Serialization/PacketReader.h:29) | **Излишни копия и алокации на всеки приет пакет** — PacketReader копира целия вектор (два пъти за пакет: ReceivePackets и PacketFactory). push_back(oReceivedPacket) е без std::move, а буферът за приемане се алокира наново за всеки datagram. | std::span<const uint8_t> в PacketReader (explicit ctor), push_back(std::move(...)) и член-буфер за приемане. |
| L53 | common | [common/source/Common/Timer.h:15](common/source/Common/Timer.h:15) | **Timer: методите не са const, float губи точност, празни ctor/dtor** — Elapsed() и ElapsedMilliseconds() не са const. float ms след около 4.6 часа има стъпка над 1 ms. Ползва се steady_clock директно вместо common::Clock. | const [[nodiscard]], double или Clock::duration, премахване на ctor/dtor. |
| L54 | common | [common/source/Common/Logger/Logger.cpp:7](common/source/Common/Logger/Logger.cpp:7) | **Шаблонът на лога няма ниво (%l); мъртъв код за файлов sink** — При пренасочване към файл нивото се губи, защото се вижда само чрез цвят. Включен е basic_file_sink без употреба, а закоментираният ред 20 би излязъл извън вектора. | `"%^[%T] [%l] %n: %v%$"` и премахване или конфигуриране на file sink. |
| L55 | networking | [networking/source/Networking/NetworkingConfig.h:7](networking/source/Networking/NetworkingConfig.h:7) | **Подвеждащи имена в конфигурацията и излишни конструктори в пакетите** — n_MAX_PACKET_RETRY_TIMEOUT_IN_SECONDS всъщност е началният timeout. n_MAX_PLAYER_SESSIONS_SUPPORTED е сървърна настройка в мрежовата библиотека. PendingPacket задава началния timeout в тялото на конструктора. ReceivedPacket има празен ctor, а nPacketSize никога не се чете. | n_INITIAL_PACKET_RETRY_TIMEOUT_IN_SECONDS, default member initializers, преместване на лимита в server/gameShared, премахване на мъртвото поле. |
| L56 | all | [engine/source/Engine/ResourceManager/ResourceManager.h:52](engine/source/Engine/ResourceManager/ResourceManager.h:52) | **Декларации без дефиниция: при първа употреба ще има грешка при линкване** — static std::mutex m_oMutex не е дефиниран и подсказва нишкова безопасност, която я няма. ServerSocket::Bind не е дефиниран. ReceivedPacketsQueueManager има private ctor без фабрика и недефиниран Submit. | Да се премахнат или довършат (inline static, дефиниции); `#include <map>` с ъглови скоби. |
| L57 | all | [server/source/Actions/Base/ActionCategory.h:3](server/source/Actions/Base/ActionCategory.h:3) | **Мъртъв код** — Празен ActionCatergory в server и sandbox, неизползван ServerActionCategory, ExampleBaseGameLayer (и PlayerGameObject) не се добавят в стека, pGameWorld/GameWorld са празни, GetAspectRatio не се вика, празните Generate/Destroy, празен ServerWorld.cpp. | Да се премахнат или да се включат реално. |
| L58 | all | [networking/source/Networking/NetworkEndpoint.h:5](networking/source/Networking/NetworkEndpoint.h:5) | **Правописни грешки в идентификатори, файлове и папки** — RevievedPacketsHistory/RecievedPacketsHistory/m_RecievedPacketsHistory (без m_o), Packets/Impementations, oRecievedPacket, ConnectionAccptedAction/pConnectionAccptedPacket (и неexplicit ctor), ClientActionmanager.cpp, m_oInputManagger, oShaderProgam, nUnifromLocation, oClintAddress, nPlayerId, текстове „alrady“/„occured“. | Последователно преименуване на файлове, папки, класове и include пътища в networking, sandbox и server в една промяна; explicit на ConnectionAcceptedAction(uint32_t). |
| L59 | networking/engine | [networking/source/Networking/PendingPacketsQueueManager/PendingPacketsQueueManager.cpp:25](networking/source/Networking/PendingPacketsQueueManager/PendingPacketsQueueManager.cpp:25) | **Дублирани const квалификатори** — `IN const const PendingPacketKey&` и `const PBYTE const` са формално ill-formed (C4114). При /WX или clang-cl билдът пада. `const PBYTE` не прави данните const. | Един const; `stbi_uc* const`. |
| L60 | all | [engine/source/Engine/Core/Application/Window.h:19](engine/source/Engine/Core/Application/Window.h:19) | **Козметика: ред на инициализация, излишни ';', двойна '/', грешна документация** — Init листът на WindowProperties не следва реда на декларацията. Има ';' след затваряне на namespace (Window.h:51, FileSystem.h:15, Logger.h:22), `<Common//Common.h>` и `<returns>double</returns>` над void Calculate(). | Подреждане по декларацията, махане на излишните символи, поправка на документацията. |
| L61 | networking | [networking/source/Networking/Packets/PacketFactory.h:25](networking/source/Networking/Packets/PacketFactory.h:25) | **Копирано съобщение в static_assert и излишна forward декларация** — Съобщението е „TEvent must publicly inherit from Event“, а проверката е за Packet. `class Packet;` е излишна, защото Packet.h е включен. | "TPacket must publicly inherit from Packet" и махане на ред 10. |
| L62 | client | [sandbox/source/Client/GameApplication/Actions/ClientActionManager/ClientActionmanager.cpp:35](sandbox/source/Client/GameApplication/Actions/ClientActionManager/ClientActionmanager.cpp:35) | **dynamic_cast без проверка за nullptr** — Резултатът се дереферира веднага. Днес е безопасно, но всяка промяна в PacketFactory го превръща в срив. | Проверка на указателя или static_cast след проверката на типа. |
| L63 | networking/client | [sandbox/source/Client/Network/NetworkClient.h:29](sandbox/source/Client/Network/NetworkClient.h:29) | **ProcessPacket е public в базата, а private в override-а** — Достъпът зависи от статичния тип на указателя. Методът се вика само от базата. | protected и в NetworkEndpoint, и в NetworkClient. |
| L64 | server | [server/source/ServerContext/ServerWorld.h:13](server/source/ServerContext/ServerWorld.h:13) | **ServerWorld: публичен m_oPlayers без капсулиране; непоследователни имена в ServerContext** — Действията мутират вектора директно, така че няма централно място за премахване на играч. ServerContext има публични членове без m_. | AddPlayer/RemovePlayer/FindPlayer и уеднаквени имена. |
| L65 | client | [sandbox/source/Client/GameApplication/GameStates/ConnectingGameState/ConnectingGameStateLayer.cpp:13](sandbox/source/Client/GameApplication/GameStates/ConnectingGameState/ConnectingGameStateLayer.cpp:13) | **Неизползвани параметри в празни методи (C4100)** — OnEvent, Submit, Execute и ProcessPacket не ползват параметрите си. При /WX билдът ще падне. | Без имена на параметрите или [[maybe_unused]]. |
| L66 | client | [sandbox/source/Client/GameApplication/GameStates/ExampleGameState/ExampleBaseGameLayer.cpp:22](sandbox/source/Client/GameApplication/GameStates/ExampleGameState/ExampleBaseGameLayer.cpp:22) | **Неявно double→float и магическа скорост** — GetDeltaTime() е double и се записва във float (C4244). Скоростта 10 px/s е твърдо зададено число. | `constexpr float fPlayerSpeed` и static_cast<float>(dt). |

## Силни страни

- Ясна модулна структура: common, networking, engine, gameShared, server и client са отделни проекти, а мрежовият слой е споделен шаблон NetworkEndpoint<TSocket> за клиента и сървъра.
- Вече има reliable слой над UDP: request id, Accept потвърждения, retry политики и история против дубликати. Основата е правилна, остават детайлите в M3, M10 и L5.
- PacketReader проверява границите при всяко четене (ReadInteger/ReadShort връщат false), а ValidatePacketHeader отсява къси datagram-и. Липсват само проверки на стойностите, не на паметта.
- enum class с фиксиран базов тип uint16_t за протоколните enum-и, затова кастовете от мрежови данни не са UB. PacketFactory и ServerActionManager връщат nullptr за непознати типове вместо да се сриват.
- Последователен house style и RAII навсякъде: обвивки Scope/Reference, NonCopyableObject, WinsockContext, OpenGL обекти с Generate/Destroy. VertexBuffer::Destroy е коректен образец за идемпотентно освобождаване.
- Сървърът е с фиксиран tick (60 Hz мрежа, 10 Hz симулация) и отделя приемането на пакети от изпълнението на действия чрез опашка с Action обекти, което е добра основа за детерминизъм.
- Event системата ползва C++20 concepts (std::derived_from) за типова безопасност на callback-ите, а ResourceManager централизира живота на GPU ресурсите.
