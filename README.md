# Matrix Calculation Methods in C 🧮

Bu proje, Lineer Cebir problemlerini çözmek için kullanılan temel sayısal analiz algoritmalarının **C dili** ile implementasyonunu içerir.

## 🚀 İçerikteki Yöntemler

Bu depo (repository) üç farklı çözüm yöntemini barındırır:

1.  **Cramer Yöntemi:** Determinant tabanlı çözüm (Küçük matrisler için ideal).
2.  **Gauss Eliminasyon:** Matrisi üst üçgen forma getirerek çözüm (Hızlı ve verimli).
3.  **Gauss-Jordan Eliminasyon:** Matrisi birim matrise dönüştürerek doğrudan çözüm.

## 🛠 Kurulum ve Kullanım

Her yöntem kendi klasörü içinde bağımsız olarak derlenebilir. 
Proje **CLion** ve **CMake** altyapısına uygun hazırlanmıştır.

### Linux/Terminal Üzerinden Çalıştırma:
```bash
cd GaussEliminasyon
gcc main.c -o gauss_solver
./gauss_solver
