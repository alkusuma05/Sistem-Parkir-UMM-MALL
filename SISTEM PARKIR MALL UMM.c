#include <stdio.h>

#define MAX_CABANG 5
#define MAX_KENDARAAN 10000

int main() {
    int role, menu, cabang;
    char namaCabang[MAX_CABANG][50];

    int jumlah[MAX_CABANG] = {0};
    int plat[MAX_CABANG][MAX_KENDARAAN];
    int jamMasuk[MAX_CABANG][MAX_KENDARAAN];
    int jamKeluar[MAX_CABANG][MAX_KENDARAAN];
    int durasi[MAX_CABANG][MAX_KENDARAAN];
    float biaya[MAX_CABANG][MAX_KENDARAAN];
    float totalPendapatan[MAX_CABANG] = {0};

    // Input nama cabang (sekali saja di awal)
    printf("===============================================\n");
    printf("           SISTEM PARKIR UMM MALL\n");
    printf("===============================================\n");

    for (int i = 0; i < MAX_CABANG; i++) {
        printf("Masukkan Nama Cabang ke-%d : ", i + 1);
        scanf(" %[^\n]", namaCabang[i]);
    }

    // Loop utama sistem
    while (1) {
        printf("\nPilih Cabang (1 - 5): ");
        scanf("%d", &cabang);
        cabang--;

        if (cabang < 0 || cabang >= MAX_CABANG) {
            printf("Cabang tidak valid!\n");
            continue;
        }

        printf("\nLogin sebagai:\n");
        printf("1. Admin\n");
        printf("2. Supervisor\n");
        printf("Pilih: ");
        scanf("%d", &role);

        // Loop menu untuk cabang yang dipilih
        do {
            printf("\n================================================\n");
            printf("Cabang : %s\n", namaCabang[cabang]);
            printf("================================================\n");

            if (role == 1) {
                printf("1. Input Kendaraan\n");
                printf("2. Tampilkan Semua Kendaraan\n");
                printf("3. Laporan Harian\n");
                printf("4. Logout\n");
            } else {
                printf("1. Tampilkan Semua Kendaraan\n");
                printf("2. Laporan Harian\n");
                printf("3. Logout\n");
            }

            printf("Pilih Menu: ");
            scanf("%d", &menu);

            /* ================= INPUT KENDARAAN (ADMIN ONLY) ================= */
            if (menu == 1 && role == 1) {
                int i = jumlah[cabang];

                if (i >= MAX_KENDARAAN) {
                    printf("Kapasitas parkir penuh!\n");
                    continue;
                }

                printf("\nInput Kendaraan ke-%d\n", i + 1);
                printf("Plat (4 digit terakhir): ");
                scanf("%d", &plat[cabang][i]);

                printf("Jam Masuk (0-23): ");
                scanf("%d", &jamMasuk[cabang][i]);

                printf("Jam Keluar (0-23): ");
                scanf("%d", &jamKeluar[cabang][i]);

                durasi[cabang][i] = jamKeluar[cabang][i] - jamMasuk[cabang][i];
                if (durasi[cabang][i] <= 0) {
                    printf("Jam keluar tidak valid!\n");
                    continue;
                }

                biaya[cabang][i] = 5000 + (durasi[cabang][i] - 1) * 2000;

                int dapatDiskon = 0;
                if (plat[cabang][i] % 2 != 0 && durasi[cabang][i] > 5) {
                    biaya[cabang][i] *= 0.9;
                    dapatDiskon = 1;
                }

                totalPendapatan[cabang] += biaya[cabang][i];

                printf("\n============== STRUK PARKIR ==============\n");
                printf("UMM Mall Cabang : %s\n", namaCabang[cabang]);
                printf("------------------------------------------\n");
                printf("Plat Kendaraan : %d\n", plat[cabang][i]);
                printf("Jam Masuk      : %02d.00\n", jamMasuk[cabang][i]);
                printf("Jam Keluar     : %02d.00\n", jamKeluar[cabang][i]);
                printf("Durasi Parkir  : %d jam\n", durasi[cabang][i]);
                printf("------------------------------------------\n");
                printf("Status Diskon  : %s\n", dapatDiskon ? "DAPAT DISKON 10%" : "TIDAK DAPAT DISKON");
                printf("Total Bayar    : Rp %.0f\n", biaya[cabang][i]);
                printf("------------------------------------------\n");

                printf("INFO DISKON:\n");
                printf("Diskon 10% diberikan untuk kendaraan\n");
                printf("Dengan plat GANJIL\n");
                printf("Dan durasi parkir LEBIH DARI 5 JAM\n");
                printf("Yuk parkir lebih lama dan hemat!\n");

                printf("==========================================\n");

                jumlah[cabang]++;
            }

            /* ================= TAMPIL SEMUA ================= */
            else if ((menu == 2 && role == 1) || (menu == 1 && role == 2)) {
                printf("\nDAFTAR KENDARAAN PARKIR\n");
                printf("====================================================================\n");
                printf("| No | Plat | Jam Masuk | Jam Keluar | Durasi     | Biaya          |\n");
                printf("====================================================================\n");

                for (int i = 0; i < jumlah[cabang]; i++) {
                    printf("| %-2d | %-4d | %02d.00     | %02d.00      | %-3d jam    | Rp %-11.0f |\n",
                           i + 1,
                           plat[cabang][i],
                           jamMasuk[cabang][i],
                           jamKeluar[cabang][i],
                           durasi[cabang][i],
                           biaya[cabang][i]);
                }
                printf("====================================================================\n");
            }

            /* ================= LAPORAN HARIAN (TABEL) ================= */
            else if ((menu == 3 && role == 1) || (menu == 2 && role == 2)) {
                printf("\n================ LAPORAN HARIAN =================\n");
                printf("Cabang : %s\n", namaCabang[cabang]);
                printf("------------------------------------------------\n");
                printf("| Total Kendaraan | Total Pendapatan           |\n");
                printf("------------------------------------------------\n");
                printf("| %-15d | Rp %-23.0f |\n", jumlah[cabang], totalPendapatan[cabang]);
                printf("------------------------------------------------\n");

                printf("\nKENDARAAN MENDAPAT DISKON\n");
                printf("----------------------------\n");
                printf("| No | Plat | Durasi (jam) |\n");
                printf("----------------------------\n");

                int no = 1, ada = 0;
                for (int i = 0; i < jumlah[cabang]; i++) {
                    if (plat[cabang][i] % 2 != 0 && durasi[cabang][i] > 5) {
                        printf("| %-2d | %-4d | %-12d |\n", no++, plat[cabang][i], durasi[cabang][i]);
                        ada = 1;
                    }
                }

                if (!ada) {
                    printf("| -  | Tidak ada kendaraan diskon |\n");
                }
                printf("----------------------------\n");
            }

            else if ((menu == 4 && role == 1) || (menu == 3 && role == 2)) {
                printf("Logout berhasil.\n");
                break; // Keluar dari loop menu cabang, kembali ke pemilihan cabang
            }

            else {
                printf("Menu tidak valid / akses ditolak.\n");
            }

        } while (1); // Loop menu berjalan terus sampai logout
    }

    return 0;
}
