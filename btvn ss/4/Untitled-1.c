#include <stdio.h>
#include <string.h>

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

void nhapDonHang(DonHang ds[], int index)
{
    printf("Nhap ma don hang: ");
    scanf("%s", ds[index].maDonHang);

    printf("Nhap ten khach hang: ");
    getchar();
    fgets(ds[index].tenKhachHang, sizeof(ds[index].tenKhachHang), stdin);
    ds[index].tenKhachHang[strcspn(ds[index].tenKhachHang, "\n")] = '\0';

    printf("Nhap ngay dat hang (dd mm yyyy): ");
    scanf("%d %d %d", &ds[index].ngayDatHang.ngay, &ds[index].ngayDatHang.thang, &ds[index].ngayDatHang.nam);

    printf("Nhap tong tien: ");
    scanf("%lf", &ds[index].tongTien);

    printf("Nhap trang thai (Dang xu ly/Da giao/Huy): ");
    scanf("%s", ds[index].trangThai);
}

void hienThiDonHang(DonHang dh)
{
    printf("\nMa don hang: %s\n", dh.maDonHang);
    printf("Ten khach hang: %s\n", dh.tenKhachHang);
    printf("Ngay dat hang: %02d/%02d/%04d\n", dh.ngayDatHang.ngay, dh.ngayDatHang.thang, dh.ngayDatHang.nam);
    printf("Tong tien: %.2lf\n", dh.tongTien);
    printf("Trang thai: %s\n", dh.trangThai);
}

void hienThiDanhSach(DonHang ds[], int n)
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

void capNhatTrangThai(DonHang ds[], int n, char ma[])
{
    for (int i = 0; i < n; i++)
    {
        if (strcmp(ds[i].maDonHang, ma) == 0)
        {
            printf("Nhap trang thai moi: ");
            scanf("%s", ds[i].trangThai);
            printf("Cap nhat thanh cong!\n");
            return;
        }
    }
    printf("Khong tim thay don hang!\n");
}

void xoaDonHang(DonHang ds[], int *n, char ma[])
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

void timKiemDonHang(DonHang ds[], int n, char ma[])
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
    scanf("%d", &maxDonHang);

    DonHang ds[maxDonHang];
    int n = 0;
    int choice;
    char ma[20];

    do
    {
        printf("________________________MENU___________________\n");
        printf("|1. Nhap don hang moi                          |\n");
        printf("|2. Hien thi danh sach don hang                |\n");
        printf("|3. Cap nhat trang thai don hang               |\n");
        printf("|4. Xoa don hang theo ma                       |\n");
        printf("|5. Sap xep don hang theo tong tien            |\n");
        printf("|6. Tim kiem don hang theo ma                  |\n");
        printf("|7. Thoat                                      |\n");
        printf("|______________________________________________|\n");
        printf("Chon chuc nang: ");
        scanf("%d", &choice);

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
            scanf("%s", ma);
            capNhatTrangThai(ds, n, ma);
            break;
        case 4:
            printf("Nhap ma don hang can xoa: ");
            scanf("%s", ma);
            xoaDonHang(ds, &n, ma);
            break;
        case 5:
            printf("Sap xep tang dan (1) hay giam dan (0)? ");
            int tangDan;
            scanf("%d", &tangDan);
            sapXepTheoTongTien(ds, n, tangDan);
            break;
        case 6:
            printf("Nhap ma don hang can tim: ");
            scanf("%s", ma);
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