# Người 3 — Đánh giá, phòng chống và kết luận

Slide 26–33 · 8 phút (20:00–28:00 trong bản ghép 3 người)

Đọc phần lời nói ngay dưới mốc thời gian. Chữ nghiêng trong ngoặc vuông là thao tác khi quay.

## Slide 26 — CVE-2012-0809 trong sudo

**20:00–21:05** · 65 giây

Cảm ơn bạn. Sau phần thực hành bài lab cục bộ, nhóm em dùng CVE-2012-0809 để minh họa tại sao bối cảnh chạy thực tế lại quan trọng. Debian ghi nhận một lỗi chuỗi định dạng trong cơ chế gỡ lỗi `sudo_debug` của `sudo`, ảnh hưởng từ phiên bản 1.8.0 đến 1.8.3p1. Khi tên chương trình do người dùng cung cấp đi thẳng vào vị trí chuỗi định dạng, người dùng cục bộ có thể leo thang đặc quyền `root`. Hai mã trên bài có vai trò khác nhau: CWE-134 mô tả dạng điểm yếu, còn CVE-2012-0809 xác định sự cố cụ thể này. Bài học cho nhóm là phải rà soát cả các đường ghi log và gỡ lỗi, nhất là trong phần mềm chạy với đặc quyền cao.

## Slide 27 — Đánh giá ảnh hưởng bằng mô hình CIA

**21:05–22:00** · 55 giây

Ba chữ CIA gom các hậu quả vừa xem thành ba trục rõ ràng. Tính bí mật xét dữ liệu nội bộ bị lộ trên thanh ghi hoặc ngăn xếp, đúng như bước dò `%p` trong bài lab. Tính toàn vẹn xét trạng thái hoặc biến dữ liệu bị thay đổi ngoài dự kiến, như việc biến `target_val` bị đổi giá trị. Tính sẵn sàng xét trường hợp tiến trình dừng đột ngột gây gián đoạn dịch vụ. Với trường hợp `sudo`, đặc quyền cao khiến phạm vi ảnh hưởng trên cả ba trục đều mở rộng hơn nhiều so với một tiến trình quyền thấp.

## Slide 28 — Format String và Buffer Overflow

**22:00–22:55** · 55 giây

Format String và Buffer Overflow đều tác động đến bộ nhớ, nhưng cơ chế và cách kiểm tra khác nhau. Với CWE-134, ta lần theo nguồn của chuỗi mẫu để xem dữ liệu có lọt vào vị trí điều khiển hay không; lỗ hổng này cho phép ghi trực tiếp tới một địa chỉ đích cụ thể. Với CWE-120, ta kiểm tra thao tác sao chép có vượt kích thước vùng đệm và ghi tràn tuần tự sang vùng lân cận hay không. Một điểm dễ nhầm là chuyển sang `snprintf`: hàm này giúp giới hạn số byte ghi vào bộ đệm, nhưng ta vẫn phải dùng chuỗi mẫu cố định để dữ liệu bên ngoài chỉ đi vào đối số dữ liệu.

## Slide 29 — Các lớp bảo vệ bộ nhớ và liên hệ bài Lab

**22:55–23:55** · 60 giây

Liên hệ trực tiếp với bài lab vừa trình bày, ta xét ba lớp bảo vệ bộ nhớ quen thuộc. ASLR ngẫu nhiên hóa vị trí stack và heap; đó là lý do ở phần trước nhóm phải dùng `setarch -R` để cố định địa chỉ `0x7fffffffdec8` khi minh họa. NX chặn thực thi mã trên stack, nhưng không ngăn việc thay đổi dữ liệu bằng `%n`. Đặc biệt, Stack protector phát hiện ghi tràn tuần tự qua giá trị canary, nên không chặn được thao tác ghi thẳng vào địa chỉ đích như `%hn`. Vì vậy, các lớp bảo vệ chỉ làm tăng độ khó khai thác, còn sửa đúng nguyên nhân tại lời gọi mới là biện pháp chính.

## Slide 30 — Phát hiện khi rà soát và biên dịch

**23:55–24:50** · 55 giây

Để phát hiện sớm theo quy trình ba bước trên slide, ta bắt đầu bằng rà soát mã nguồn tại các lời gọi `printf`, `fprintf` và mọi hàm bao ghi log. Tiếp theo ở bước biên dịch với GCC, cờ `-Wformat=2` mở rộng phạm vi kiểm tra, `-Werror=format-security` biến cảnh báo bảo mật thành lỗi biên dịch, và `-D_FORTIFY_SOURCE=2` bổ sung kiểm tra khi chạy. Cuối cùng, nhóm giữ một kiểm thử hồi quy đơn giản: đưa chuỗi chứa `%%`, `%p`, `%n` vào đầu vào và xác nhận chương trình in nguyên văn.

## Slide 31 — Khắc phục tại nơi gọi (trên `demo` và `vul.c`)

**24:50–25:50** · 60 giây

Đây là bản sửa trực tiếp ở mức mã nguồn. Ngay tại dòng 63 của `vul.c`, chỉ cần đổi `printf(user_input)` thành `printf("%s", user_input)` thì toàn bộ tệp `input.txt` của bài lab sẽ chỉ được in ra như văn bản thường và không thể tác động vào `target_val`. Tương tự với `fprintf`, ta luôn giữ mẫu cố định `"%s\n"`, hoặc dùng `fputs` nếu chỉ cần xuất văn bản thuần túy. Khi ghi vào vùng đệm bằng `snprintf`, ngoài mẫu cố định, ta kiểm tra giá trị trả về: số âm báo lỗi, còn giá trị lớn hơn hoặc bằng kích thước đệm báo hiệu chuỗi đã bị cắt ngắn.

## Slide 32 — Demo 2 — Đặt hai kết quả cạnh nhau

**25:50–27:05** · 75 giây

Ở lần chạy trước, dấu phần trăm thứ hai biến mất. Bây giờ mình đưa hai phiên bản vào cùng một khung hình, với đúng cùng một thông báo.

*[Chuyển sang terminal Tab 1 (`demo/`). Chạy `make -s demo-record`. Giữ ba dòng kết quả trên màn hình.]*

Dòng đầu là dữ liệu ban đầu, có hai dấu phần trăm. Dòng `TRUOC` gọi `printf` với `message` ở vị trí mẫu, nên còn một dấu. Dòng `SAU` dùng mẫu cố định có `%s`, nên hai dấu trong dữ liệu đều được giữ lại và bản dựng biên dịch sạch với `-Werror=format-security`.

*[Rê con trỏ từ phần lời gọi sang hai kết quả ở cuối dòng. Giữ khoảng 4 giây để video nhìn rõ.]*

Cột giữa cho thấy chính xác thay đổi nằm ở đâu. Bản sửa thêm một mẫu cố định và chuyển thông báo sang vị trí dành cho dữ liệu. Kết quả ở cột cuối là cách kiểm tra trực quan rằng bản sửa in đúng nội dung ban đầu.

## Slide 33 — Kết luận — Giữ mẫu trong tay chương trình

**27:05–28:00** · 55 giây

Mở đầu video, một dấu phần trăm biến mất. Khi đặt hai phiên bản cạnh nhau và đi qua bài thực hành `vul.c`, nhóm em chỉ ra nguyên nhân nằm ngay ở đối số đầu của `printf`: nó quyết định chuỗi nào được diễn giải làm mẫu.

Khi rà soát mã nguồn thực tế, ta có thể làm ngay ba việc: xác định mẫu, truy nguồn của mẫu kể cả ở đường log và gỡ lỗi, rồi sửa về mẫu cố định kết hợp bật cờ cảnh báo của GCC. Các nguồn tham khảo về CWE-134, GNU libc, GCC và CVE-2012-0809 được liệt kê trên slide cuối. Cảm ơn thầy cô và các bạn đã theo dõi phần trình bày của nhóm em.

*[Giữ slide cuối khoảng 3 giây rồi kết thúc bản ghi.]*

## Khi quay

Chuẩn bị sẵn cảnh so sánh bằng `make -s demo-record` trong Tab 1 (`demo/`). Giữ ba dòng trên màn hình cho đến khi đọc xong phần giải thích.
