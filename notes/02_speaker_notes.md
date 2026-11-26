# Người 2 — Cơ chế lỗ hổng, hậu quả và demo

Slide 10–17 · 9 phút

Đọc phần lời nói ngay dưới mốc thời gian. Chữ nghiêng trong ngoặc vuông là thao tác trên sân khấu. Thay tên người bàn giao trước khi tập.

## Slide 10 — Dữ liệu đi vào vị trí mẫu

**8:00–9:05** · 65 giây

Cảm ơn bạn. Ở đoạn mã trên màn hình, message đứng ngay sau dấu mở ngoặc của printf. Đó là vị trí của mẫu. Vì thế, hàm sẽ xem nội dung message như chuỗi định dạng và diễn giải các ký hiệu bên trong. Một biến có thể chứa mẫu do chương trình tự chọn. Điều cần kiểm tra là nguồn nào quyết định nội dung biến. Nếu nguồn bên ngoài kiểm soát được message ở đây, ta có điểm yếu CWE-134. Trong demo, nhóm dùng một thông báo cố định để quan sát riêng việc các dấu phần trăm được diễn giải như thế nào.

## Slide 11 — Phân tích lời gọi và hành vi không xác định

**9:05–10:10** · 65 giây

Ở ví dụ này, message chỉ chứa một cặp dấu phần trăm. Cặp đó in một dấu và không cần thêm đối số, nên mình đoán được kết quả. Bây giờ nhìn vào hợp đồng của lời gọi: nếu mẫu yêu cầu một giá trị mà lời gọi không cung cấp, hoặc giá trị đi kèm sai kiểu, C gọi đó là hành vi không xác định. Có nghĩa là tiêu chuẩn không hứa chương trình sẽ in gì hoặc tiếp tục ra sao. Một lần chạy trông bình thường cũng chưa đủ để kết luận mã đúng. Từ chỗ vi phạm hợp đồng này, mình sẽ xét ba nhóm hậu quả.

## Slide 12 — Denial of Service

**10:10–11:05** · 55 giây

Hậu quả đầu tiên là từ chối dịch vụ, hay Denial of Service. Khi lời gọi dẫn đến truy cập dữ liệu không hợp lệ, tiến trình có thể dừng. Ví dụ, nếu tiến trình đang xử lý một yêu cầu khi dừng, người dùng có thể mất kết quả đang chờ. Hệ thống giám sát có thể khởi động lại tiến trình, nhưng việc khởi động lại cũng cần thời gian và công việc đang làm có thể bị mất. Khi đánh giá, mình hỏi tiến trình nào bị ảnh hưởng, có phương án phục hồi hay không và dịch vụ thực tế bị gián đoạn bao lâu.

## Slide 13 — Memory Disclosure

**11:05–12:05** · 60 giây

Hậu quả tiếp theo là Memory Disclosure, tức lộ thông tin từ bộ nhớ. Hàm định dạng tạo đầu ra, nên thông tin nội bộ có thể xuất hiện ở nơi người khác đọc được. Chẳng hạn, một thông báo được gửi về cho người dùng thường có phạm vi người đọc khác với một tệp log chỉ quản trị viên có quyền xem. Vì vậy, khi nói đến lộ thông tin, nhóm em xét ba điểm: dữ liệu nào có mặt trong tiến trình, đầu ra đi đâu, và ai có quyền quan sát đầu ra đó. Ba điểm này giúp đánh giá mức ảnh hưởng trong từng ứng dụng.

## Slide 14 — Memory Read và đầu ra quan sát được

**12:05–13:05** · 60 giây

Memory Read là thao tác đọc diễn ra bên trong tiến trình. Disclosure là hệ quả xảy ra khi thông tin đi đến nơi người khác có thể quan sát. Nhìn sang sơ đồ, mình có ba bước: đọc dữ liệu, đưa dữ liệu vào đầu ra, rồi người khác thấy đầu ra. Nếu một giá trị chỉ được đọc để xử lý nội bộ, bước cuối chưa xảy ra. Ví dụ số 03 trong bộ demo mô tả sự phân biệt này bằng dữ liệu giả lập. Khi phân tích một trường hợp thực tế, tách ba bước ra sẽ giúp mình nói rõ điều gì đã xảy ra và điều gì mới chỉ là khả năng.

## Slide 15 — Memory Write và ngữ nghĩa của %n

**13:05–14:10** · 65 giây

Tiếp theo là Memory Write. Chỉ thị phần trăm n có một chức năng đặc biệt trong họ hàm printf: nó lưu số ký tự đã phát của lời gọi vào biến được trỏ tới qua một đối số phù hợp. Bản thân chỉ thị đó không tạo ra ký tự để hiển thị. Điểm quan trọng về an toàn là một thao tác ghi ngoài dự kiến có thể làm sai trạng thái nội bộ. Chẳng hạn, nếu bộ đếm bị đổi, logic kiểm tra số lần xử lý có thể cho kết quả khác. Ví dụ số 04 mô phỏng việc một biến cục bộ đổi giá trị bằng phép gán thông thường để dễ theo dõi sự thay đổi trạng thái.

## Slide 16 — Khi trạng thái ảnh hưởng đến luồng thực thi

**14:10–15:15** · 65 giây

Một trạng thái thay đổi có thể làm đường thực thi thay đổi theo. Giả sử một tác vụ chỉ được chạy khi cờ hoàn tất được bật. Nếu cờ có giá trị sai, chương trình có thể chạy tác vụ quá sớm hoặc bỏ qua tác vụ cần chạy. Đó đã là ảnh hưởng tới luồng xử lý của ứng dụng. Những ảnh hưởng nghiêm trọng hơn phụ thuộc dữ liệu nào bị tác động, quyền của tiến trình và các lớp bảo vệ có mặt. Vì vậy, mình mô tả tác động theo bối cảnh cụ thể. Bây giờ nhóm sẽ quay về ví dụ tiến độ để quan sát điều có thể lặp lại trên máy lớp.

## Slide 17 — Demo cục bộ: mẫu diễn giải %%

**15:15–17:00** · 105 giây

Mời thầy cô và các bạn nhìn sang cửa sổ terminal. Trước khi chạy, mình có thông báo với hai dấu phần trăm và truyền nó trực tiếp vào vị trí mẫu. Các bạn thử dự đoán trên màn hình sẽ còn mấy dấu.

*[Chuyển sang terminal trong thư mục `demo`. Chạy `make -B demo-risk`.]*

Dòng cảnh báo trỏ vào lời gọi printf dùng biến làm mẫu. Còn ở đầu ra, các bạn thấy “Tien do: 100” theo sau bởi đúng một dấu phần trăm. Vì trong mẫu, cặp dấu phần trăm có ý nghĩa in một dấu, kết quả này lặp lại được.

*[Dừng để lớp đối chiếu cảnh báo với đầu ra rồi quay lại slide.]*

Cảnh báo đến từ trình biên dịch. Dòng tiến độ là kết quả khi chương trình chạy. Phần tiếp theo sẽ xem lỗi dạng này có ý nghĩa gì trong phần mềm thực tế và kiểm tra bản sửa. Em xin mời bạn [tên người 3].

## Khi diễn tập

Giải thích thêm nếu được hỏi: thao tác đọc có thể xảy ra trong tiến trình trước khi dữ liệu tới một người quan sát. Hai tệp 03 và 04 là minh họa khái niệm với dữ liệu nội bộ cố định. Khi terminal gặp lỗi, đọc dòng kết quả ở slide 17 và mô tả vị trí của cảnh báo.

[Câu hỏi và trả lời gợi ý](questions_answers.md)


## Câu hỏi dành cho phần này

**Hỏi: Dòng in một dấu phần trăm có chứng minh rò rỉ bộ nhớ?** Không. Nó chỉ chứng minh thông báo đã được diễn giải như mẫu. Chuỗi demo không cần đối số bổ sung.
