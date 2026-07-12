cmake_minimum_required(VERSION 3.16)
project(ConcertoBus VERSION 2.0.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_AUTOMOC ON)

set(CMAKE_MAP_IMPORTED_CONFIG_RELWITHDEBINFO "RelWithDebInfo;Release;")
set(CMAKE_MAP_IMPORTED_CONFIG_MINSIZEREL     "RelWithDebInfo;Release;")
set(CMAKE_MAP_IMPORTED_CONFIG_RELEASE        "RelWithDebInfo;Release;")
set(CMAKE_MAP_IMPORTED_CONFIG_DEBUG          "RelWithDebInfo;")

find_package(Qt6 REQUIRED COMPONENTS Core Network Qml Quick)

option(CONCERTO_BUS_WS   "Build WebSocket transport plugin (requires Qt6::WebSockets)" OFF)
option(CONCERTO_BUS_XMPP "Build XMPP gateway plugin (requires QXmpp)" OFF)

# ── Shared plugin output directory ────────────────────────────────────────────
set(PLUGIN_OUTPUT_DIR ${CMAKE_BINARY_DIR}/plugins)

# ── BusConfig library (QML config types + loader) ─────────────────────────────
qt_add_library(BusConfigLib STATIC
    bus/config/BusConfigTypes.h
    bus/config/BusConfigLoader.h
    bus/config/BusConfigLoader.cpp
    bus/config/LaunchSpecReader.h
)
target_include_directories(BusConfigLib PUBLIC bus/config bus)
target_link_libraries(BusConfigLib PUBLIC Qt6::Core Qt6::Qml)

# ── ProcessManager library ────────────────────────────────────────────────────
qt_add_library(BusProcessManager STATIC
    bus/ProcessManager.h
    bus/ProcessManager.cpp
    bus/IInProcessHost.h
)
target_include_directories(BusProcessManager PUBLIC bus)
target_link_libraries(BusProcessManager PUBLIC Qt6::Core BusConfigLib)

# ── StdioTransport (built-in, statically linked into daemon) ──────────────────
qt_add_library(BusStdioTransport STATIC
    bus/IBusTransport.h
    bus/IBusTransport.cpp
    transports/stdio/StdioTransport.h
    transports/stdio/StdioTransport.cpp
)
target_include_directories(BusStdioTransport PUBLIC transports/stdio bus)
target_link_libraries(BusStdioTransport PUBLIC Qt6::Core)

# ── TCP transport plugin (loaded at runtime via QPluginLoader) ────────────────
qt_add_plugin(TcpTransportPlugin MODULE
    CLASS_NAME TcpTransport
    bus/IBusTransport.h
    bus/IBusTransport.cpp
    transports/tcp/TcpTransport.h
    transports/tcp/TcpTransport.cpp
)
set_target_properties(TcpTransportPlugin PROPERTIES OUTPUT_NAME "TcpTransport")
target_include_directories(TcpTransportPlugin PRIVATE transports/tcp bus)
target_link_libraries(TcpTransportPlugin PRIVATE Qt6::Core Qt6::Network)
set_target_properties(TcpTransportPlugin PROPERTIES
    LIBRARY_OUTPUT_DIRECTORY ${PLUGIN_OUTPUT_DIR}
    RUNTIME_OUTPUT_DIRECTORY ${PLUGIN_OUTPUT_DIR}
)

# ── WebSocket transport plugin (optional) ─────────────────────────────────────
if(CONCERTO_BUS_WS)
    find_package(Qt6 REQUIRED COMPONENTS WebSockets)

    qt_add_plugin(WebSocketTransportPlugin MODULE
        CLASS_NAME WebSocketTransport
        bus/IBusTransport.h
        bus/IBusTransport.cpp
        transports/websocket/WebSocketTransport.h
        transports/websocket/WebSocketTransport.cpp
    )
    set_target_properties(WebSocketTransportPlugin PROPERTIES OUTPUT_NAME "WebSocketTransport")
    target_include_directories(WebSocketTransportPlugin PRIVATE transports/websocket bus)
    target_link_libraries(WebSocketTransportPlugin PRIVATE Qt6::Core Qt6::WebSockets)
    set_target_properties(WebSocketTransportPlugin PROPERTIES
        LIBRARY_OUTPUT_DIRECTORY ${PLUGIN_OUTPUT_DIR}
        RUNTIME_OUTPUT_DIRECTORY ${PLUGIN_OUTPUT_DIR}
    )
endif()

# ── XMPP gateway plugin (optional) ───────────────────────────────────────────
if(CONCERTO_BUS_XMPP)
    list(APPEND CMAKE_PREFIX_PATH "D:/Qt/qxmpp-installed")
    find_package(QXmppQt6 REQUIRED)

    qt_add_plugin(XmppGatewayPlugin MODULE
        CLASS_NAME XmppGateway
        bus/IBusGateway.h
        gateways/xmpp/XmppGateway.h
        gateways/xmpp/XmppGateway.cpp
    )
    # Place beside pm.exe in <config>/gateways/ so the daemon finds it at runtime.
    set_target_properties(XmppGatewayPlugin PROPERTIES
        OUTPUT_NAME "XmppGateway"
        LIBRARY_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}/$<CONFIG>/gateways"
        RUNTIME_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}/$<CONFIG>/gateways")
    target_include_directories(XmppGatewayPlugin PRIVATE bus)
    target_link_libraries(XmppGatewayPlugin PRIVATE Qt6::Core Qt6::Network QXmpp::QXmpp)
endif()

# ── Client library ────────────────────────────────────────────────────────────
qt_add_library(ConcertoBusClient STATIC
    client/AbstractBusClient.h
    client/AbstractBusClient.cpp
    client/BusClient.h
    client/BusClient.cpp
    client/LaunchSpec.h
    client/LaunchSpec.cpp
    client/StdioBusClient.h
    client/StdioBusClient.cpp
)
target_include_directories(ConcertoBusClient PUBLIC client)
target_link_libraries(ConcertoBusClient PUBLIC Qt6::Core Qt6::Network Qt6::Qml)

# ── In-process app hosting (daemon-only; one QQmlEngine per app) ──────────────
# Kept out of BusProcessManager/BusCoreLib so those (and their unit tests) stay
# free of Gui/Quick — only ConcertoBusDaemon links this.
qt_add_library(BusInProcessHost STATIC
    bus/InProcessTransport.h
    bus/InProcessTransport.cpp
    client/InProcessBusClient.h
    client/InProcessBusClient.cpp
)
target_include_directories(BusInProcessHost PUBLIC bus client)
target_link_libraries(BusInProcessHost PUBLIC
    Qt6::Core Qt6::Gui Qt6::Qml Qt6::Quick ConcertoBusClient
)

# ── QML plugin (exports BusClient, StdioBusClient, LaunchSpec) ───────────────
qt_add_qml_module(ConcertoBusQml
    URI ConcertoBus
    VERSION 2.0
    PLUGIN_TARGET concertobusplugin
    OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/imports/ConcertoBus
    SOURCES
        client/AbstractBusClient.h  client/AbstractBusClient.cpp
        client/BusClient.h          client/BusClient.cpp
        client/LaunchSpec.h         client/LaunchSpec.cpp
        client/StdioBusClient.h     client/StdioBusClient.cpp
        client/ConcertoBusPlugin.h
        client/ConcertoBusPlugin.cpp
)
target_link_libraries(ConcertoBusQml PRIVATE ConcertoBusClient Qt6::Qml Qt6::Quick)

# ── Generic QML host (loads Launch.qml, drives AbstractBusClient) ─────────────
qt_add_executable(ConcertoBusHost
    client/host/main.cpp
)
set_target_properties(ConcertoBusHost PROPERTIES OUTPUT_NAME "client")

target_include_directories(ConcertoBusHost PRIVATE client)
target_link_libraries(ConcertoBusHost PRIVATE
    ConcertoBusClient Qt6::Core Qt6::Gui Qt6::Qml Qt6::Quick
)

# ── BusCore (wires StdioTransport + Router) ───────────────────────────────────
qt_add_library(BusCoreLib STATIC
    bus/IBusGateway.h
    bus/IBusGateway.cpp
    bus/BusCore.h
    bus/BusCore.cpp
)
target_include_directories(BusCoreLib PUBLIC bus transports/stdio)
target_link_libraries(BusCoreLib PUBLIC Qt6::Core BusRouter BusStdioTransport BusProcessManager)

# ── Router (shared between daemon and tests) ──────────────────────────────────
qt_add_library(BusRouter STATIC
    bus/Router.h
    bus/Router.cpp
)
target_include_directories(BusRouter PUBLIC bus)
target_link_libraries(BusRouter PUBLIC Qt6::Core)

# ── Bus daemon (pm.exe) ───────────────────────────────────────────────────────
qt_add_executable(ConcertoBusDaemon
    bus/main.cpp
)
set_target_properties(ConcertoBusDaemon PROPERTIES OUTPUT_NAME "pm")
target_include_directories(ConcertoBusDaemon PRIVATE bus)
target_link_libraries(ConcertoBusDaemon PRIVATE
    Qt6::Core Qt6::Network Qt6::Gui Qt6::Qml Qt6::Quick
    BusConfigLib
    BusProcessManager
    BusCoreLib
    BusInProcessHost
)

# ── Tests ─────────────────────────────────────────────────────────────────────
find_package(Qt6 COMPONENTS Test QUIET)
if(Qt6Test_FOUND)
    enable_testing()

    # Put Qt DLLs on PATH for all tests so they can be run directly by ctest
    get_target_property(_qt_bin_dir Qt6::Core LOCATION)
    get_filename_component(_qt_bin_dir "${_qt_bin_dir}" DIRECTORY)
    set(TEST_ENV "PATH=${_qt_bin_dir};$ENV{PATH}")

    # Step 1 — config parsing
    qt_add_executable(tst_config tests/tst_config.cpp)
    target_include_directories(tst_config PRIVATE bus)
    target_link_libraries(tst_config PRIVATE BusConfigLib Qt6::Test)
    add_test(NAME tst_config COMMAND tst_config -o ${CMAKE_BINARY_DIR}/tst_config_result.txt,txt)
    set_tests_properties(tst_config PROPERTIES ENVIRONMENT "${TEST_ENV}")

    # Step 1 — process manager
    qt_add_executable(tst_processmanager tests/tst_processmanager.cpp)
    target_include_directories(tst_processmanager PRIVATE bus)
    target_link_libraries(tst_processmanager PRIVATE BusProcessManager Qt6::Test)
    add_test(NAME tst_processmanager COMMAND tst_processmanager -o ${CMAKE_BINARY_DIR}/tst_processmanager_result.txt,txt)
    set_tests_properties(tst_processmanager PROPERTIES ENVIRONMENT "${TEST_ENV}")

    # Step 2 — router unit tests
    qt_add_executable(tst_router tests/tst_router.cpp)
    target_include_directories(tst_router PRIVATE bus)
    target_link_libraries(tst_router PRIVATE BusRouter Qt6::Test)
    add_test(NAME tst_router COMMAND tst_router -o ${CMAKE_BINARY_DIR}/tst_router_result.txt,txt)
    set_tests_properties(tst_router PROPERTIES ENVIRONMENT "${TEST_ENV}")

    # Step 2 — stdio end-to-end: helper process + integration test
    # stdio_echo_helper speaks the raw protocol from scratch — no client lib needed.
    qt_add_executable(stdio_echo_helper tests/stdio_echo_helper/main.cpp)
    target_link_libraries(stdio_echo_helper PRIVATE Qt6::Core)

    qt_add_executable(tst_stdio tests/tst_stdio.cpp)
    target_include_directories(tst_stdio PRIVATE bus transports/stdio)
    target_link_libraries(tst_stdio PRIVATE BusCoreLib Qt6::Test)
    add_test(NAME tst_stdio COMMAND tst_stdio -o ${CMAKE_BINARY_DIR}/tst_stdio_result.txt,txt)
    set_tests_properties(tst_stdio PROPERTIES ENVIRONMENT "${TEST_ENV}")
    add_dependencies(tst_stdio stdio_echo_helper)

    # Step 3 — BusCore process-control commands (launch/kill/restart + watcher notifications)
    qt_add_executable(tst_buscore tests/tst_buscore.cpp)
    target_include_directories(tst_buscore PRIVATE bus transports/stdio)
    target_link_libraries(tst_buscore PRIVATE BusCoreLib BusProcessManager Qt6::Test)
    add_test(NAME tst_buscore COMMAND tst_buscore -o ${CMAKE_BINARY_DIR}/tst_buscore_result.txt,txt)
    set_tests_properties(tst_buscore PROPERTIES ENVIRONMENT "${TEST_ENV}")
    add_dependencies(tst_buscore stdio_echo_helper TcpTransportPlugin)

    # Qt5-compatible raw TCP client test
    # RawBusClient uses only QtCore + QtNetwork — no ConcertoBus lib dependency.
    # TcpTransport is loaded via QPluginLoader from PLUGIN_OUTPUT_DIR.
    qt_add_executable(tst_qt5client tests/tst_qt5client.cpp demo/Qt5ClientApp/RawBusClient.h)
    target_include_directories(tst_qt5client PRIVATE bus demo/Qt5ClientApp)
    target_link_libraries(tst_qt5client PRIVATE BusCoreLib Qt6::Test)
    add_test(NAME tst_qt5client COMMAND tst_qt5client -o ${CMAKE_BINARY_DIR}/tst_qt5client_result.txt,txt)
    set_tests_properties(tst_qt5client PROPERTIES ENVIRONMENT "${TEST_ENV}")
    add_dependencies(tst_qt5client TcpTransportPlugin)
endif()
