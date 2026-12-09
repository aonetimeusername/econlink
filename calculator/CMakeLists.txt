cmake_minimum_required(VERSION 3.15)
project(EconLink C)
include(GenerateG3A)
find_package(Gint 2.9 REQUIRED)
add_executable(econlink main.c font.c tasks.c phrases.c answers.c notes.c)
target_compile_options(econlink PRIVATE -Wall -Wextra -Os)
target_link_libraries(econlink Gint::Gint)
generate_g3a(TARGET econlink OUTPUT "ECONLINK.g3a" NAME "EconLink"
  ICONS icon-uns.png icon-sel.png)
