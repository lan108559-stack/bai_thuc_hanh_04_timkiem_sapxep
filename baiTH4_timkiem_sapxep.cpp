#include <iostream>
#include <vector>
#include <iomanip>

using namespace std;

// Hàm hỗ trợ in mảng ra màn hình
void inMang(const int a[], int n) {
    for (int i = 0; i < n; i++) {
        cout << a[i] << " ";
    }
    cout << endl;
}

// Hàm hoán đổi 2 số nguyên
void Swap(int &x, int &y) {
    int temp = x;
    x = y;
    y = temp;
}
// 1. Tìm kiếm tuần tự (Sequential / Linear Search)
int TKTuanTu(int a[], int n, int x) {
    for (int i = 0; i < n; i++) {
        if (a[i] == x) return i; // Trả về vị trí i nếu tìm thấy
    }
    return -1; // Không tìm thấy
}

// 2. Tìm kiếm nhị phân (Binary Search - Yêu cầu mảng đã sắp xếp tăng dần)
int TKNhiPhan(int a[], int n, int x) {
    int L = 0, R = n - 1;
    while (L <= R) {
        int mid = (L + R) / 2;
        if (a[mid] == x) return mid;
        else if (x > a[mid]) L = mid + 1;
        else R = mid - 1;
    }
    return -1;
}
// 1. Đổi chỗ trực tiếp (Interchange Sort)
void InterchangeSort(int a[], int n) {
    for (int i = 0; i < n - 1; i++) {
        for (int j = i + 1; j < n; j++) {
            if (a[i] > a[j]) {
                Swap(a[i], a[j]);
            }
        }
    }
}

// 2. Chọn trực tiếp (Selection Sort)
void SelectionSort(int a[], int n) {
    for (int i = 0; i < n - 1; i++) {
        int min_idx = i;
        for (int j = i + 1; j < n; j++) {
            if (a[j] < a[min_idx]) {
                min_idx = j;
            }
        }
        if (min_idx != i) {
            Swap(a[i], a[min_idx]);
        }
    }
}

// 3. Chèn trực tiếp (Insertion Sort)
void InsertionSort(int a[], int n) {
    for (int i = 1; i < n; i++) {
        int x = a[i];
        int pos = i;
        while (pos > 0 && a[pos - 1] > x) {
            a[pos] = a[pos - 1]; // Dịch phần tử sang phải
            pos--;
        }
        a[pos] = x;
    }
}

// 4. Nổi bọt (Bubble Sort)
void BubbleSort(int a[], int n) {
    for (int i = 0; i < n - 1; i++) {
        for (int j = n - 1; j > i; j--) {
            if (a[j] < a[j - 1]) {
                Swap(a[j], a[j - 1]);
            }
        }
    }
}

// 5. Sắp xếp nhanh (Quick Sort)
void QuickSort(int a[], int L, int R) {
    int i = L, j = R;
    int pivot = a[(L + R) / 2];
    do {
        while (a[i] < pivot) i++;
        while (a[j] > pivot) j--;
        if (i <= j) {
            Swap(a[i], a[j]);
            i++;
            j--;
        }
    } while (i <= j);

    if (L < j) QuickSort(a, L, j);
    if (i < R) QuickSort(a, i, R);
}

// 6. Sắp xếp vun đống (Heap Sort)
void Shift(int a[], int l, int r) {
    int i = l;
    int j = 2 * i + 1;
    int x = a[i];
    while (j <= r) {
        if (j < r && a[j] < a[j + 1]) j++;
        if (a[j] <= x) break;
        a[i] = a[j];
        i = j;
        j = 2 * i + 1;
    }
    a[i] = x;
}

void HeapSort(int a[], int n) {
    // 1. Tạo Heap ban đầu
    for (int l = (n - 2) / 2; l >= 0; l--) {
        Shift(a, l, n - 1);
    }
    // 2. Tách phần tử gốc lớn nhất về cuối mảng và vun đống lại
    for (int r = n - 1; r > 0; r--) {
        Swap(a, a[r]);
        Shift(a, 0, r - 1);
    }
}
int main() {
    int chon;
    do {
        cout << "\n============================================\n";
        cout << "   CHUONG TRINH DEMO TIM KIEM & SAP XEP (C++)\n";
        cout << "============================================\n";
        cout << "1. Tim kiem tuan tu (Linear Search)\n";
        cout << "2. Tim kiem nhi phan (Binary Search)\n";
        cout << "3. Doi cho truc tiep (Interchange Sort)\n";
        cout << "4. Chon truc tiep (Selection Sort)\n";
        cout << "5. Chen truc tiep (Insertion Sort)\n";
        cout << "6. Noi bot (Bubble Sort)\n";
        cout << "7. Sap xep nhanh (Quick Sort)\n";
        cout << "8. Sap xep vun dong (Heap Sort)\n";
        cout << "0. Thoat\n";
        cout << "--------------------------------------------\n";
        cout << "Nhap lua chon cua ban: ";
        cin >> chon;

        if (chon >= 1 && chon <= 8) {
            int n;
            cout << "Nhap so phan tu cua mang: ";
            cin >> n;
            int a;
            cout << "Nhap " << n << " phan tu cua mang: ";
            for (int i = 0; i < n; i++) cin >> a[i];

            cout << "\nMang ban dau: ";
            inMang(a, n);

            if (chon == 1) {
                int x;
                cout << "Nhap gia tri can tim x: ";
                cin >> x;
                int vt = TKTuanTu(a, n, x);
                if (vt != -1) cout << "-> Tim thay x = " << x << " tai vi tri index: " << vt << endl;
                else cout << "-> Khong tim thay x = " << x << endl;
            } 
            else if (chon == 2) {
                // Sắp xếp mảng trước khi áp dụng Tìm kiếm nhị phân
                QuickSort(a, 0, n - 1);
                cout << "Mang sau khi tu dong sap xep tang dan: ";
                inMang(a, n);
                int x;
                cout << "Nhap gia tri can tim x: ";
                cin >> x;
                int vt = TKNhiPhan(a, n, x);
                if (vt != -1) cout << "-> Tim thay x = " << x << " tai vi tri index: " << vt << endl;
                else cout << "-> Khong tim thay x = " << x << endl;
            }
            else {
                switch (chon) {
                    case 3: InterchangeSort(a, n); break;
                    case 4: SelectionSort(a, n); break;
                    case 5: InsertionSort(a, n); break;
                    case 6: BubbleSort(a, n); break;
                    case 7: QuickSort(a, 0, n - 1); break;
                    case 8: HeapSort(a, n); break;
                }
                cout << "-> Mang sau khi sap xep: ";
                inMang(a, n);
            }
        }
    } while (chon != 0);

    cout << "Da thoat chuong trinh. Chuc ban thuc hanh va thi tot!\n";
    return 0;
}
