cmake_minimum_required(VERSION 4.4)
project(projeto_final_lp1 C)

set(CMAKE_C_STANDARD 23)

add_executable(projeto_final_lp1
        main.c
        func/dominio.c
        func/historico.c
        func/acervo.c
        func/negociacao.c
        func/arquivos.c
        interface.c
        menu/menu.c
)

target_link_libraries(projeto_final_lp1 raylib m)
