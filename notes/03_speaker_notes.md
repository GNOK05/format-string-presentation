# Người 3 — Đánh giá, phòng chống và kết luận

Slide 18–25 · 8 phút

Đọc phần lời nói ngay dưới mốc thời gian. Chữ nghiêng trong ngoặc vuông là thao tác khi quay. Thay tên người bàn giao trước khi tập.

## Slide 18 — CVE-2012-0809 trong sudo

**17:00–18:05** · 65 giây

Cảm ơn bạn. Nhóm em dùng CVE-2012-0809 để minh họa tại sao bối cảnh chạy lại quan trọng. Debian ghi nhận một lỗi chuỗi định dạng trong cơ chế gỡ lỗi của sudo, ảnh hưởng từ phiên bản 1.8.0 đến 1.8.3p1. Trong bối cảnh đó, người dùng cục bộ có thể leo thang đặc quyền. Hai mã trên bài có vai trò khác nhau: CWE-134 mô tả dạng điểm yếu, còn CVE-2012-0809 xác định sự cố cụ thể này. Bài học cho nhóm là phải rà soát cả các đường ghi log và gỡ lỗi, nhất là trong phần mềm chạy với đặc quyền.

## Slide 19 — Đánh giá ảnh hưởng bằng mô hình CIA

**18:05–19:00** · 55 giây

Ba chữ CIA gom các hậu quả vừa xem thành ba trục. Tính bí mật xét dữ liệu nào bị lộ và ai thấy. Tính toàn vẹn xét dữ liệu hoặc trạng thái nào bị đổi. Tính sẵn sàng xét dịch vụ bị gián đoạn và người dùng phải chờ bao lâu. Với trường hợp sudo, đặc quyền làm phạm vi hậu quả có thể rộng hơn so với một tiến trình quyền thấp. Nhờ ba trục này, nhóm có thể mô tả mức độ ảnh hưởng bằng hậu quả cụ thể.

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

## Slide 24 — Demo 2 — Đặt hai kết quả cạnh nhau

**22:50–24:05** · 75 giây

Ở lần chạy trước, dấu phần trăm thứ hai biến mất. Bây giờ mình đưa hai phiên bản vào cùng một khung hình, với đúng cùng một thông báo.

*[Chuyển sang terminal. Chạy `make -s demo-record`. Giữ ba dòng kết quả trên màn hình.]*

Dòng đầu là dữ liệu ban đầu, có hai dấu phần trăm. Dòng TRƯỚC gọi printf với message ở vị trí mẫu, nên còn một dấu. Dòng SAU dùng mẫu cố định có phần trăm s, nên hai dấu trong dữ liệu đều được giữ lại.

*[Rê con trỏ từ phần lời gọi sang hai kết quả ở cuối dòng. Giữ khoảng 4 giây để video nhìn rõ.]*

Cột giữa cho thấy chính xác thay đổi nằm ở đâu. Bản sửa thêm một mẫu cố định và chuyển thông báo sang vị trí dành cho dữ liệu. Kết quả ở cột cuối là cách mình kiểm tra trực quan rằng bản sửa in đúng nội dung ban đầu.

## Slide 25 — Kết luận — Giữ mẫu trong tay chương trình

**24:05–25:00** · 55 giây

Mở đầu video, một dấu phần trăm biến mất. Khi đặt hai phiên bản cạnh nhau, nhóm em tìm ra nguyên nhân ngay ở đối số đầu của printf: nó quyết định chuỗi nào được diễn giải làm mẫu.

Khi rà soát lời gọi tương tự, mình có thể làm ngay ba việc: xác định mẫu, truy nguồn của mẫu, rồi kiểm tra các đối số đi kèm. Bản sửa trong ví dụ đặt mẫu trực tiếp trong mã và đưa thông báo qua đối số dữ liệu. Các nguồn về CWE-134, GCC và trường hợp sudo có trên slide cuối. Cảm ơn thầy cô và các bạn đã theo dõi phần trình bày của nhóm em.

*[Giữ slide cuối khoảng 3 giây rồi kết thúc bản ghi.]*

## Khi quay

Chuẩn bị sẵn cảnh so sánh bằng `make -s demo-record`. Giữ ba dòng trên màn hình cho đến khi đọc xong phần giải thích.
