cmake_minimum_required(VERSION 3.10)
project(OnlineStore)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Добавление флага для отключения предупреждений безопасности в Windows
if(WIN32)
    add_compile_definitions(_CRT_SECURE_NO_WARNINGS)
endif()

# Настройки для PostgreSQL
find_package(PostgreSQL REQUIRED)
find_package(pqxx REQUIRED)

# Добавление исполняемого файла
add_executable(online_store
    src/main.cpp
)

# Подключение библиотек
target_link_libraries(online_store
    PRIVATE
    pqxx::pqxx
    ${PostgreSQL_LIBRARIES}
)

# Установка директорий для заголовков
target_include_directories(online_store
    PRIVATE
    ${CMAKE_CURRENT_SOURCE_DIR}/include
    ${PostgreSQL_INCLUDE_DIRS}
)

# Настройки для Windows
if(WIN32)
    target_compile_definitions(online_store PRIVATE _CRT_SECURE_NO_WARNINGS)
    target_compile_definitions(online_store PRIVATE _SCL_SECURE_NO_WARNINGS)
endif()