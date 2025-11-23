#include <stdio.h>
#include <string.h>
typedef struct
{
    char name[50];
    int age;
    float grade;
} Student;
void enterInformation(Student *danhsach, int *soLuong)
{
    printf("nhap vao so luong hoc sinh: ");
    scanf("%d", soLuong);
    getchar();

    for (int i = 0; i < *soLuong; i++)
    {
        printf("ho va ten: ");
        fgets(danhsach[i].name, sizeof(danhsach[i].name), stdin);
        danhsach[i].name[strcspn(danhsach[i].name, "\n")] = 0;
        printf("tuoi cua hoc sinh: ");
        scanf("%d", &danhsach[i].age);
        getchar();
        printf("diem cua hoa sinh: ");
        scanf("%f",&danhsach[i].grade);
        getchar();

    }
}
void printfInformation(Student *danhsach, int *soLuong)
{
    printf("_________________thong tin hoc sinh__________________\n");
    for (int i = 0; i < *soLuong; i++)
    {
        printf("ho va ten: %s |tuoi: %d |diem: %f \n", danhsach[i].name, danhsach[i].age,danhsach[i].grade);
    }
}
void calculateAverage(Student *danhsach, int *soLuong)
{
    float total=0;
    for(int i=0;i< *soLuong ;i++){
        total += danhsach[i].grade;
    }
    printf("diem TB cua tat ca hoc sinh : %.2f \n",total/ *soLuong);
}

int main()
{
    int count=0;
    int soLuong;
    int choise = 0;
    Student danhSach[100];
    do
    {
        printf("_____________________MENU______________________\n");
        printf("|1.nhap thong tin hoc sinh                     |\n");
        printf("|2.hien thi thong tin cua hoc sinh             |\n");
        printf("|3.tinh diem trung binh cua hoc sinh           |\n");
        printf("|4.thoat chuong trinh                          |\n");
        printf("|______________________________________________|\n");
        printf("nhap vao lua chon cua ban: ");
        scanf("%d", &choise);
        switch (choise)
        {
        case 1:
            enterInformation(danhSach, &soLuong);
            break;
        case 2:
            printfInformation(danhSach, &soLuong);
            break;
        case 3:
            calculateAverage(danhSach,&soLuong);
            break;
        }

    } while (1);
}
