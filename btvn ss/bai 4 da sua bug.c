#include <stdio.h>
#include <string.h>
#include <stdlib.h>

typedef struct
{
    int ngay;
    int thang;
    int nam;
} Date;

typedef struct
{
    char maDonHang[20];
    char tenKhachHang[50];
    Date ngayDatHang;
    double tongTien;
    char trangThai[20];
} DonHang;

void clearInputBuffer()
{
    int c;
    while ((c = getchar()) != '\n' && c != EOF)
        ;
}

void nhapDonHang(DonHang ds[], int index)
{
    printf("Nhap ma don hang: ");
    scanf("%19s", ds[index].maDonHang);

    clearInputBuffer();

    printf("Nhap ten khach hang: ");
    fgets(ds[index].tenKhachHang, sizeof(ds[index].tenKhachHang), stdin);
    ds[index].tenKhachHang[strcspn(ds[index].tenKhachHang, "\n")] = '\0';

    printf("Nhap ngay dat hang (dd mm yyyy): ");
    scanf("%d %d %d", &ds[index].ngayDatHang.ngay, &ds[index].ngayDatHang.thang, &ds[index].ngayDatHang.nam);

    printf("Nhap tong tien: ");
    scanf("%lf", &ds[index].tongTien);

    clearInputBuffer();

    printf("Nhap trang thai (Dang xu ly/Da giao/Huy): ");
    scanf("%19s", ds[index].trangThai);
}

void hienThiDonHang(const DonHang dh)
{
    printf("\nMa don hang: %s\n", dh.maDonHang);
    printf("Ten khach hang: %s\n", dh.tenKhachHang);
    printf("Ngay dat hang: %02d/%02d/%04d\n", dh.ngayDatHang.ngay, dh.ngayDatHang.thang, dh.ngayDatHang.nam);
    printf("Tong tien: %.2lf\n", dh.tongTien);
    printf("Trang thai: %s\n", dh.trangThai);
}

void hienThiDanhSach(const DonHang ds[], int n)
{
    if (n == 0)
    {
        printf("Danh sach don hang rong!\n");
        return;
    }
    for (int i = 0; i < n; i++)
    {
        hienThiDonHang(ds[i]);
    }
}

void capNhatTrangThai(DonHang ds[], int n, const char ma[])
{
    char trangThaiMoi[20];
    for (int i = 0; i < n; i++)
    {
        if (strcmp(ds[i].maDonHang, ma) == 0)
        {
            printf("Nhap trang thai moi: ");
            scanf("%19s", trangThaiMoi);
            strcpy(ds[i].trangThai, trangThaiMoi);
            printf("Cap nhat thanh cong!\n");
            return;
        }
    }
    printf("Khong tim thay don hang!\n");
}

void xoaDonHang(DonHang ds[], int *n, const char ma[])
{
    for (int i = 0; i < *n; i++)
    {
        if (strcmp(ds[i].maDonHang, ma) == 0)
        {
            for (int j = i; j < *n - 1; j++)
            {
                ds[j] = ds[j + 1];
            }
            (*n)--;
            printf("Xoa thanh cong!\n");
            return;
        }
    }
    printf("Khong tim thay don hang!\n");
}

void sapXepTheoTongTien(DonHang ds[], int n, int tangDan)
{
    for (int i = 0; i < n - 1; i++)
    {
        for (int j = i + 1; j < n; j++)
        {
            if ((tangDan && ds[i].tongTien > ds[j].tongTien) ||
                (!tangDan && ds[i].tongTien < ds[j].tongTien))
            {
                DonHang temp = ds[i];
                ds[i] = ds[j];
                ds[j] = temp;
            }
        }
    }
    printf("Sap xep thanh cong!\n");
}

void timKiemDonHang(const DonHang ds[], int n, const char ma[])
{
    for (int i = 0; i < n; i++)
    {
        if (strcmp(ds[i].maDonHang, ma) == 0)
        {
            hienThiDonHang(ds[i]);
            return;
        }
    }
    printf("Khong tim thay don hang!\n");
}

int main()
{
    int maxDonHang;
    printf("Nhap so luong don hang toi da: ");

    if (scanf("%d", &maxDonHang) != 1 || maxDonHang <= 0)
    {
        printf("Loi nhap so luong toi da!\n");
        return 1;
    }

    clearInputBuffer();

    DonHang ds[maxDonHang];
    int n = 0;
    int choice;
    char ma[20];

    do
    {
        printf("________________________MENU___________________\n");
        printf("|1. Nhap don hang moi                         |\n");
        printf("|2. Hien thi danh sach don hang               |\n");
        printf("|3. Cap nhat trang thai don hang              |\n");
        printf("|4. Xoa don hang theo ma                      |\n");
        printf("|5. Sap xep don hang theo tong tien           |\n");
        printf("|6. Tim kiem don hang theo ma                 |\n");
        printf("|7. Thoat                                     |\n");
        printf("|_____________________________________________|\n");
        printf("Chon chuc nang: ");

        if (scanf("%d", &choice) != 1)
        {
            printf("Loi nhap lieu! Vui long nhap so.\n");
            clearInputBuffer();
            choice = 0;
            continue;
        }

        clearInputBuffer();

        switch (choice)
        {
        case 1:
            if (n < maxDonHang)
            {
                nhapDonHang(ds, n);
                n++;
            }
            else
            {
                printf("Danh sach don hang da day!\n");
            }
            break;
        case 2:
            hienThiDanhSach(ds, n);
            break;
        case 3:
            printf("Nhap ma don hang can cap nhat: ");
            scanf("%19s", ma);
            capNhatTrangThai(ds, n, ma);
            break;
        case 4:
            printf("Nhap ma don hang can xoa: ");
            scanf("%19s", ma);
            xoaDonHang(ds, &n, ma);
            break;
        case 5:
            printf("Sap xep tang dan (1) hay giam dan (0)? ");
            int tangDan;
            if (scanf("%d", &tangDan) == 1)
            {
                sapXepTheoTongTien(ds, n, tangDan);
            }
            else
            {
                printf("Lua chon sap xep khong hop le.\n");
            }
            clearInputBuffer();
            break;
        case 6:
            printf("Nhap ma don hang can tim: ");
            scanf("%19s", ma);
            timKiemDonHang(ds, n, ma);
            break;
        case 7:
            printf("Thoat chuong trinh.\n");
            break;
        default:
            printf("Lua chon khong hop le!\n");
        }
    } while (choice != 7);

    return 0;
}