cmake_minimum_required(VERSION 3.28.3)

project(apiserver)

find_package(mysql-concpp REQUIRED)
find_path(HTTPLIB_PATH httplib.h REQUIRED)

add_library(apiserver STATIC
  src/Server.cpp
  src/sqlwrapper.cpp
  src/util.cpp
)

target_sources(apiserver
  PUBLIC
    FILE_SET HEADERS
    BASE_DIRS include
    FILES
      include/api/api.hpp
      include/api/sql.hpp
      include/logging/logging.hpp
)

target_include_directories(apiserver PUBLIC
  include
)

target_link_libraries(apiserver PRIVATE
  mysql::concpp
)

install(
  TARGETS apiserver

  FILE_SET HEADERS
)

