#include <stdio.h>
#include <string.h>
typedef struct
{
    char Name[50];
    char PhoneNumber[15];
    char Email[15];
} Contact;
void addContact(Contact contacts[], int *count)
{
    Contact newContact;
    printf("nhap ten lien he: ");
    scanf("%s", newContact.Name);
    printf("nhap so dien thoai: ");
    scanf("%s", newContact.PhoneNumber);
    printf("Enter Email: ");
    scanf("%s", newContact.Email);
    contacts[(*count)++] = newContact;
    printf("them lien he thanh cong!\n");
}
void printContacts(Contact contacts[], int count)
{
    printf("______________________________Danh sach lien he__________________________________-\n");
    for (int i = 0; i < count; i++)
    {
        printf("|Ten: %s | So dien thoai: %s | Email: %s |\n", contacts[i].Name, contacts[i].PhoneNumber, contacts[i].Email);
    }
}
void searchContact(Contact contacts[], int count)
{
    char name[50];
    printf("nhap ten lien he can tim: ");
    scanf("%s", name);
    for (int i = 0; i < count; i++)
    {
        if (strcmp(contacts[i].Name, name) == 0)
        {
            printf("Lien he tim thay: Ten: %s | So dien thoai: %s | Email: %s\n", contacts[i].Name, contacts[i].PhoneNumber, contacts[i].Email);
            return;
        }
    }
    printf("khong tim thay lien he!\n");
}
void deleteContact(Contact contacts[], int *count)
{
    char name[50];
    printf("nhap ten lien he can xoa: ");
    scanf("%s", name);
    for (int i = 0; i < *count; i++)
    {
        if (strcmp(contacts[i].Name, name) == 0)
        {
            for (int j = i; j < *count - 1; j++)
            {
                contacts[j] = contacts[j + 1];
            }
            (*count)--;
            printf("xoa lien he thanh cong!\n");
            return;
        }
    }
    printf("khong tim thay lien he de xoa!\n");
}
int main()
{
    Contact contacts[100];
    int count = 0;
    int choice;
    do
    {
        printf("_______________________MENU________________________\n");
        printf("|1. Them lien he                                  |\n");
        printf("|2. Hien thi danh sach lien he                    |\n");
        printf("|3. Tim kiem lien he                              |\n");
        printf("|4. Xoa lien he                                   |\n");
        printf("|5. Thoat                                         |\n");
        printf("|_________________________________________________|\n");
        printf("lua chon cua ban: ");
        scanf("%d", &choice);
        switch (choice)
        {
        case 1:
            addContact(contacts, &count);
            break;
        case 2:
            printContacts(contacts, count);
            break;
        case 3:
            searchContact(contacts, count);
            break;
        case 4:
            deleteContact(contacts, &count);
            break;
        case 5:
            printf("Thoat chuong trinh.\n");
            break;
        default:
            printf("Lua chon khong hop le. Vui long thu lai.\n");
        }
    } while (choice != 5);
    return 0;
}