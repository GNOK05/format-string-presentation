#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <alloca.h>

// Hàm băm đơn giản từ chuỗi MSSV để tạo seed
unsigned int hash_mssv(const char *str) {
    unsigned int hash = 5381;
    int c;
    while ((c = *str++)) {
        hash = ((hash << 5) + hash) + c;
    }
    return hash;
}

int main(int argc, char *argv[]) {
    if (argc < 2) {
        printf("Cú pháp: %s <Mã_Số_Sinh_Viên>\n", argv[0]);
        printf("Ví dụ: %s 20123456\n", argv[0]);
        return 1;
    }

    char *mssv = argv[1];
    unsigned int seed = hash_mssv(mssv);

    // 1. Tùy biến kiểu biến target
    int is_short = (seed % 2 == 0);
    unsigned int target_val = 0x12345678; 

    // 2. Tùy biến GIÁ TRỊ ĐÍCH (Đã kiểm soát ngưỡng vừa phải như bài gốc)
    // Giới hạn giá trị trong khoảng Hex: 0x30 -> 0x1A0 (Decimal: 48 -> 416)
    unsigned int min_val = 0x30;   
    unsigned int range   = 0x170;  
    unsigned int desired_value = min_val + (seed % range);

    // 3. Tùy biến Kích thước Buffer & Vị trí đệm trên Stack
    int dummy_padding_size = (seed % 15 + 2) * 8; // Đệm ngẫu nhiên
    int buffer_size = ((seed / 10) % 16 + 16) * 8; // Buffer từ 128 đến 248 bytes

    // Đẩy vị trí Stack
    void *dummy_stack_padding = alloca(dummy_padding_size);
    memset(dummy_stack_padding, 0x00, dummy_padding_size);

    char user_input[buffer_size];

    // In thông tin bài lab
    printf("====================================================\n");
    printf("  FORMAT STRING LAB   \n");
    printf("====================================================\n");
    printf("[+] MSSV: %s\n", mssv);
    printf("[+] Kích thước Buffer: %d bytes\n", buffer_size);
    printf("[+] Địa chỉ biến target: %p\n", (void*)&target_val);
    printf("[+] Kiểu dữ liệu target: %s\n", is_short ? "unsigned short (2 bytes)" : "unsigned int (4 bytes)");
    printf("[+] Giá trị target hiện tại : 0x%X (%u)\n", target_val, target_val);
    printf("[+] YÊU CẦU: Ghi đè biến target thành: 0x%X (%u)\n", desired_value, desired_value);
    printf("====================================================\n\n");

    printf("Nhập payload của bạn: ");
    fflush(stdout);

    if (fgets(user_input, buffer_size, stdin) != NULL) {
        printf("\n--- Bắt đầu gọi printf(user_input) ---\n");
        printf(user_input); 
        printf("\n--- Kết thúc gọi printf --- \n\n");
    }

    // Kiểm tra kết quả
    printf("================ KẾT QUẢ ============================\n");
    if (is_short) {
        unsigned short current_short_val = *(unsigned short*)&target_val;
        printf("Giá trị target sau khai thác: 0x%X (%u)\n", current_short_val, current_short_val);
        if (current_short_val == (unsigned short)desired_value) {
            printf("[SUCCESS] Chúc mừng! Bạn đã khai thác thành công!\n");
        } else {
            printf("[FAILED] Khai thác thất bại. Giá trị chưa chính xác.\n");
        }
    } else {
        printf("Giá trị target sau khai thác: 0x%X (%u)\n", target_val, target_val);
        if (target_val == desired_value) {
            printf("[SUCCESS] Chúc mừng! Bạn đã khai thác thành công!\n");
        } else {
            printf("[FAILED] Khai thác thất bại. Giá trị chưa chính xác.\n");
        }
    }
    printf("====================================================\n");

    return 0;
}