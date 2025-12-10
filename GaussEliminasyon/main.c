#include <stdio.h>
#include <math.h>
#include <stdlib.h>
#include <locale.h>

// Maksimum matris boyutu bellek taşmasını önlemek için sınır
#define MAX 20

void matrisyaz(float mat[MAX][MAX+1], int n);

int main()
{
    // Türkçe karakter desteği
    setlocale(LC_ALL, "Turkish");

    // A: Genişletilmiş Matris (Hem katsayılar hem sonuçlar burada duracak)
    // X: Sonuçları (x1, x2, x3) saklayacağımız dizi
    float A[MAX][MAX+1], X[MAX];
    float f, t; // Ara işlem değişkenleri
    int i, j, k, n;

    // kullanıcıdan verileri alıyoruz
    printf("Bilinmeyen sayısını giriniz (N): ");
    scanf("%d", &n);

    if (n > MAX) {
        printf("Hata: Maksimum %d boyutunda matris girebilirsiniz.\n", MAX);
        return 1;
    }

    printf("\n--- Katsayılar ve Sonuçları Girme ---\n");
    printf("Denklemi şu formatta düşünün: 2x + 3y + 4z = 10\n");

    // Matrisin içini dolduruyoruz (Genişletilmiş Matris)
    for (i = 0; i < n; i++)
    {
        printf("\n%d. Denklemin katsayılarını giriniz:\n", i + 1);
        for (j = 0; j < n; j++)
        {
            printf("  Bilinmeyen %d'nin katsayısı: ", j + 1);
            scanf("%f", &A[i][j]);
        }
        printf("  Bu denklemin sonucu (= sağ tarafı): ");
        scanf("%f", &A[i][n]); // Son sütuna (n. sütun) sonucu yazıyoruz
    }

    printf("\n--- BAŞLANGIÇ MATRİSİ ---\n");
    matrisyaz(A, n);


    // --- İLERİYE DOĞRU ELİMİNASYON (ÜÇGENLEŞTİRME) ---
    // echalon forma getirmek amaç

    for (k = 0; k < n - 1; k++)
    {
        // Pivot Kontrolü: Eğer köşegendeki sayı 0 ise bölme hatası olur!
        if (A[k][k] == 0) {
            printf("\nHATA: Köşegen üzerinde 0 tespit edildi (Satır %d).\n", k+1);
            printf("Bu basit Gauss yöntemiyle çözülemez (Satır değiştirme gerekir).\n");
            return 1;
        }

        for (i = k + 1; i < n; i++)
        {
            f = A[i][k] / A[k][k]; // Yok etme katsayısı

            for (j = k; j < n + 1; j++) // Tüm satır için işlem yap
            {
                A[i][j] = A[i][j] - f * A[k][j];
            }
        }
    }

    printf("\n--- ECHELON FORMU (Sıfırlanmış Hali) ---\n");
    matrisyaz(A, n);


    // --- GERİYE DOĞRU YERİNE KOYMA (BACK SUBSTITUTION) ---
    // En alttan başlayıp x, y, z değerlerini buluyoruz.

    // son değişkenden başlıyoruz
    if (A[n-1][n-1] == 0) {
        printf("Hata: Sonsuz çözüm veya çözüm yok durumu.\n");
        return 1;
    }

    X[n - 1] = A[n - 1][n] / A[n - 1][n - 1];

    // Geriye doğru döngü
    for (i = n - 2; i >= 0; i--)
    {
        t = 0;
        for (j = i + 1; j < n; j++)
        {
            t += A[i][j] * X[j]; // Bulunanları yerine koy
        }
        X[i] = (A[i][n] - t) / A[i][i]; // Bilinmeyeni yalnız bırak
    }

    // --- SONUÇLAR ---
    printf("\n--- SONUÇLAR ---\n");
    for (i = 0; i < n; i++)
    {
        printf("X[%d] = %.4f\n", i + 1, X[i]);
    }

    printf("\nÇıkmak için Enter'a basın...");

    // Önceki scanf'ten kalan "Enter" karakterini temizle
    while(getchar() != '\n');
    getchar(); // Kullanıcıdan tuş bekle

    return 0;
}

// Genişletilmiş matrisi ekrana basan fonksiyon
void matrisyaz(float mat[MAX][MAX+1], int n)
{
    int i, j;
    for (i = 0; i < n; i++)
    {
        for (j = 0; j < n + 1; j++)
        {
            // Eğer son sütunsa (sonuç kısmı) araya çizgi niyetine | koyalım
            if(j == n) printf(" | ");
            printf("%7.2f ", mat[i][j]);
        }
        printf("\n");
    }
}