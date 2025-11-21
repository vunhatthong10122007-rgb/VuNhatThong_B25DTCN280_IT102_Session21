#include <stdio.h>
#include <string.h>

typedef struct {
    char ma[20];
    char ten[50];
    int giaNhap;
    int giaBan;
    int soLuong;
} SanPham;

SanPham ds[100];
int soSP = 0;
long long doanhThu = 0;

// H?m x?a k? t? xu?ng d?ng
void xoaXuongDong(char *str) {
    int len = strlen(str);
    if (len > 0 && str[len - 1] == '\n')
        str[len - 1] = '\0';
}

int timViTri(char ma[]) {
    int i;
    for (i = 0; i < soSP; i++) {
        if (strcmp(ds[i].ma, ma) == 0)
            return i;
    }
    return -1;
}

void nhapDanhSach() {
    int i;

    printf("Nhap so luong san pham: ");
    scanf("%d", &soSP);
    getchar(); // Clear buffer

    for (i = 0; i < soSP; i++) {
        printf("\nSan pham %d:\n", i + 1);

        printf("Ma SP: ");
        fgets(ds[i].ma, sizeof(ds[i].ma), stdin);
        xoaXuongDong(ds[i].ma);

        printf("Ten SP: ");
        fgets(ds[i].ten, sizeof(ds[i].ten), stdin);
        xoaXuongDong(ds[i].ten);

        printf("Gia nhap: ");
        scanf("%d", &ds[i].giaNhap);

        printf("Gia ban: ");
        scanf("%d", &ds[i].giaBan);

        printf("So luong: ");
        scanf("%d", &ds[i].soLuong);

        getchar(); // Clear buffer

        doanhThu -= (long long)ds[i].soLuong * ds[i].giaNhap;
    }
}

void hienThi() {
    int i;

    printf("\n%-15s %-20s %-10s %-10s %-10s\n",
           "Ma SP", "Ten SP", "GiaNhap", "GiaBan", "SoLuong");

    for (i = 0; i < soSP; i++) {
        printf("%-15s %-20s %-10d %-10d %-10d\n",
               ds[i].ma, ds[i].ten, ds[i].giaNhap, ds[i].giaBan, ds[i].soLuong);
    }
}

void nhapSanPham() {
    char ma[20];
    int sl;

    printf("Nhap ma SP: ");
    getchar();
    fgets(ma, sizeof(ma), stdin);
    xoaXuongDong(ma);

    int vt = timViTri(ma);

    if (vt != -1) {
        printf("Nhap so luong muon them: ");
        scanf("%d", &sl);

        ds[vt].soLuong += sl;
        doanhThu -= (long long)sl * ds[vt].giaNhap;

        printf("Da cap nhat so luong.\n");
    } else {
        strcpy(ds[soSP].ma, ma);

        printf("Ten SP: ");
        getchar();
        fgets(ds[soSP].ten, sizeof(ds[soSP].ten), stdin);
        xoaXuongDong(ds[soSP].ten);

        printf("Gia nhap: ");
        scanf("%d", &ds[soSP].giaNhap);
        printf("Gia ban: ");
        scanf("%d", &ds[soSP].giaBan);
        printf("So luong: ");
        scanf("%d", &ds[soSP].soLuong);

        doanhThu -= (long long)ds[soSP].soLuong * ds[soSP].giaNhap;

        soSP++;
        printf("Them san pham thanh cong.\n");
    }
}

void capNhat() {
    char ma[20];

    printf("Nhap ma SP can cap nhat: ");
    getchar();
    fgets(ma, sizeof(ma), stdin);
    xoaXuongDong(ma);

    int vt = timViTri(ma);

    if (vt == -1) {
        printf("Khong tim thay san pham.\n");
        return;
    }

    printf("Ten moi: ");
    fgets(ds[vt].ten, sizeof(ds[vt].ten), stdin);
    xoaXuongDong(ds[vt].ten);

    printf("Gia nhap moi: ");
    scanf("%d", &ds[vt].giaNhap);
    printf("Gia ban moi: ");
    scanf("%d", &ds[vt].giaBan);
    printf("So luong moi: ");
    scanf("%d", &ds[vt].soLuong);

    printf("Da cap nhat.\n");
}

void sapXep(int tang) {
    int i, j;
    for (i = 0; i < soSP - 1; i++) {
        for (j = i + 1; j < soSP; j++) {
            int dk;
            if (tang)
                dk = (ds[i].giaBan > ds[j].giaBan);
            else
                dk = (ds[i].giaBan < ds[j].giaBan);

            if (dk) {
                SanPham tmp = ds[i];
                ds[i] = ds[j];
                ds[j] = tmp;
            }
        }
    }
    printf("Da sap xep.\n");
}

void timKiem() {
    char ma[20];

    printf("Nhap ma SP can tim: ");
    getchar();
    fgets(ma, sizeof(ma), stdin);
    xoaXuongDong(ma);

    int vt = timViTri(ma);
    if (vt == -1) {
        printf("Khong tim thay.\n");
        return;
    }

    printf("\n%-15s %-20s %-10s %-10s %-10s\n",
           "Ma SP", "Ten SP", "GiaNhap", "GiaBan", "SoLuong");

    printf("%-15s %-20s %-10d %-10d %-10d\n",
           ds[vt].ma, ds[vt].ten, ds[vt].giaNhap, ds[vt].giaBan, ds[vt].soLuong);
}

void banSanPham() {
    char ma[20];
    int sl;

    printf("Nhap ma SP muon ban: ");
    getchar();
    fgets(ma, sizeof(ma), stdin);
    xoaXuongDong(ma);

    int vt = timViTri(ma);
    if (vt == -1) {
        printf("Khong tim thay san pham.\n");
        return;
    }

    if (ds[vt].soLuong == 0) {
        printf("Het hang.\n");
        return;
    }

    printf("Nhap so luong ban: ");
    scanf("%d", &sl);

    if (sl > ds[vt].soLuong) {
        printf("Khong du hang.\n");
        return;
    }

    ds[vt].soLuong -= sl;
    doanhThu += (long long)sl * ds[vt].giaBan;

    printf("Ban thanh cong.\n");
}

int main() {
    int chon, t;

    do {
        printf("\n========== MENU ==========\n");
        printf("1. Nhap danh sach ban dau\n");
        printf("2. Hien thi danh sach\n");
        printf("3. Nhap san pham (them/tang SL)\n");
        printf("4. Cap nhat san pham\n");
        printf("5. Sap xep theo gia ban\n");
        printf("6. Tim kiem san pham\n");
        printf("7. Ban san pham\n");
        printf("8. Doanh thu hien tai\n");
        printf("0. Thoat\n");
        printf("Nhap lua chon: ");
        scanf("%d", &chon);

        switch (chon) {
            case 1: nhapDanhSach(); break;
            case 2: hienThi(); break;
            case 3: nhapSanPham(); break;
            case 4: capNhat(); break;
            case 5:
                printf("1. Tang\n2. Giam\nChon: ");
                scanf("%d", &t);
                sapXep(t == 1);
                break;
            case 6: timKiem(); break;
            case 7: banSanPham(); break;
            case 8: printf("Doanh thu: %lld\n", doanhThu); break;
            case 0: printf("Thoat...\n"); break;
            default: printf("Lua chon sai.\n");
        }

    } while (chon != 0);

    return 0;
}
