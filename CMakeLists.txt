cmake_minimum_required(VERSION 3.20)
project(GameAssistant VERSION 1.0 LANGUAGES C CXX)

set(CMAKE_C_STANDARD 11)
set(CMAKE_C_STANDARD_REQUIRED ON)
set(CMAKE_CXX_STANDARD 14)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

set_property(GLOBAL PROPERTY USE_FOLDERS ON)

include(GNUInstallDirs)

option(ASSISTANT_BUILD_TESTS "Build the unit tests" ON)

message(STATUS "GAME ASSISTANT CONFIGURATION")
message(STATUS "ASSISTANT_BUILD_TESTS = ${ASSISTANT_BUILD_TESTS}")

find_package(SQLite3 REQUIRED)

# the core of the project (no printf or scanf) in a static library,
# used by the executable AND by the tests
set(HEADERS
        "include/rule.h"
        "include/ranking.h"
        "include/history.h"
        "include/storage.h"
)

set(SOURCES # careful: no main.c!
        "src/rule.c"
        "src/ranking.c"
        "src/player.c"
        "src/game.c"
        "src/history.c"
        "src/storage.c"
)

add_library(core STATIC ${SOURCES} ${HEADERS})
target_include_directories(core PUBLIC "include")
target_link_libraries(core PUBLIC SQLite::SQLite3)
add_library(ctrl::core ALIAS core)

# the user interface (printf, scanf): input and Custom mode
# it is kept apart from the core, which stays free of input/output
add_library(interface STATIC
    "src/input.c"
    "src/custom.c"
    "include/input.h"
    "include/custom.h"
)
target_include_directories(interface PUBLIC "include")
target_link_libraries(interface PUBLIC ctrl::core)
add_library(ctrl::interface ALIAS interface)

# the main program
add_executable(game_assistant
        "src/main.c"
        "src/assistant.c"
)
target_link_libraries(game_assistant PRIVATE ctrl::interface)
# installation and package (cpack)
install(TARGETS game_assistant RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR})

set(CPACK_PACKAGE_NAME "GameAssistant")
set(CPACK_PACKAGE_VERSION ${PROJECT_VERSION})
set(CPACK_PACKAGE_VENDOR "University of Poitiers")
set(CPACK_GENERATOR "ZIP;TGZ")

## tests section

if(ASSISTANT_BUILD_TESTS)
    enable_testing()
    add_subdirectory(tests)
endif()

include(CPack)
