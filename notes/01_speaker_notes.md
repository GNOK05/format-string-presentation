# Người 1 — Tổng quan và nền tảng

Slide 1–9 · 8 phút

## Slide 1 — Format String Vulnerability

**0:00–0:40** · 40 giây

Môn An toàn máy tính. Mở đầu bằng thông báo tiến độ có hai dấu phần trăm. Hỏi vì sao cùng một chuỗi có thể cho hai kết quả in. Giới thiệu ba người và ba câu hỏi dẫn đường: printf hiểu mẫu ra sao, điều gì xảy ra khi dữ liệu chi phối mẫu, và sửa ở đâu.

## Slide 2 — Ba phần của bài trình bày

**0:40–1:25** · 45 giây

Nêu mục tiêu cuối bài: nhìn vào lời gọi để phân biệt mẫu với dữ liệu, nhận diện nguy cơ và đề xuất bản sửa. Cả ba phần dùng cùng thông báo tiến độ làm ví dụ. Mời lớp giữ dự đoán về hai dấu phần trăm tới lúc demo.

## Slide 3 — CWE-134 và ranh giới tin cậy

**1:25–2:20** · 55 giây

CWE-134 mô tả dạng điểm yếu, áp dụng cho printf, fprintf, snprintf và các hàm bao có giao diện tương tự. Dữ liệu có thể đến từ tệp hoặc thông báo nhận qua giao diện. Khi rà soát, lần theo nguồn của chính đối số định dạng.

## Slide 4 — Các vùng nhớ của tiến trình

**2:20–3:20** · 60 giây

Phân biệt thời gian sống với địa chỉ cụ thể. Biến tĩnh tồn tại suốt thời gian tiến trình, vùng cấp phát động tồn tại đến khi được giải phóng, còn dữ liệu cục bộ gắn với phạm vi thực thi. Trình biên dịch có thể giữ biến cục bộ trong thanh ghi hoặc loại bỏ nó. Không suy luận vị trí của từng biến chỉ từ sơ đồ.

## Slide 5 — Stack frame và calling convention

**3:20–4:20** · 60 giây

Giải thích ABI là hợp đồng ở mức mã máy. Trong System V AMD64, các đối số đủ điều kiện có thể đi qua thanh ghi, phần còn lại có thể đi qua ngăn xếp. Bố cục khung lời gọi còn tùy tối ưu hóa. Trình bày ở mức mô hình để tránh gán mọi đối số printf vào stack.

## Slide 6 — Hàm biến đối số

**4:20–5:20** · 60 giây

Dấu ba chấm cho phép số đối số thay đổi. Trong C, va_list biểu diễn trạng thái duyệt. va_start chuẩn bị, va_arg lấy giá trị theo kiểu được yêu cầu và va_end kết thúc. Chuỗi định dạng giúp logic in quyết định cần lấy gì. Hợp đồng yêu cầu bên gọi cung cấp số lượng và kiểu phù hợp.

## Slide 7 — printf xử lý mẫu như thế nào?

**5:20–6:15** · 55 giây

Đi qua chuỗi từ trái sang phải. Văn bản thường được chép lại. Khi gặp phần giữ chỗ, hàm lấy đối số và chuyển nó sang cách biểu diễn tương ứng. Dừng ở `%d` và hỏi kiểu đối số cần truyền. Giải thích rằng dấu xuống dòng do literal trong mẫu tạo ra.

## Slide 8 — Các format specifier thường gặp

**6:15–7:10** · 55 giây

Nhắc rằng đối số cho `%s` phải trỏ tới dữ liệu chuỗi hợp lệ theo yêu cầu của lời gọi. `%d` yêu cầu `int`. `%%` hữu ích để cô lập hoạt động phân tích mẫu vì không lấy đối số bổ sung. Đây là chi tiết để người nghe dự đoán chính xác hai lần chạy.

## Slide 9 — Dự đoán kết quả trước khi chạy

**7:10–8:00** · 50 giây

Cho lớp khoảng 15 giây dự đoán. Mẫu là đối số đầu; hai dấu phần trăm nằm trong dữ liệu đưa qua `%s`, nên đều được giữ nguyên. Chuyển lời: Ta vừa thấy cách printf dùng mẫu để lấy đối số. Vậy chuyện gì xảy ra khi thông báo đi vào chính vị trí mẫu? Mời Người 2 tiếp tục.

## Khi diễn tập

Giải thích thêm nếu được hỏi: giá trị thực tế trong thanh ghi và stack phụ thuộc ABI, kiểu đối số và trình biên dịch. Ở slide 9, đáp án là giữ nguyên cả hai dấu. Sau khi nói lời chuyển, giữ nguyên slide cho tới khi Người 2 tiếp nhận.

[Câu hỏi và trả lời gợi ý](questions_answers.md)


## Câu hỏi dành cho phần này

**Hỏi: ABI 64 bit có luôn truyền toàn bộ đối số qua thanh ghi?** Không. ABI phân loại đối số và có thể dùng cả thanh ghi lẫn stack.
