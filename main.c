#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

typedef struct KitapOzellikleri
{
    int KitapNumarasi;
    char* KitapAdi;
    char* YazarAdi;
    char* YayinEvi;
    int BasimYili;
};

typedef struct Kutuphane
{
    struct KitapOzellikleri Kitap;
    int RafNumarasi;
    int MevcutlukDurumu;
} Kitap;

Kitap *kitap_listesi = NULL;
int KitapSayisi=0;

void kitapEkle(struct Kutuphane Kitap);
void KitaplariListele(struct Kutuphane Kitap);
void KitapGuncelleme(struct Kutuphane Kitap);
void KitapSilme(struct Kutuphane Kitap);
void KitapOduncVerme(struct Kutuphane Kitap);
void KitapIade(struct Kutuphane Kitap);

int main()
{
    struct Kutuphane Kitap;
    int AnaMenu;

    printf("\t\t\t-----KUTUPHANE OTOMASYONU-----");

    while(true)
    {
        printf("\n-----------------------");
        printf("\nYapilabilicek islemler:\n ");
        printf("\n1-Kitap Ekle");
        printf("\n2-Kitap Listele");
        printf("\n3-Kitap Guncelle");
        printf("\n4-Kitap Sil");
        printf("\n5-Kitap Odunc Ver");
        printf("\n6-Kitap Iade Et");
        printf("\n7-Cikis");
        printf("\n\nYapmak istediginiz islemin numarasini giriniz: ");
        scanf("%d", &AnaMenu);
        printf("-----------------------");

        switch(AnaMenu)
        {
        case 1:
            kitapEkle(Kitap);
            break;
        case 2:
            KitaplariListele(Kitap);
            break;
        case 3:
            KitapGuncelleme(Kitap);
            break;
        case 4:
            KitapSilme(Kitap);
            break;
        case 5:
            KitapOduncVerme(Kitap);
            break;
        case 6:
            KitapIade(Kitap);
            break;
        case 7:
            printf("\n\nCIKIS YAPTINIZ, IYI GUNLER :)\n\n");
            return 0;
        default:
            printf("GECERSIZ SECIM!\n");
        }
    }
}

void kitapEkle(struct Kutuphane Kitap)
{
    int eklenecek_KitapSayisi;

    printf("\n\n---KITAP EKLEME---\n\n");
    printf("Kutuphanedeki mevcut kitap sayisi:%d\n", KitapSayisi);
    printf("Eklemek istediginiz kitap sayisini giriniz: ");
    scanf("%d", &eklenecek_KitapSayisi);

    kitap_listesi=realloc(kitap_listesi, sizeof(Kitap)* (KitapSayisi+eklenecek_KitapSayisi));

    if(kitap_listesi==NULL)
    {
        printf("Kutuphanede yeterli alan yok!!!\n");
        exit(1);
    }

    for(int i=KitapSayisi; i<KitapSayisi+eklenecek_KitapSayisi; i++)
    {
        (kitap_listesi+i)->Kitap.KitapAdi = malloc(50 * sizeof(char));
        (kitap_listesi+i)->Kitap.YazarAdi = malloc(50 * sizeof(char));
        (kitap_listesi+i)->Kitap.YayinEvi = malloc(50 * sizeof(char));

        if ((kitap_listesi+i)->Kitap.KitapAdi == NULL || (kitap_listesi+i)->Kitap.YazarAdi == NULL || (kitap_listesi+i)->Kitap.YayinEvi == NULL)
        {
            printf("Bellek tahsisi basarisiz!\n");
            exit(0);
        }

        printf("\n%d. kitap", i+1-KitapSayisi);
        printf("\nKitap numarasi: ");
        scanf("%d", &(kitap_listesi+i)->Kitap.KitapNumarasi);

        bool zatenVar = false;

        for(int j=0; j<i; j++)
        {
            if((kitap_listesi+j)->Kitap.KitapNumarasi==(kitap_listesi+i)->Kitap.KitapNumarasi)
            {
                zatenVar=true;
            }
        }

        if(zatenVar)
        {
            printf("Bu numaraya ait bir kitap mevcut.Yeni bir numara giriniz.\n");
            i--;
            continue;
        }
        else
        {
            printf("Kitabin raf numarasini giriniz: ");
            scanf("%d", &(kitap_listesi+i)->RafNumarasi);

            getchar();

            printf("Kitabin adini giriniz: ");
            gets((kitap_listesi+i)->Kitap.KitapAdi);
            printf("Kitabin yazarinin adini giriniz: ");
            gets((kitap_listesi+i)->Kitap.YazarAdi);
            printf("Kitabin yayinevinin adini giriniz: ");
            gets((kitap_listesi+i)->Kitap.YayinEvi);
            printf("Kitabin basim yilini giriniz: ");
            scanf("%d", &(kitap_listesi+i)->Kitap.BasimYili);
            (kitap_listesi+i)->MevcutlukDurumu=1;//Kitap eklendiginde artik mevcut oldugundan dolayý mevcutluk durumunu 1 olarak var oldugunu belirliyoruz;
        }
    }
    KitapSayisi+=eklenecek_KitapSayisi;
}

void KitaplariListele(struct Kutuphane Kitap)
{
    printf("\n\n---KITAPLAR---\n");

    if (KitapSayisi==0)
    {
        printf("\nKutuphanedeki kitap sayisi 0.\nLutfen oncelikle kitap ekleyiniz.\n");
        kitapEkle(Kitap);
    }
    else
    {
        for(int i=0; i<KitapSayisi; i++)
        {
            printf("\n%d-)\nKitap numarasi: %d\n", i+1, (kitap_listesi+i)->Kitap.KitapNumarasi);
            printf("Kitap adi: %s\n", (kitap_listesi+i)->Kitap.KitapAdi);
            printf("Kitabin yazari: %s\n", (kitap_listesi+i)->Kitap.YazarAdi);
            printf("Kitabin yayinevi: %s\n", (kitap_listesi+i)->Kitap.YayinEvi);
            printf("Kitabin basim yili: %d\n", (kitap_listesi+i)->Kitap.BasimYili);
            printf("Kitabin raf numarasi: %d\n", (kitap_listesi+i)->RafNumarasi);
            if((kitap_listesi+i)->MevcutlukDurumu==1)
            {
                printf("Kitabin mevcutluk durumu: MEVCUT\n");
            }
            else
            {
                printf("Kitabin mevcutluk durumu: MEVCUT DEGIL\n");
            }
        }
        printf("\n\nKutuphanede bulunan kitap sayisi: %d\n\n", KitapSayisi);
    }
}

void KitapGuncelleme(struct Kutuphane Kitap)
{
    int KitapNo, tutucu;

    printf("\n\n---KITAP GUNCELLEME---\n\n");
    if (KitapSayisi==0)
    {
        printf("\nKutuphanedeki kitap sayisi 0.\nLutfen oncelikle kitap ekleyiniz.\n");
        kitapEkle(Kitap);
    }
    else
    {
        printf("Guncellemek istediginiz kitabin numarasini giriniz: ");
        scanf("%d", &KitapNo);

        bool bulundu = false;

        for(int i=0; i<KitapSayisi; i++)
        {
            if((kitap_listesi+i)->Kitap.KitapNumarasi==KitapNo)
            {
                bulundu = true;
                tutucu = i;
            }
        }

        if(bulundu)
        {
            getchar();

            printf("Yeni kitap adi: ");
            gets((kitap_listesi+tutucu)->Kitap.KitapAdi);
            printf("Yeni yazar adi: ");
            gets((kitap_listesi+tutucu)->Kitap.YazarAdi);
            printf("Yeni yayin evi: ");
            gets((kitap_listesi+tutucu)->Kitap.YayinEvi);
            printf("Yeni basim yili: ");
            scanf(" %d", &(kitap_listesi+tutucu)->Kitap.BasimYili);
        }
        else
        {
            printf("Bu numarada bir kitap yok!!\n");
        }
    }
}

void KitapSilme(struct Kutuphane Kitap)
{
    int KitapNo, tutucu;

    if (KitapSayisi==0)
    {
        printf("\nKutuphanedeki kitap sayisi 0.\nLutfen oncelikle kutuphaneye kitap ekleyin.\n");
        kitapEkle(Kitap);
    }
    else
    {
        printf("\n\n---KITAP SILME---\n\n");
        printf("Silmek istediginiz kitabin numarasini giriniz: ");
        scanf("%d", &KitapNo);

    bool kontrol = false;

    for(int i=0; i<KitapSayisi; i++)
    {
        if((kitap_listesi+i)->Kitap.KitapNumarasi==KitapNo)
        {
            kontrol= true;
            tutucu=i;
        }
        else
        {
            continue;
        }
    }

    if(!kontrol)
    {
        printf("Bu numarada bir kitap bulunamadi.\n");
    }
    else
    {
        free((kitap_listesi+tutucu)->Kitap.KitapAdi);
        free((kitap_listesi+tutucu)->Kitap.YazarAdi);
        free((kitap_listesi+tutucu)->Kitap.YayinEvi);
        printf("...Kitap basariyla silindi.\n");
    }

    for(int i=tutucu;i<KitapSayisi-1;i++)
    {
        kitap_listesi[i]=kitap_listesi[i+1];
    }

    KitapSayisi--;
    kitap_listesi=realloc(kitap_listesi, sizeof(Kitap)*KitapSayisi);
    }
}

void KitapOduncVerme(struct Kutuphane Kitap)
{
    int kitapno, i;

    bool KitapBulma=false;

    if(KitapSayisi==0)
    {
        printf("\nKutuphanedeki kitap sayisi 0.Lutfen oncelikle kitap ekleyin.\n\n");
        kitapEkle(Kitap);
    }
    else
    {
        printf("\n\n---KITAP ODUNC VERME---\n\n");
        printf("Odunc verilicek kitabin numarasini giriniz: ");
        scanf(" %d", &kitapno);

        for(i=0; i<KitapSayisi; i++)
        {
            if(kitapno==(kitap_listesi+i)->Kitap.KitapNumarasi)
            {
                if((kitap_listesi+i)->MevcutlukDurumu==0)
                {
                    printf("Kitap suanda mevcut degildir.\n");
                }
                else
                {
                    (kitap_listesi+i)->MevcutlukDurumu=0;
                    KitapBulma=true;
                    break;
                }
            }
        }

        if(KitapBulma)
        {
            printf("\n%d nolu kitap odunc verilmistir.", kitapno);
        }

        else
        {
            printf("Bu numarada bir kitap bulunamadi");
        }

        printf("\n\nMevcut kitaplari gormek icin kitaplari listele secenegine gidiniz.\n\n\n");
    }
}

void KitapIade(struct Kutuphane Kitap)
{
    int kitapno, i;

    bool KitapBulma=false;

    if(KitapSayisi==0)
    {
        printf("\nKutuphanedeki kitap sayisi 0.Lutfen oncelikle kitap ekleyin.\n\n");
        kitapEkle(Kitap);
    }
    else
    {
        printf("\n\n---KITAP IADE---\n\n");
        printf("Iade edilecek kitabin numarasini giriniz: ");
        scanf(" %d", &kitapno);

        for(i=0; i<KitapSayisi; i++)
        {
            if((kitap_listesi+i)->Kitap.KitapNumarasi==kitapno)
            {
                if((kitap_listesi+i)->MevcutlukDurumu==1)
                {
                    printf("Kitap zaten mevcut.\n");
                    return;
                }
                else
                {
                    (kitap_listesi+i)->MevcutlukDurumu=1;
                    KitapBulma=true;
                    break;
                }
            }
        }

        if(KitapBulma)
        {
            printf("\n%d nolu kitap iade edilmistir.", kitapno);
        }
        else
        {
            printf("\nKitap bulunamadi.");
        }
        printf("\nMevcut kitaplari gormek icin kitaplari listele secenegine gidiniz.\n");

    }
}
