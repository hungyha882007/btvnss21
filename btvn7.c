#include <stdio.h>
#include <string.h>

struct Book {
    char id[20];
    char title[100];
    char author[50];
    float price;
    char category[50];
};

void inputBooks(struct Book books[], int *n) {
    printf("Nhap so luong sach: ");
    scanf("%d", n);
    getchar();

    for (int i = 0; i < *n; i++) {
        printf("\n===== Nhap thong tin sach %d =====\n", i + 1);

        printf("Ma sach: ");
        fgets(books[i].id, sizeof(books[i].id), stdin);

        printf("Ten sach: ");
        fgets(books[i].title, sizeof(books[i].title), stdin);

        printf("Tac gia: ");
        fgets(books[i].author, sizeof(books[i].author), stdin);

        printf("Gia tien: ");
        scanf("%f", &books[i].price);
        getchar();

        printf("The loai: ");
        fgets(books[i].category, sizeof(books[i].category), stdin);
    }
}

void displayBooks(struct Book books[], int n) {
    if (n == 0) {
        printf("\nChua co du lieu!\n");
        return;
    }

    printf("\n===== DANH SACH SACH =====\n");
    for (int i = 0; i < n; i++) {
        printf("\nSach %d:\n", i + 1);
        printf("Ma sach: %s", books[i].id);
        printf("Ten sach: %s", books[i].title);
        printf("Tac gia: %s", books[i].author);
        printf("Gia: %.2f\n", books[i].price);
        printf("The loai: %s", books[i].category);
    }
}

void addBookAt(struct Book books[], int *n) {
    int pos;
    printf("Nhap vi tri can them (0 - %d): ", *n);
    scanf("%d", &pos);
    getchar();

    if (pos < 0 || pos > *n) {
        printf("Vi tri khong hop le!\n");
        return;
    }

    for (int i = *n; i > pos; i--) {
        books[i] = books[i - 1];
    }

    printf("\nNhap thong tin sach moi:\n");

    printf("Ma sach: ");
    fgets(books[pos].id, sizeof(books[pos].id), stdin);

    printf("Ten sach: ");
    fgets(books[pos].title, sizeof(books[pos].title), stdin);

    printf("Tac gia: ");
    fgets(books[pos].author, sizeof(books[pos].author), stdin);

    printf("Gia tien: ");
    scanf("%f", &books[pos].price);
    getchar();

    printf("The loai: ");
    fgets(books[pos].category, sizeof(books[pos].category), stdin);

    (*n)++;
}

void deleteBookById(struct Book books[], int *n) {
    char id[20];
    getchar();
    printf("Nhap ma sach can xoa: ");
    fgets(id, sizeof(id), stdin);

    for (int i = 0; i < *n; i++) {
        if (strcmp(books[i].id, id) == 0) {
            for (int j = i; j < *n - 1; j++) {
                books[j] = books[j + 1];
            }
            (*n)--;
            printf("Xoa thanh cong!\n");
            return;
        }
    }

    printf("Khong tim thay ma sach!\n");
}

void updateBook(struct Book books[], int n) {
    char id[20];
    getchar();
    printf("Nhap ma sach can cap nhat: ");
    fgets(id, sizeof(id), stdin);

    for (int i = 0; i < n; i++) {
        if (strcmp(books[i].id, id) == 0) {
            printf("\nNhap thong tin moi:\n");

            printf("Ten sach: ");
            fgets(books[i].title, sizeof(books[i].title), stdin);

            printf("Tac gia: ");
            fgets(books[i].author, sizeof(books[i].author), stdin);

            printf("Gia: ");
            scanf("%f", &books[i].price);
            getchar();

            printf("The loai: ");
            fgets(books[i].category, sizeof(books[i].category), stdin);

            printf("Cap nhat thanh cong!\n");
            return;
        }
    }

    printf("Khong tim thay ma sach!\n");
}

void sortBooks(struct Book books[], int n, int ascending) {
    for (int i = 0; i < n - 1; i++) {
        for (int j = i + 1; j < n; j++) {
            int condition = ascending ? (books[i].price > books[j].price)
                                      : (books[i].price < books[j].price);

            if (condition) {
                struct Book temp = books[i];
                books[i] = books[j];
                books[j] = temp;
            }
        }
    }

    printf("\nSap xep thanh cong!\n");
}

void searchBookByTitle(struct Book books[], int n) {
    char keyword[100];
    getchar();
    printf("Nhap ten sach can tim: ");
    fgets(keyword, sizeof(keyword), stdin);

    for (int i = 0; i < n; i++) {
        if (strcmp(books[i].title, keyword) == 0) {
            printf("\n=== Tim thay sach ===\n");
            printf("Ma sach: %s", books[i].id);
            printf("Ten sach: %s", books[i].title);
            printf("Tac gia: %s", books[i].author);
            printf("Gia: %.2f\n", books[i].price);
            printf("The loai: %s", books[i].category);
            return;
        }
    }

    printf("Khong tim thay sach!\n");
}

int main() {
    struct Book books[100];
    int n = 0;
    int choice;

    do {
        printf("\n===== MENU =====\n");
        printf("1. Nhap so luong va thong tin sach\n");
        printf("2. Hien thi thong tin sach\n");
        printf("3. Them sach vao vi tri\n");
        printf("4. Xoa sach theo ma sach\n");
        printf("5. Cap nhat thong tin sach\n");
        printf("6. Sap xep sach theo gia (1-tang, 0-giam)\n");
        printf("7. Tim kiem sach theo ten\n");
        printf("8. Thoat\n");
        printf("Lua chon cua ban: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1: inputBooks(books, &n); break;
            case 2: displayBooks(books, n); break;
            case 3: addBookAt(books, &n); break;
            case 4: deleteBookById(books, &n); break;
            case 5: updateBook(books, n); break;
            case 6: {
                int asc;
                printf("Nhap 1-tang, 0-giam: ");
                scanf("%d", &asc);
                sortBooks(books, n, asc);
                break;
            }
            case 7: searchBookByTitle(books, n); break;
            case 8: printf("Thoat chuong trinh!\n"); break;
            default: printf("Lua chon khong hop le!\n");
        }

    } while (choice != 8);

    return 0;
}
