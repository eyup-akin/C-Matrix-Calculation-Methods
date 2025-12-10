#include <stdio.h>
#include <locale.h>
#include <math.h>


#define MAX 10

// Aşağıda detaylarını yazdığımız fonksiyonların prototipleri
float determinant(float mat[MAX][MAX], int n);
void kofaktorAl(float mat[MAX][MAX], float temp[MAX][MAX], int p, int q, int n);
void matrisyaz(float mat[MAX][MAX], int n);

int main()
{
    // Türkçe karakterleri (ş, ı, ğ vb.) düzgün gösterebilmek için dil ayarı.
    setlocale(LC_ALL, "Turkish");

    // Değişkenlerimizi hazırlıyoruz:
    // A: Denklemdeki sayıların matrisi
    // B: Eşitliğin sağ tarafındaki sonuçlar
    // tempA: İşlem yaparken asıl matrisi bozmamak için kullanacağımız yedek kopya
    // x: Bulacağımız bilinmeyenler (x, y, z...)
    float A[MAX][MAX], B[MAX], tempA[MAX][MAX], x[MAX];
    float detA;
    int n, i, j, k;


    printf("Matris kaç boyutlu olsun? (Örn: 3 girerseniz 3x3 işlem yaparız): ");
    scanf("%d", &n);

    // Güvenlik Kontrolü: Kullanıcı 10'dan büyük sayı girerse uyar
    if (n > MAX) {
        printf("Hocam o kadar büyük matrisi bu yöntemle çözemeyiz, en fazla %d olabilir.\n", MAX);
        return 1; // Hata koduyla programı bitir.
    }

    printf("\n--- Katsayılar Matrisini (A) Girme Sırası ---\n");
    printf("Lütfen denklemin sol tarafındaki sayıları sırasıyla girin:\n");
    for (i = 0; i < n; i++) {
        for (j = 0; j < n; j++) {
            printf("%d. satır %d. sütun elemanı: ", i + 1, j + 1);
            scanf("%f", &A[i][j]);
        }
    }

    printf("\n--- Sonuç Vektörünü (B) Girme Sırası ---\n");
    printf("Şimdi de eşitliğin sağ tarafındaki sonuçları girin:\n");
    for (i = 0; i < n; i++) {
        printf("%d. denklemin sonucu: ", i + 1);
        scanf("%f", &B[i]);
    }

    // Girdiği matrisi kullanıcıya bir kez göster
    printf("\n--- GİRDİĞİNİZ MATRİS ---\n");
    matrisyaz(A, n);

    detA = determinant(A, n);
    printf("Ana Determinant Değeri: %.3f\n\n", detA);

    // Eğer determinant 0 ise bölme işlemi yapılamaz (Sayı/0 tanımsızdır) sonsuz çözüm vardır
    if (detA == 0) {
        printf("Hata: Determinant 0 çıktı! Bu denklem sisteminin tek bir çözümü yoktur.\n");
        return 0;
    }




    //cramer kuralını uygulanması
    for (i = 0; i < n; i++) // i=0 (x için), i=1 (y için), i=2 (z için)...
    {
        // Önce matrisin temiz bir kopyasını alıyoruz (tempA).
        // Çünkü bir önceki işlemde matrisi değiştirmiştik, sıfırlamamız lazım.
        for (j = 0; j < n; j++) {
            for (k = 0; k < n; k++) {
                tempA[j][k] = A[j][k];
            }
        }

        // Şimdi Cramer'in kuralını uyguluyoruz:
        // Hangi bilinmeyeni arıyorsak (i), matrisin o sütununu siliyoruz
        // ve yerine Sonuçları (B) yazıyoruz.
        for (j = 0; j < n; j++) {
            tempA[j][i] = B[j];
        }

        // Yeni oluşan bu matrisin determinantını hesaplayıp ana determinanta bölüyoruz.
        float detXi = determinant(tempA, n);
        x[i] = detXi / detA;

        printf("%d. bilinmeyen hesaplandı (Det: %.2f / AnaDet: %.2f)\n", i + 1, detXi, detA);
    }


    printf("\n--- SONUÇLAR ---\n");
    for (i = 0; i < n; i++) {
        printf("x%d = %.3f\n", i + 1, x[i]);
    }

    // Pencere hemen kapanmasın diye
    getchar();
    return 0;
}

// Determinant Hesaplayan Recursive Fonksiyon
// Bu fonksiyon matruşka bebekleri gibidir. Büyük matrisi alır, parçalar,
// küçülte küçülte 1x1 kalana kadar kendini tekrar çağırır.
float determinant(float mat[MAX][MAX], int n)
{
    float D = 0;
    float temp[MAX][MAX];
    int sign = 1; // İşaret (+, -, +, - şeklinde gider)
    int f;

    // Eğer matris tek bir sayıya indiyse (1x1), determinant o sayının kendisidir.
    if (n == 1)
        return mat[0][0];

    // Laplace Açılımı: 1. satırdaki her eleman için işlem yap
    for (f = 0; f < n; f++)
    {
        // Şu anki elemanın olduğu satır ve sütunu silip kalan parçayı al (Kofaktör)
        kofaktorAl(mat, temp, 0, f, n);

        // Formül: Eleman * İşaret * (Kalan Parçanın Determinantı)
        D += sign * mat[0][f] * determinant(temp, n - 1);

        // Bir sonraki eleman için işareti tersine çevir (+ ise - yap)
        sign = -sign;
    }
    return D;
}

// Matrisin belli bir satır ve sütununu silip geri kalanı kopyalayan fonksiyon
void kofaktorAl(float mat[MAX][MAX], float temp[MAX][MAX], int p, int q, int n)
{
    int i = 0, j = 0;
    int row, col;

    // Tüm matrisi tarıyoruz
    for (row = 0; row < n; row++)
    {
        for (col = 0; col < n; col++)
        {
            // Eğer silinecek satır veya sütunda değilsek kopyalıyoruz
            if (row != p && col != q)
            {
                temp[i][j++] = mat[row][col];

                // Satırın sonuna geldiysek alt satıra geçiyoruz
                if (j == n - 1)
                {
                    j = 0;
                    i++;
                }
            }
        }
    }
}

// Matrisi ekrana basan fonksiyon
void matrisyaz(float mat[MAX][MAX], int n)
{
    int i, j;
    for (i = 0; i < n; i++)
    {
        for (j = 0; j < n; j++)
            printf("%.3f\t", mat[i][j]);
        printf("\n");
    }
}