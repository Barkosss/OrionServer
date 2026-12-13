cmake_minimum_required(VERSION 3.31.5)
project(OrionServer VERSION 1.0.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

set(ORION_PROTOCOL_VERSION "1.0.0")
set(ORION_MIN_CLIENT_VERSION "1.0.0")
set(ORION_MAX_CLIENT_VERSION "1.0.0")

add_executable(OrionServer
        src/main.cpp
        src/utils/config.cpp
        src/utils/rules.cpp
        src/utils/logger.cpp
        src/server/router.cpp
        src/server/server.cpp
        src/server/routeRegistrar.hpp
        src/handlers/infoHandler.cpp
        src/handlers/healthzHandler.cpp
        src/handlers/manifestHandler.cpp
        src/handlers/downloadHandler.cpp
        src/handlers/reloadHandler.cpp
        src/storage/fileReader.cpp
        src/storage/fileStorage.cpp
        src/transfer/transferManager.cpp
        src/transfer/transferService.cpp
        src/transfer/chunkManager.cpp
        src/transfer/strategies/batchStrategy.cpp
        src/transfer/strategies/hybridStrategy.cpp
        src/transfer/strategies/individualStrategy.cpp
)

find_package(Boost REQUIRED COMPONENTS filesystem url)
find_package(yaml-cpp REQUIRED)
find_package(OpenSSL REQUIRED)

target_link_libraries(OrionServer PRIVATE
        Boost::filesystem
        Boost::url
        yaml-cpp::yaml-cpp
        OpenSSL::Crypto
)

target_include_directories(OrionServer PRIVATE
        ${CMAKE_CURRENT_SOURCE_DIR}/src
)

target_compile_definitions(OrionServer PRIVATE
        BOOST_ASIO_HAS_CO_AWAIT
        BOOST_ASIO_NO_DEPRECATED
        ORION_VERSION="${PROJECT_VERSION}"
        ORION_PROTOCOL_VERSION="${ORION_PROTOCOL_VERSION}"
        ORION_MIN_CLIENT_VERSION="${ORION_MIN_CLIENT_VERSION}"
        ORION_MAX_CLIENT_VERSION="${ORION_MAX_CLIENT_VERSION}"

)

if(WIN32)
        target_compile_definitions(OrionServer PRIVATE
                _WIN32_WINNT=0x0A00
                BOOST_ALL_DYN_LINK
        )
endif()

if(UNIX AND NOT WIN32)
    target_compile_definitions(OrionServer PRIVATE
        _GNU_SOURCE
    )
endif()

message(STATUS "Boost version: ${Boost_VERSION}")
message(STATUS "Boost include: ${Boost_INCLUDE_DIRS}")