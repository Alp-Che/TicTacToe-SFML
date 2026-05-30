cmake_minimum_required(VERSION 3.15)
project(TicTacToe_SFML VERSION 1.0)

# C++17 standardını kullanıyoruz
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED True)

# Başlık dosyalarımızın nerede olduğunu CMake'e söylüyoruz (.hpp)
include_directories(include)

# Kaynak kodlarımızı otomatik olarak bulmasını sağlıyoruz (.cpp)
# main.cpp ana dizinde veya src içinde olsa bile bulacaktır.
file(GLOB SOURCES "src/*.cpp" "*.cpp")

# SFML 3 kütüphanesini bul
find_package(SFML 3 COMPONENTS graphics window system REQUIRED)

# Tüm .cpp dosyalarını birleştirip çalıştırılabilir dosyamızı (exe) oluştur
add_executable(TicTacToe ${SOURCES})

# SFML kütüphanelerini oyunumuza bağla
target_link_libraries(TicTacToe PRIVATE SFML::Graphics SFML::Window SFML::System)