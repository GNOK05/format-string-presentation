# Người 2 — Cơ chế lỗ hổng, hậu quả và demo

Slide 10–17 · 9 phút

## Slide 10 — Dữ liệu đi vào vị trí mẫu

**8:00–9:05** · 65 giây

Khoanh đối số đầu tiên của `printf(message)`. Một biến hoàn toàn có thể chứa mẫu do chương trình kiểm soát. Vấn đề phát sinh khi nguồn ngoài quyết định nội dung ở vị trí đó. Demo dùng thông báo cố định để làm rõ sự khác nhau về vai trò.

## Slide 11 — Phân tích lời gọi và hành vi không xác định

**9:05–10:10** · 65 giây

Tách hai nhận xét. Đoạn minh họa có hai dấu phần trăm nên lời gọi này không cần đối số bổ sung. Với một mẫu yêu cầu giá trị mà bên gọi không cung cấp đúng hợp đồng, C không bảo đảm kết quả. Đọc mã từ nguồn thông báo tới tham số format, rồi đối chiếu đối số.

## Slide 12 — Denial of Service

**10:10–11:05** · 55 giây

Tập trung vào tính sẵn sàng. Ví dụ về tác động: tiến trình dừng giữa khi xử lý công việc và dịch vụ không thể hoàn thành yêu cầu. Có môi trường giám sát khởi động lại, nhưng việc khởi động lại vẫn có thể làm mất công việc hoặc lặp lại gián đoạn. Không dự đoán lỗi chắc chắn gây crash.

## Slide 13 — Memory Disclosure

**11:05–12:05** · 60 giây

Phân biệt một triệu chứng với hậu quả. Ví dụ ở mức khái niệm: tiến trình có dữ liệu nội bộ, còn đầu ra được chuyển cho người chỉ được xem kết quả thông thường. Nếu dữ liệu vượt ranh giới đó, có ảnh hưởng đến bí mật. Các tệp log và màn hình có tập người đọc khác nhau.

## Slide 14 — Memory Read và đầu ra quan sát được

**12:05–13:05** · 60 giây

Memory read là thao tác bên trong tiến trình. Disclosure là hệ quả khi thông tin đi ra kênh mà người khác quan sát. Nêu hai trường hợp để phân biệt: dữ liệu chỉ tồn tại tạm trong tiến trình, và dữ liệu đã xuất hiện trong phản hồi. Demo 03 mô tả hai khái niệm bằng câu giải thích cố định.

## Slide 15 — Memory Write và ngữ nghĩa của %n

**13:05–14:10** · 65 giây

Chỉ thị này lưu bộ đếm của lời gọi thay vì tự tạo ký tự đầu ra. Trình bày ở mức ngữ nghĩa thư viện. Công cụ demo 04 dùng phép gán thông thường vào một biến cục bộ để mô phỏng thay đổi trạng thái. Hỏi vì sao sai một bộ đếm hay cờ trạng thái có thể làm thay đổi quyết định của chương trình.

## Slide 16 — Khi trạng thái ảnh hưởng đến luồng thực thi

**14:10–15:15** · 65 giây

Ví dụ khái niệm dùng một cờ xử lý bị sai, khiến nhánh hợp lệ của ứng dụng đi theo đường ngoài dự kiến. Phân biệt sai luồng nghiệp vụ với tác động điều khiển mã ở trường hợp nghiêm trọng. Kết luận phải dựa trên bối cảnh cụ thể, nhất là quyền của tiến trình.

## Slide 17 — Demo cục bộ: mẫu diễn giải %%

**15:15–17:00** · 105 giây

Ở thư mục demo, gõ `make demo-risk`. Nếu make đã tạo tệp chạy, dùng `make -B demo-risk` để hiển thị lại cảnh báo. Đọc cảnh báo tại `printf(message)` rồi chỉ kết quả `Tien do: 100%`. Dành khoảng 30 giây hỏi lớp phân biệt cảnh báo tĩnh với hành vi quan sát. Chuyển lời: Ta đã thấy biểu hiện đầu tiên của việc dùng dữ liệu làm mẫu. Mời Người 3 đặt lỗi vào bối cảnh thực tế và kiểm tra bản sửa.

## Khi diễn tập

Giải thích thêm nếu được hỏi: thao tác đọc có thể xảy ra trong tiến trình trước khi dữ liệu tới một người quan sát. Hai tệp 03 và 04 là minh họa khái niệm với dữ liệu nội bộ cố định. Khi terminal gặp lỗi, đọc dòng kết quả ở slide 17 và mô tả vị trí của cảnh báo.

[Câu hỏi và trả lời gợi ý](questions_answers.md)


## Câu hỏi dành cho phần này

**Hỏi: Dòng in một dấu phần trăm có chứng minh rò rỉ bộ nhớ?** Không. Nó chỉ chứng minh thông báo đã được diễn giải như mẫu. Chuỗi demo không cần đối số bổ sung.
