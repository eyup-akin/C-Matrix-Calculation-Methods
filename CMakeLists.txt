cmake_minimum_required(VERSION 3.20)
project(MatrisHesaplayicilar C)

set(CMAKE_C_STANDARD 11)

# Alt klasörlerdeki kodları ayrı ayrı çalıştırılabilir program (executable) yapıyoruz
add_executable(CramerMetodu Cramer/main.c)
add_executable(GaussEliminasyon GaussEliminasyon/main.c)
add_executable(GaussJordan GaussJordan/main.c)
