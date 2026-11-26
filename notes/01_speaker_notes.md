# Người 1 — Tổng quan và nền tảng

Slide 1–9 · 8 phút

Đọc phần lời nói ngay dưới mốc thời gian. Chữ nghiêng trong ngoặc vuông là thao tác trên sân khấu. Thay tên người bàn giao trước khi tập.

## Slide 1 — Format String Vulnerability

**0:00–0:40** · 40 giây

Chào thầy cô và các bạn. Nhóm em xin trình bày về lỗ hổng chuỗi định dạng, hay Format String Vulnerability. Để bắt đầu, hãy tưởng tượng chương trình cần in một thông báo tiến độ có hai dấu phần trăm. Cùng một thông báo, có lúc chương trình in ra cả hai dấu, có lúc chỉ in một. Sự khác biệt nằm ở cách mình truyền thông báo cho hàm in. Từ ví dụ nhỏ này, nhóm em sẽ giải thích vì sao một lời gọi nhìn rất đơn giản lại có thể trở thành vấn đề an toàn máy tính.

## Slide 2 — Ba phần của bài trình bày

**0:40–1:25** · 45 giây

Bài trình bày có ba phần. Đầu tiên, em sẽ nói về cách hàm printf đọc chuỗi định dạng và nhận đối số. Tiếp theo, bạn thứ hai sẽ chỉ ra lỗi xuất hiện ở đâu, hậu quả có thể là gì, rồi chạy thử một chương trình C. Cuối cùng, bạn thứ ba sẽ phân tích một trường hợp thực tế, trình bày cách phòng chống và chạy lại bản đã sửa. Cả ba phần sẽ quay lại cùng một thông báo tiến độ. Các bạn thử giữ dự đoán về hai dấu phần trăm đến lúc chạy demo nhé.

## Slide 3 — CWE-134 và ranh giới tin cậy

**1:25–2:20** · 55 giây

CWE-134 là mã định danh cho một dạng điểm yếu. Trên sơ đồ, dữ liệu đi từ bên ngoài vào đối số định dạng, rồi hàm in phân tích nó như một mẫu. Dữ liệu đó có thể là một dòng đọc từ tệp hoặc thông báo nhận qua giao diện. Nếu nội dung bên ngoài quyết định mẫu, nó cũng có thể thay đổi cách hàm diễn giải lời gọi. Điểm này liên quan đến printf, fprintf, snprintf và cả các hàm ghi log có giao diện tương tự. Khi đọc mã, câu hỏi đầu tiên là: đối số định dạng này bắt nguồn từ đâu?

## Slide 4 — Các vùng nhớ của tiến trình

**2:20–3:20** · 60 giây

Trước khi đi vào printf, mình nhìn nhanh các vùng nhớ thường gặp của một tiến trình. Vùng Text chứa mã lệnh. Data và BSS thường chứa dữ liệu tĩnh, chẳng hạn biến toàn cục hoặc biến static. Heap phục vụ cấp phát động. Stack hỗ trợ các lời gọi hàm và có thể chứa dữ liệu tạm. Một điểm dễ nhầm là biến cục bộ trong mã C không nhất thiết luôn có một ô trên stack. Trình biên dịch có thể giữ nó trong thanh ghi hoặc loại bỏ nếu thấy không cần. Vì vậy, sơ đồ này giúp hình dung vai trò các vùng nhớ. Vị trí cụ thể còn phụ thuộc hệ thống và cách chương trình được biên dịch.

## Slide 5 — Stack frame và calling convention

**3:20–4:20** · 60 giây

Khi một hàm gọi hàm khác, hai bên cần thống nhất sẽ truyền và nhận đối số ở đâu. Quy ước đó là một phần của ABI, tức hợp đồng ở mức mã máy. Lấy System V AMD64 làm ví dụ: một số đối số có thể đi qua thanh ghi, những đối số khác có thể đi qua stack. Khi cần, hàm dùng một vùng trên stack để giữ thông tin phục vụ lời gọi và dữ liệu cục bộ. Vùng này thường được gọi là stack frame. Chi tiết có thể thay đổi theo bản dựng. Vì vậy, khi nói printf lấy đối số, mình đang nói về hợp đồng của lời gọi, chứ chưa thể kết luận mọi giá trị đều nằm trên stack.

## Slide 6 — Hàm biến đối số

**4:20–5:20** · 60 giây

Nhìn vào khai báo trên màn hình, printf có một đối số định dạng, sau đó là dấu ba chấm. Dấu ba chấm cho phép số đối số thay đổi giữa các lần gọi. Trong C, va_list giúp theo dõi việc duyệt các đối số đó. Va_start chuẩn bị trạng thái duyệt, va_arg lấy giá trị theo kiểu mà hàm yêu cầu, còn va_end kết thúc quá trình. Với printf, mẫu là nơi chỉ ra cần lấy loại giá trị nào và lúc nào cần lấy. Bên gọi vì thế phải truyền đủ giá trị, đúng kiểu. Bây giờ mình xem quy tắc đó hoạt động trong một ví dụ cụ thể.

## Slide 7 — printf xử lý mẫu như thế nào?

**5:20–6:15** · 55 giây

Ví dụ trên slide in tên An và điểm 8. Mình đọc từ trái sang phải. Phần chữ thông thường được đưa ra đầu ra. Đến phần trăm s, printf lấy đối số chuỗi là An. Đến phần trăm d, hàm lấy đối số số nguyên là 8 và in dưới dạng thập phân. Sau đó ký hiệu xuống dòng trong mẫu kết thúc dòng. Các bạn nhìn vào phần trăm d và thử nghĩ: nếu ở vị trí của số 8 mình truyền một con trỏ chuỗi thì có đúng hợp đồng không? *[Dừng 3 giây.]*

Câu trả lời là không, vì mẫu ở đây yêu cầu một giá trị kiểu int.

## Slide 8 — Các format specifier thường gặp

**6:15–7:10** · 55 giây

Có ba ký hiệu cần nhớ cho phần demo. Phần trăm s dùng để in chuỗi. Đối số phải trỏ đến dữ liệu chuỗi hợp lệ cho lời gọi đó. Phần trăm d in số thập phân từ một giá trị kiểu int. Cuối cùng, hai dấu phần trăm liên tiếp trong mẫu sẽ tạo ra đúng một dấu phần trăm ở đầu ra. Ký hiệu này đặc biệt vì nó không lấy thêm đối số. Nhờ vậy, nhóm em có thể nhìn thấy bộ phân tích mẫu đang làm việc bằng một ví dụ đơn giản và dự đoán chính xác được kết quả.

## Slide 9 — Dự đoán kết quả trước khi chạy

**7:10–8:00** · 50 giây

Bây giờ các bạn nhìn đoạn mã trên slide. Biến message chứa hai dấu phần trăm. Khi mình truyền biến qua phần trăm s, chương trình sẽ in một dấu hay giữ cả hai? *[Chờ lớp dự đoán khoảng 10 giây.]*

Kết quả là giữ cả hai. Ở lời gọi này, mẫu là chuỗi chứa phần trăm s, còn message là dữ liệu được in ra. Vậy chuyện gì xảy ra nếu mình chuyển chính message vào vị trí mẫu? Em xin mời bạn [tên người 2] giải thích cơ chế và chạy thử ví dụ.

## Khi diễn tập

Giải thích thêm nếu được hỏi: giá trị thực tế trong thanh ghi và stack phụ thuộc ABI, kiểu đối số và trình biên dịch. Ở slide 9, đáp án là giữ nguyên cả hai dấu. Sau khi nói lời chuyển, giữ nguyên slide cho tới khi Người 2 tiếp nhận.

[Câu hỏi và trả lời gợi ý](questions_answers.md)


## Câu hỏi dành cho phần này

**Hỏi: ABI 64 bit có luôn truyền toàn bộ đối số qua thanh ghi?** Không. ABI phân loại đối số và có thể dùng cả thanh ghi lẫn stack.
