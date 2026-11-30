# Kịch bản quay và diễn tập · Bản đầy đủ & hướng dẫn chuyển cảnh YouTube Unlisted

## 1. Lịch trình tổng thể 3 người (33 slide · 28 phút)

| Mốc thời gian | Slide | Người trình bày | Hình ảnh và thao tác chuyển cảnh |
|---|---|---|---|
| `0:00–7:10` | Slide 1–8 | Người 1 | Mở đầu với dấu phần trăm biến mất. Trình bày nền tảng CWE-134, vùng nhớ, ABI và `va_list` trên Slide toàn màn hình. |
| `7:10–8:00` | Slide 9 | Người 1 | Rê con trỏ qua hai đối số `"%s\n"` và `message`, dừng 1 nhịp rồi bàn giao cho Người 2. |
| `8:00–12:20` | Slide 10–16 | Người 2 | Trình bày cơ chế lỗi vị trí mẫu, UB, DoS, Memory Disclosure, Memory Read và ngữ nghĩa `%n` / `%hn`. |
| `12:20–13:15` | Slide 17 | Người 2 | **Chuyển sang Terminal Tab 1 (`demo/`)**: chạy `make -B demo-risk`, chỉ vào cảnh báo GCC và dòng `Tien do: 100%` (giữ 2 giây) $\to$ **Quay lại Slide**. |
| `13:15–13:55` | Slide 18 | Người 2 | Giới thiệu sơ đồ TikZ 4 bước thực hành trên `lab/vul.c`. |
| `13:55–14:50` | Slide 19 | Người 2 | Nêu thông số của MSSV `23001915` trên slide $\to$ **Chuyển sang Terminal WSL Tab 2 (`lab/`)**: chạy `setarch x86_64 -R ./vul 23001915` để hiện khung thông số thật. |
| `14:50–15:55` | Slide 20 | Người 2 | **Tại dấu nhắc trên Terminal Tab 2**: nhập chuỗi dò `@@@@%p_%p_..._%p`, bôi sáng `0x255f702540404040` ở vị trí thứ 6 (giữ 3 giây) $\to$ **Quay lại Slide 20** rồi sang Slide 21. |
| `15:55–16:50` | Slide 21 | Người 2 | **Trên Slide 21**: dùng con trỏ chuột chỉ theo sơ đồ TikZ giải thích cách căn lề 16 byte đầu (`%6$`, `%7$`) và đặt địa chỉ 8 byte ở cuối (`%8$`). |
| `16:50–17:50` | Slide 22 | Người 2 | Giải thích phép tính `185 + 1 = 186` (`0xBA`) $\to$ **Chuyển sang Terminal WSL Tab 2**: chạy lệnh Python tạo tệp `input.txt` (24 byte). |
| `17:50–18:50` | Slide 23 | Người 2 | **Trên Terminal WSL Tab 2**: chạy `setarch x86_64 -R ./vul 23001915 < input.txt`, bôi sáng `0xBA (186)` và `[SUCCESS]` (giữ 3 giây) $\to$ **Quay lại Slide 23**. |
| `18:50–19:20` | Slide 24 | Người 2 | Trình bày bảng phân công công việc của 3 thành viên trong nhóm. |
| `19:20–20:00` | Slide 25 | Người 2 | Đọc rõ phần **Khai báo minh bạch việc sử dụng AI (Mức 2)**, nêu phần sinh viên tự làm và phần AI hỗ trợ, rồi chuyển lời cho Người 3. |
| `20:00–25:50` | Slide 26–31 | Người 3 | Phân tích CVE-2012-0809, CIA, so sánh CWE-134 với CWE-120, ASLR/NX/Stack Protector, cờ GCC và cách sửa mã nguồn. |
| `25:50–27:05` | Slide 32 | Người 3 | **Chuyển sang Terminal Tab 1 (`demo/`)**: chạy `make -s demo-record`, chỉ hai dòng `TRUOC` và `SAU` (giữ 4 giây) $\to$ **Quay lại Slide**. |
| `27:05–28:00` | Slide 33 | Người 3 | Tổng kết thông điệp giữ chuỗi mẫu trong tay chương trình. Giữ slide cuối 3 giây rồi dừng ghi hình. |

---

## 2. Phương án cắt gọn 10 phút riêng cho bài nộp Lab (`lab/README.md`)

Nếu nhóm quay riêng một video ~10 phút tập trung vào bài tập `lab/vul.c` theo yêu cầu trong `lab/README.md`, sử dụng trực tiếp nhóm slide thực hành và phân công:

| Mốc (10 phút) | Nội dung & Slide sử dụng | Thao tác màn hình |
|---|---|---|
| `0:00–1:00` | Mở đầu (Slide 1) & Phân công công việc nhóm (Slide 24) | Hiển thị Slide PDF toàn màn hình. |
| `1:00–2:15` | Tóm tắt nguyên lý CWE-134 & `%hn` (Slide 10, Slide 15, Slide 18) | Hiển thị Slide PDF, giới thiệu quy trình 4 bước. |
| `2:15–3:45` | **Bước 1:** Thông số đầu vào theo MSSV `23001915` (Slide 19) | Đối chiếu Slide 19 $\to$ chuyển sang Terminal WSL chạy `./vul 23001915`. |
| `3:45–5:30` | **Bước 2:** Dò vị trí offset trên ngăn xếp (Slide 20 & Slide 21) | Nhập chuỗi `@@@@%p_...` trên Terminal, chỉ ô thứ 6 $\to$ mở Slide 21 giải thích sơ đồ TikZ. |
| `5:30–7:15` | **Bước 3:** Phép tính độ rộng `186` và script Python tạo `input.txt` (Slide 22) | Giải thích trên Slide 22 $\to$ chuyển sang Terminal chạy script tạo `lab/input.txt`. |
| `7:15–8:45` | **Bước 4:** Điều hướng `< input.txt` và xác nhận `[SUCCESS]` (Slide 23) | Chạy `setarch x86_64 -R ./vul 23001915 < input.txt` trên Terminal $\to$ quay về Slide 23. |
| `8:45–10:00` | Khai báo minh bạch việc sử dụng AI — Mức 2 (Slide 25) & Kết luận (Slide 33) | Nêu rõ 3 mức độ AI, khẳng định Mức 2 và phần việc tự làm trước khi kết thúc video. |

---

## 3. Checklist kỹ thuật trước khi bấm Record (OBS Studio / YouTube Unlisted)

1. **Thiết lập OBS Studio (khuyến nghị):**
   - Độ phân giải Canvas và Output: `1920x1080` (16:9), `30 FPS`.
   - Tạo 2 Scene đặt phím nóng chuyển mượt:
     - **Scene `SLIDES`:** Window Capture cửa sổ trình đọc PDF (`slides/main.pdf` chế độ Fullscreen / Fit Page).
     - **Scene `TERMINAL`:** Window Capture cửa sổ Windows Terminal (WSL Ubuntu), cỡ chữ `16pt–18pt`, gõ `clear` trước khi quay để lệnh và kết quả nằm gọn ở nửa trên màn hình.
2. **Kiểm tra tệp trước khi quay:**
   - Trong `demo/`: chạy `make check` để chắc chắn GCC và các tệp mẫu hoạt động bình thường.
   - Trong `lab/`: kiểm tra tệp thực thi `./vul` đã biên dịch sẵn (`gcc -g -O0 -Wno-format-security vul.c -o vul`) và kiểm tra `setarch x86_64 -R ./vul 23001915` in đúng địa chỉ `0x7fffffffdec8`.
3. **Đăng tải YouTube Unlisted và nộp bài:**
   - Tải tệp video lên YouTube Studio $\to$ mục **Visibility** chọn **Unlisted (Không công khai)** $\to$ sao chép đường dẫn mở thử ở cửa sổ ẩn danh để chắc chắn giảng viên truy cập được.
   - Bộ hồ sơ nộp trên Classroom gồm 3 thành phần: **(1)** tệp `lab/input.txt` (đúng bản 24 byte trong thư mục `lab/`, không nhầm với `input.txt` ở thư mục gốc), **(2)** tệp thuyết trình (`slides/main.pdf` hoặc bản xuất `.pptx`), và **(3)** đường link YouTube Unlisted.
