# Người 1 — Tổng quan và nền tảng

Slide 1–9 · 8 phút

Đọc phần lời nói ngay dưới mốc thời gian. Chữ nghiêng trong ngoặc vuông là thao tác khi quay. Thay tên người bàn giao trước khi tập.

## Slide 1 — Format String Vulnerability

**0:00–0:40** · 40 giây

Chỉ một dấu phần trăm biến mất trên màn hình. Trong bài này, đó là dấu vết cho thấy chương trình vừa diễn giải dữ liệu như một chỉ dẫn.

Chào thầy cô và các bạn. Nhóm em trình bày về lỗ hổng chuỗi định dạng trong C, hay Format String Vulnerability. Nhóm sẽ theo dõi đúng một dòng thông báo qua hai lời gọi printf. Từ sự khác nhau nhìn thấy ngay trên màn hình, chúng ta sẽ đi đến nguyên nhân, hậu quả và cách sửa ngay trong mã.

## Slide 2 — Ba phần của bài trình bày

**0:40–1:25** · 45 giây

Bài trình bày có ba phần. Đầu tiên, em sẽ nói về cách hàm printf đọc chuỗi định dạng và nhận đối số. Tiếp theo, bạn thứ hai sẽ chỉ ra lỗi xuất hiện ở đâu, hậu quả có thể là gì, rồi chạy thử một chương trình C. Cuối cùng, bạn thứ ba sẽ phân tích một trường hợp thực tế, trình bày cách phòng chống và chạy lại bản đã sửa. Cả ba phần sẽ quay lại cùng một thông báo tiến độ. Dấu phần trăm sẽ là chi tiết để mình theo dõi xuyên suốt từ mã nguồn đến đầu ra.

## Slide 3 — CWE-134 và ranh giới tin cậy

**1:25–2:20** · 55 giây

CWE-134 là mã định danh cho một dạng điểm yếu. Trên sơ đồ, dữ liệu đi từ bên ngoài vào đối số định dạng, rồi hàm in phân tích nó như một mẫu. Dữ liệu đó có thể là một dòng đọc từ tệp hoặc thông báo nhận qua giao diện. Nếu nội dung bên ngoài quyết định mẫu, nó cũng có thể thay đổi cách hàm diễn giải lời gọi. Điểm này liên quan đến printf, fprintf, snprintf và cả các hàm ghi log có giao diện tương tự. Khi rà soát mã, mình bắt đầu bằng cách truy ngược nguồn của đối số định dạng.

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

Ví dụ trên slide in tên An và điểm 8. Mình đọc từ trái sang phải. Phần chữ thông thường được đưa ra đầu ra. Đến phần trăm s, printf lấy đối số chuỗi là An. Đến phần trăm d, hàm lấy đối số số nguyên là 8 và in dưới dạng thập phân. Sau đó ký hiệu xuống dòng trong mẫu kết thúc dòng. Để ý phần trăm d trên màn hình. Kiểu mà mẫu yêu cầu là int. Nếu vị trí của số 8 lại chứa một con trỏ chuỗi, hợp đồng của lời gọi sẽ bị vi phạm.

## Slide 8 — Các format specifier thường gặp

**6:15–7:10** · 55 giây

Có ba ký hiệu cần nhớ cho phần demo. Phần trăm s dùng để in chuỗi. Đối số phải trỏ đến dữ liệu chuỗi hợp lệ cho lời gọi đó. Phần trăm d in số thập phân từ một giá trị kiểu int. Cuối cùng, hai dấu phần trăm liên tiếp trong mẫu sẽ tạo ra đúng một dấu phần trăm ở đầu ra. Ký hiệu này đặc biệt vì nó không lấy thêm đối số. Nhờ vậy, nhóm em có thể nhìn thấy bộ phân tích mẫu đang làm việc bằng một ví dụ đơn giản và dự đoán chính xác được kết quả.

## Slide 9 — Hai dấu phần trăm nằm trong dữ liệu

**7:10–8:00** · 50 giây

Hai dấu phần trăm trên màn hình đi qua lời gọi này mà vẫn còn nguyên. Mẫu ở đối số đầu chỉ bảo printf in một chuỗi. Chuỗi cần in là message, nằm ở đối số tiếp theo. Hai dấu phần trăm thuộc về dữ liệu đó.

*[Rê con trỏ lần lượt qua đối số đầu và biến message.]*

Phần vừa rồi cho thấy mỗi vị trí đảm nhận một vai trò. Phần tiếp theo sẽ đổi vị trí của đúng một biến để quan sát vai trò đó thay đổi thế nào. Em chuyển lời cho bạn [tên người 2].

## Khi quay

Dừng một nhịp khi chỉ vào hai đối số trên slide 9, rồi chuyển lời.
