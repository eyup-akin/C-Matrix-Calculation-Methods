#include <stdio.h>
#include <stdlib.h>
#include <locale.h>
#include <math.h>

// Maksimum sınır (Bellek taşmasın diye)
#define MAX 20

void matrisyaz(float mat[MAX][MAX+1], int n);

int main()
{
    // Türkçe karakter desteği
    setlocale(LC_ALL, "Turkish");

    float A[MAX][MAX+1]; // Genişletilmiş matris
    float f; // İşlem yaparken kullanacağımız çarpan
    int i, j, k, n;


    printf("Bilinmeyen sayısını giriniz (N): ");
    scanf("%d", &n);

    // Güvenlik kontrolü bellek aşmasın diye
    if (n > MAX) {
        printf("Hata: En fazla %d boyutunda matris girebilirsiniz.\n", MAX);
        return 1;
    }

    printf("\n--- Katsayıları Giriniz ---\n");
    for (i = 0; i < n; i++)
    {
        printf("%d. Denklemin katsayıları:\n", i + 1);
        for (j = 0; j < n; j++)
        {
            printf("  x%d'in katsayısı: ", j + 1);
            scanf("%f", &A[i][j]);
        }
        printf("  Bu denklemin sonucu (= sağ taraf): ");
        scanf("%f", &A[i][n]); // Son sütuna sonucu yazıyoruz
    }

    printf("\n--- BAŞLANGIÇ MATRİSİ ---\n");
    matrisyaz(A, n);


    // üst üçgen matris oluşturma echalon form
    for (k = 0; k < n - 1; k++)
    {
        // Pivot 0 mı kontrolü (0'a bölme hatasını önlemek için)
        if (A[k][k] == 0) {
            printf("Hata: Köşegen üzerinde 0 var (%d. satır). Bu basit yöntemle çözülemez.\n", k+1);
            return 1;
        }

        for (i = k + 1; i < n; i++)
        {
            f = A[i][k] / A[k][k]; // Yok etme oranı
            for (j = k; j < n + 1; j++)
            {
                A[i][j] = A[i][j] - f * A[k][j];
            }
        }
    }

    printf("\n--- Aşama 1: Alt Taraf Sıfırlandı ---\n");
    matrisyaz(A, n);


    // köşegenleri 1 yap (normalizasyon)
    // Her satırı, kendi köşegenindeki sayıya bölüyoruz.
    for (i = 0; i < n; i++)
    {
        f = A[i][i]; // Köşegen elemanı
        if (f == 0) { // Yine 0 kontrolü
             printf("Hata: Köşegen elemanı 0 oldu, çözülemiyor.\n");
             return 1;
        }

        for (j = 0; j < n + 1; j++)
        {
            A[i][j] = A[i][j] / f;
        }
    }

    printf("\n--- Aşama 2: Köşegenler 1 Yapıldı ---\n");
    matrisyaz(A, n);


    // üst tarafı da 0 lıyoruz.
    // En alttan yukarı doğru giderek üstteki sayıları yok ediyoruz.
    for (k = n - 1; k > 0; k--)
    {
        for (i = k - 1; i >= 0; i--)
        {
            f = A[i][k]; // Yok edilecek sayı
            for (j = 0; j < n + 1; j++)
            {
                A[i][j] = A[i][j] - f * A[k][j];
            }
        }
    }

    printf("\n--- Aşama 3: Üst Taraf Sıfırlandı (Birim Matris) ---\n");
    matrisyaz(A, n);



    printf("\n--- FİNAL SONUÇLAR ---\n");
    for (i = 0; i < n; i++)
    {
        // Matris artık birim matris olduğu için sonuçlar en sağ sütunda hazır bekliyor.
        printf("x%d = %.4f\n", i + 1, A[i][n]);
    }

    printf("\nÇıkmak için Enter'a basın...");
    while(getchar() != '\n'); // Buffer temizleme
    getchar(); // Bekleme

    return 0;
}

// Matrisi ekrana basan fonksiyon
void matrisyaz(float mat[MAX][MAX+1], int n)
{
    int i, j;
    for (i = 0; i < n; i++)
    {
        for (j = 0; j < n + 1; j++)
        {
            if (j == n) printf(" | "); // Son sütunu ayırmak için çizgi ekli matris şeklinde görebilmek için
            printf("%7.2f ", mat[i][j]);
        }
        printf("\n");
    }
}