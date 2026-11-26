# Người 3 — Đánh giá, phòng chống và kết luận

Slide 18–25 · 8 phút

Đọc phần lời nói ngay dưới mốc thời gian. Chữ nghiêng trong ngoặc vuông là thao tác trên sân khấu. Thay tên người bàn giao trước khi tập.

## Slide 18 — CVE-2012-0809 trong sudo

**17:00–18:05** · 65 giây

Cảm ơn bạn. Nhóm em dùng CVE-2012-0809 để minh họa tại sao bối cảnh chạy lại quan trọng. Debian ghi nhận một lỗi chuỗi định dạng trong cơ chế gỡ lỗi của sudo, ảnh hưởng từ phiên bản 1.8.0 đến 1.8.3p1. Trong bối cảnh đó, người dùng cục bộ có thể leo thang đặc quyền. Hai mã trên bài có vai trò khác nhau: CWE-134 mô tả dạng điểm yếu, còn CVE-2012-0809 xác định sự cố cụ thể này. Bài học cho nhóm là phải rà soát cả các đường ghi log và gỡ lỗi, nhất là trong phần mềm chạy với đặc quyền.

## Slide 19 — Đánh giá ảnh hưởng bằng mô hình CIA

**18:05–19:00** · 55 giây

Để đánh giá hậu quả, mình dùng mô hình CIA. Chữ C là tính bí mật: dữ liệu nội bộ nào có thể bị lộ và ai nhìn thấy? Chữ I là tính toàn vẹn: dữ liệu hoặc trạng thái nào có thể bị đổi, và quyết định nào bị ảnh hưởng? Chữ A là tính sẵn sàng: chương trình có thể dừng, và người dùng bị gián đoạn trong bao lâu? Với trường hợp sudo, đặc quyền làm phạm vi hậu quả có thể rộng hơn so với một tiến trình quyền thấp. Ba câu hỏi này giúp mình giải thích mức độ ảnh hưởng bằng hậu quả cụ thể.

## Slide 20 — Format String và Buffer Overflow

**19:00–19:55** · 55 giây

Format String và Buffer Overflow đều có thể ảnh hưởng tới bộ nhớ, nhưng nguyên nhân cần kiểm tra khác nhau. Với lỗi Format String, mình lần theo nguồn của mẫu để xem dữ liệu có lọt vào vị trí điều khiển hay không. Với ví dụ CWE-120 trên slide, mình kiểm tra thao tác sao chép có thể vượt dung lượng đích hay không. Một tình huống dễ nhầm là đổi sang snprintf. Dùng snprintf giúp giới hạn số byte ghi vào vùng đệm. Mình vẫn cần cung cấp mẫu phù hợp để dữ liệu bên ngoài chỉ đi vào các đối số dữ liệu.

## Slide 21 — Các lớp bảo vệ bộ nhớ

**19:55–20:55** · 60 giây

Có ba lớp bảo vệ thường được nhắc đến. ASLR làm vị trí của một số vùng địa chỉ thay đổi. NX giới hạn quyền thực thi trên những trang được đánh dấu không thực thi. Stack protector có thể phát hiện một số thay đổi bất thường trên stack. Mỗi lớp giải quyết một vấn đề riêng và hiệu quả còn phụ thuộc bản dựng cũng như hệ thống. Quay lại ví dụ của nhóm, cách can thiệp trực tiếp nhất là sửa vị trí truyền thông báo. Khi mẫu do chương trình kiểm soát, các ký hiệu trong thông báo được xử lý như dữ liệu.

## Slide 22 — Phát hiện khi rà soát và biên dịch

**20:55–21:50** · 55 giây

Để phát hiện sớm, nhóm em đề xuất bắt đầu từ việc rà soát đối số mẫu. Ngoài printf, cần xem cả hàm bao ghi log, vì chuỗi có thể đi qua nhiều lớp trước khi tới hàm định dạng. Với GCC, cờ Wformat bằng 2 tăng phạm vi kiểm tra, còn Werror format-security nâng nhóm cảnh báo bảo mật đó thành lỗi biên dịch. Cuối cùng, mình có thể giữ một kiểm thử nhỏ: đưa thông báo chứa dấu phần trăm vào và so sánh đầu ra với chuỗi mong đợi. Kiểm thử đó sẽ nhắc mình nếu hành vi in nguyên văn bị thay đổi.

## Slide 23 — Khắc phục tại nơi gọi

**21:50–22:50** · 60 giây

Đây là bản sửa ở mức mã nguồn. Với printf, mình đặt mẫu cố định chứa phần trăm s, rồi đưa message vào đối số kế tiếp. Khi ghi log bằng fprintf, cách làm tương tự. Nếu mục đích chỉ là ghi văn bản, fputs cũng là một lựa chọn và hàm này không tự thêm xuống dòng. Khi ghi vào vùng đệm bằng snprintf, ngoài việc dùng mẫu phù hợp, mình nên kiểm tra giá trị trả về nếu cắt ngắn có ảnh hưởng. Kết quả âm báo lỗi. Kết quả bằng hoặc lớn hơn dung lượng cho biết đầu ra không vừa.

## Slide 24 — Chạy lại bản đã sửa

**22:50–24:05** · 75 giây

Mời mọi người nhìn lại terminal. Lần này mình chạy bản sửa với đúng thông báo lúc nãy.

*[Trong thư mục `demo`, chạy `make demo-fixed`. Đợi kết quả.]*

Màn hình vẫn in “Tien do: 100”, nhưng lần này giữ cả hai dấu phần trăm. Ở lời gọi này, printf phân tích mẫu cố định chỉ dẫn nó in một chuỗi. Hai dấu phần trăm nằm trong chuỗi dữ liệu ấy, nên được giữ nguyên.

*[Chỉ vào hai dấu cuối dòng.]*

Như vậy, điều cần kiểm tra khi viết bản sửa là thông báo đã được chuyển sang đúng vị trí, rồi đối chiếu đầu ra với dữ liệu đầu vào.

*[Quay lại slide. Nếu diễn tập còn dư thời gian, xem hướng dẫn GDB trong `demo/README.md`.]*

## Slide 25 — Kết luận và Q&A

**24:05–25:00** · 55 giây

Trước khi kết thúc, nhóm em xin tóm tắt bằng ba thao tác khi đọc mã. Một là xác định đối số nào làm mẫu. Hai là truy xem nguồn nào quyết định mẫu ấy. Ba là kiểm tra các đối số có đủ và đúng kiểu không. Trong demo, chỉ cần đổi vị trí của thông báo, kết quả đổi từ một dấu phần trăm thành hai dấu như dữ liệu ban đầu. Các nguồn để đọc thêm nằm cuối slide. Cảm ơn thầy cô và các bạn đã lắng nghe. Nhóm em xin nhận câu hỏi.

## Khi diễn tập

Giải thích thêm nếu được hỏi: cảnh báo format-security là một nhóm trong hệ thống kiểm tra định dạng của GCC. GDB chỉ cần dùng khi còn thời gian. Nếu chuyển terminal chậm, dùng kết quả ở slide 24 và chuyển ngay sang Q&A.

[Câu hỏi và trả lời gợi ý](questions_answers.md)


## Câu hỏi dành cho phần này

**Hỏi: Cờ bảo vệ bộ nhớ có thay thế bản sửa?** Mỗi cờ hạn chế một nhóm hậu quả. Mẫu cố định xử lý nguyên nhân tại lời gọi.
