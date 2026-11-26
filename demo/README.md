# Demo C cục bộ

Dùng Linux hoặc WSL với GCC và GNU Make. GDB dùng tùy chọn để quan sát biến của bản sửa. Từ thư mục `demo`, chạy:

```sh
make check
make -B demo-risk
make -s demo-record
```

| Tệp | Mục đích |
|---|---|
| `01_basic.c` | Cách mẫu cố định diễn giải phần giữ chỗ. |
| `02_vulnerable.c` | Mẫu gọi dễ phát sinh CWE-134, với một thông báo cố định để quan sát dấu phần trăm. |
| `03_memory_leak.c` | Mô hình khái niệm về đọc nội bộ và lộ thông tin. |
| `04_memory_write.c` | Mô phỏng bộ đếm bằng phép gán thông thường vào biến cục bộ. |
| `05_secure.c` | In nguyên văn thông báo qua mẫu cố định. |

Cả hai bản dùng chuỗi `Tien do: 100%%` từ `sample.h`. Bản minh họa in `Tien do: 100%` và GCC dự kiến cảnh báo ở `printf(message)`. Bản sửa in `Tien do: 100%%` và được dựng với `-Werror=format-security`.

## Khi quay video

Ở slide 17, chạy `make -B demo-risk`, chỉ vào cảnh báo rồi dòng kết quả. Ở slide 24, chạy `make -s demo-record` trong một vùng terminal trống. Lệnh chạy cả hai chương trình và đặt đầu ra cạnh cùng một thông báo.

```text
DAU VAO CO DINH              | Tien do: 100%%
TRUOC | printf(message)      | Tien do: 100%
SAU   | printf("%s", ...)    | Tien do: 100%%
```

Để xem giá trị biến trên bản sửa, mở `gdb -q ./build/05_secure`, nhập `start` rồi `next` đến dòng gọi `printf`. Dùng `print message` để đọc chuỗi hợp lệ, sau đó `continue` để quan sát đầu ra.
