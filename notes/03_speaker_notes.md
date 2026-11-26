# Người 3 — Đánh giá, phòng chống và kết luận

Slide 18–25 · 8 phút

## Slide 18 — CVE-2012-0809 trong sudo

**17:00–18:05** · 65 giây

CVE định danh một lỗi cụ thể. Debian ghi nhận sudo 1.8.0 đến 1.8.3p1 chịu ảnh hưởng ở cơ chế gỡ lỗi. Phân tích lý do đường gỡ lỗi vẫn phải được rà soát: nó chạy trong bối cảnh chương trình quản lý đặc quyền. Dẫn nguồn Debian để kiểm chứng phạm vi.

## Slide 19 — Đánh giá ảnh hưởng bằng mô hình CIA

**18:05–19:00** · 55 giây

Với mỗi trục, đặt một câu hỏi định lượng được: dữ liệu nào có thể lộ, trạng thái nào có thể bị sai, và dịch vụ mất khả năng phục vụ trong bao lâu. Áp vào ví dụ sudo ở mức bối cảnh: nếu đặc quyền thay đổi, phạm vi ảnh hưởng lớn hơn tiến trình quyền thấp.

## Slide 20 — Format String và Buffer Overflow

**19:00–19:55** · 55 giây

Hai điểm yếu khác nhau ở nguyên nhân. Đổi sang snprintf giới hạn lượng ghi vào đích, nhưng nếu mẫu đến từ nguồn ngoài, ranh giới định dạng vẫn sai. Ngược lại, mẫu cố định không làm một thao tác sao chép ở nơi khác trở nên hợp lệ. Rà soát riêng cả nguồn mẫu lẫn dung lượng đích.

## Slide 21 — Các lớp bảo vệ bộ nhớ

**19:55–20:55** · 60 giây

ASLR làm một số địa chỉ thay đổi giữa các lần chạy. NX kiểm soát quyền thực thi trên trang. Stack protector dùng giá trị bảo vệ để phát hiện một số dạng ghi đè. Từng biện pháp có mục tiêu khác nhau và hiệu lực phụ thuộc cách dựng chương trình, hệ điều hành và phần cứng. Chuyển sang phát hiện tại mã nguồn.

## Slide 22 — Phát hiện khi rà soát và biên dịch

**20:55–21:50** · 55 giây

Cờ `-Wformat=2` mở rộng kiểm tra định dạng. `-Werror=format-security` nâng nhóm cảnh báo bảo mật tương ứng thành lỗi. Trình biên dịch có thể không thấy quan hệ nguồn dữ liệu qua mọi lớp bao, nên đọc luồng dữ liệu và kiểm thử hồi quy vẫn có ích.

## Slide 23 — Khắc phục tại nơi gọi

**21:50–22:50** · 60 giây

Truyền thông báo vào vị trí dữ liệu qua `%s`. Nếu chỉ cần xuất văn bản, fputs ghi trực tiếp và không tự thêm xuống dòng. Nếu cần ghi vào bộ đệm, dùng mẫu cố định với snprintf và kiểm tra kết quả âm hoặc kết quả lớn hơn hay bằng dung lượng.

## Slide 24 — Chạy lại bản đã sửa

**22:50–24:05** · 75 giây

Chạy `make demo-fixed`. Chỉ vào hai dấu phần trăm còn nguyên trong kết quả. Nếu cần dựng lại, dùng `make -B demo-fixed`. GDB tùy chọn: `gdb -q ./build/05_secure`, rồi `start`, `next` nếu cần để qua dòng khởi tạo, `print message`, `continue`. Chỉ quan sát biến hợp lệ trong bản sửa. Câu kiểm tra: vì sao sửa vị trí truyền dữ liệu làm kết quả đổi?

## Slide 25 — Kết luận và Q&A

**24:05–25:00** · 55 giây

Chốt ba thao tác khi đọc mã: xác định vị trí mẫu, truy nguồn mẫu, và đối chiếu các đối số. Mời lớp giải thích vì sao snprintf không thay thế việc cố định mẫu. Nếu phần hỏi đáp diễn ra sau mốc 25 phút, dành phần cuối slide để mở câu hỏi và dùng tài liệu hỏi đáp riêng.

## Khi diễn tập

Giải thích thêm nếu được hỏi: cảnh báo format-security là một nhóm trong hệ thống kiểm tra định dạng của GCC. GDB chỉ cần dùng khi còn thời gian. Nếu chuyển terminal chậm, dùng kết quả ở slide 24 và chuyển ngay sang Q&A.

[Câu hỏi và trả lời gợi ý](questions_answers.md)


## Câu hỏi dành cho phần này

**Hỏi: Cờ bảo vệ bộ nhớ có thay thế bản sửa?** Mỗi cờ hạn chế một nhóm hậu quả. Mẫu cố định xử lý nguyên nhân tại lời gọi.
