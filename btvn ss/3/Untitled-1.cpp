#include <stdio.h>
#include <string.h>

struct ngaySinh
{
    int ngay;
    int thang;
    int nam;
};

typedef struct
{
    char maSV[15];
    char hoTen[50];
    struct ngaySinh ngaySinh;
    char diaChi[100];
    char SDT[15];
} Student;

Student addInformation()
{
    Student sv;
    printf("Nhap ma sinh vien: ");
    fgets(sv.maSV, sizeof(sv.maSV), stdin);
    sv.maSV[strcspn(sv.maSV, "\n")] = 0;

    printf("Nhap ho ten: ");
    fgets(sv.hoTen, sizeof(sv.hoTen), stdin);
    sv.hoTen[strcspn(sv.hoTen, "\n")] = 0;

    printf("Nhap ngay sinh (dd mm yyyy): ");
    scanf("%d %d %d", &sv.ngaySinh.ngay, &sv.ngaySinh.thang, &sv.ngaySinh.nam);
    getchar();

    printf("Nhap dia chi: ");
    fgets(sv.diaChi, sizeof(sv.diaChi), stdin);
    sv.diaChi[strcspn(sv.diaChi, "\n")] = 0;

    printf("Nhap so dien thoai: ");
    fgets(sv.SDT, sizeof(sv.SDT), stdin);
    sv.SDT[strcspn(sv.SDT, "\n")] = 0;

    return sv;
}

void PrintfInformation(Student sv)
{
    printf("\n--- Thong tin sinh vien ---\n");
    printf("Ma sinh vien: %s\n", sv.maSV);
    printf("Ho ten: %s\n", sv.hoTen);
    printf("Ngay sinh: %02d/%02d/%04d\n", sv.ngaySinh.ngay, sv.ngaySinh.thang, sv.ngaySinh.nam);
    printf("Dia chi: %s\n", sv.diaChi);
    printf("So dien thoai: %s\n", sv.SDT);
}

void AddLastInformation(Student ds[], int *n)
{
    ds[*n] = addInformation();
    (*n)++;
}

void DeleteInformation(Student ds[], int *n, char maSV[])
{
    int found = 0;
    for (int i = 0; i < *n; i++)
    {
        if (strcmp(ds[i].maSV, maSV) == 0)
        {
            found = 1;
            for (int j = i; j < *n - 1; j++)
            {
                ds[j] = ds[j + 1];
            }
            (*n)--;
            printf("Da xoa sinh vien co ma %s\n", maSV);
            break;
        }
    }
    if (!found)
    {
        printf("Khong tim thay sinh vien co ma %s\n", maSV);
    }
}

void UpdateInformation(Student ds[], int n, char maSV[])
{
    int found = 0;
    for (int i = 0; i < n; i++)
    {
        if (strcmp(ds[i].maSV, maSV) == 0)
        {
            found = 1;
            printf("Nhap thong tin moi cho sinh vien co ma %s:\n", maSV);
            ds[i] = addInformation();
            printf("Da cap nhat thong tin sinh vien co ma %s\n", maSV);
            break;
        }
    }
    if (!found)
    {
        printf("Khong tim thay sinh vien co ma %s\n", maSV);
    }
}

void SortByName(Student ds[], int n)
{
    for (int i = 0; i < n - 1; i++)
    {
        for (int j = i + 1; j < n; j++)
        {
            if (strcmp(ds[i].hoTen, ds[j].hoTen) > 0)
            {
                Student temp = ds[i];
                ds[i] = ds[j];
                ds[j] = temp;
            }
        }
    }
    printf("Da sap xep danh sach sinh vien theo ten.\n");
}

void SearchByMasv(Student ds[], int n, char maSV[])
{
    int found = 0;
    for (int i = 0; i < n; i++)
    {
        if (strcmp(ds[i].maSV, maSV) == 0)
        {
            found = 1;
            PrintfInformation(ds[i]);
            break;
        }
    }
    if (!found)
    {
        printf("Khong tim thay sinh vien co ma %s\n", maSV);
    }
}

int main()
{
    Student ds[100];
    int n = 0;
    int choice;
    char maSV[15];

    do
    {
        printf("\n__________________________MENU______________________________\n");
        printf("|1. Nhap thong tin sinh vien                               |\n");
        printf("|2. In thong tin sinh vien                                 |\n");
        printf("|3. Them thong tin sinh vien vao cuoi danh sach            |\n");
        printf("|4. Xoa thong tin sinh vien theo ma sinh vien              |\n");
        printf("|5. Cap nhat thong tin sinh vien theo ma sinh vien         |\n");
        printf("|6. Sap xep danh sach sinh vien theo ten                   |\n");
        printf("|7. Tim kiem sinh vien theo ma sinh vien                   |\n");
        printf("|0. Thoat                                                  |\n");
        printf("|__________________________________________________________|\n");
        printf("Nhap lua chon cua ban: ");
        scanf("%d", &choice);
        getchar();

        switch (choice)
        {
        case 1:
        {
            Student sv = addInformation();
            break;
        }
        case 2:
        {
            if (n == 0)
            {
                printf("Danh sach rong.\n");
            }
            else
            {
                for (int i = 0; i < n; i++)
                {
                    PrintfInformation(ds[i]);
                }
            }
            break;
        }
        case 3:
        {
            AddLastInformation(ds, &n);
            break;
        }
        case 4:
        {
            printf("Nhap ma sinh vien can xoa: ");
            fgets(maSV, sizeof(maSV), stdin);
            maSV[strcspn(maSV, "\n")] = 0;
            DeleteInformation(ds, &n, maSV);
            break;
        }
        case 5:
        {
            printf("Nhap ma sinh vien can cap nhat: ");
            fgets(maSV, sizeof(maSV), stdin);
            maSV[strcspn(maSV, "\n")] = 0;
            UpdateInformation(ds, n, maSV);
            break;
        }
        case 6:
        {
            SortByName(ds, n);
            break;
        }
        case 7:
        {
            printf("Nhap ma sinh vien can tim kiem: ");
            fgets(maSV, sizeof(maSV), stdin);
            maSV[strcspn(maSV, "\n")] = 0;
            SearchByMasv(ds, n, maSV);
            break;
        }
        case 0:
            printf("Thoat chuong trinh.\n");
            break;
        default:
            printf("Lua chon khong hop le.\n");
        }
    } while (choice != 0);

    return 0;
}
