# Người 2 — Cơ chế lỗ hổng, thực hành bài Lab và khai báo AI

Slide 10–25 · 12 phút (8:00–20:00 trong bản ghép 3 người, hoặc 0:00–12:00 nếu tách riêng phần 2)

Đọc phần lời nói ngay dưới mốc thời gian. Chữ nghiêng trong ngoặc vuông là thao tác chuyển cảnh giữa slide và terminal WSL khi ghi hình YouTube Unlisted. Thay `[tên người 3]` trước buổi quay.

## Slide 10 — Dữ liệu đi vào vị trí mẫu

**8:00–8:40** · 40 giây

Cảm ơn bạn. Ở đoạn mã trên màn hình, biến `message` đứng ngay vị trí tham số đầu tiên của `printf`, tức là vị trí dành cho chuỗi mẫu định dạng. Vì vậy, hàm `printf` sẽ phân tích nội dung bên trong `message` như các chỉ thị định dạng thay vì dữ liệu thuần túy. Nếu nguồn bên ngoài chi phối được nội dung biến này, chương trình xuất hiện điểm yếu CWE-134.

## Slide 11 — Phân tích lời gọi và hành vi không xác định

**8:40–9:20** · 40 giây

Trong ví dụ cố định này, `message` chỉ chứa cặp dấu phần trăm, nên kết quả in ra một dấu phần trăm và không đọc thêm đối số. Tuy nhiên, xét về hợp đồng của lời gọi trong C: khi chuỗi mẫu yêu cầu đối số mà bên gọi không truyền đủ, hoặc kiểu dữ liệu không khớp, chương trình rơi vào hành vi không xác định. Từ sự lệch pha này, nhóm xét ba nhóm hệ quả chính đối với an toàn phần mềm.

## Slide 12 — Denial of Service

**9:20–9:55** · 35 giây

Hệ quả đầu tiên là gián đoạn dịch vụ, hay Denial of Service. Khi chỉ thị định dạng khiến hàm đọc qua vùng địa chỉ không hợp lệ, tiến trình có thể bị hệ điều hành dừng đột ngột. Tác động thực tế phụ thuộc vào vai trò của tiến trình đang chạy và thời gian hệ thống giám sát cần để khôi phục dịch vụ.

## Slide 13 — Memory Disclosure

**9:55–10:30** · 35 giây

Hệ quả thứ hai là lộ thông tin từ bộ nhớ, hay Memory Disclosure. Do họ hàm định dạng sinh đầu ra văn bản, dữ liệu nội bộ trên thanh ghi hoặc ngăn xếp có thể xuất hiện trong phản hồi trả về hoặc tệp ghi nhật ký. Khi đánh giá mức độ rủi ro, cần xét dữ liệu nào nằm trong tiến trình, đầu ra được gửi đi đâu và ai có quyền đọc đầu ra đó.

## Slide 14 — Memory Read và đầu ra quan sát được

**10:30–11:05** · 35 giây

Cần phân biệt thao tác đọc nội bộ với việc lộ thông tin ra bên ngoài. Trên sơ đồ, dữ liệu được đọc từ bộ nhớ, đi vào luồng xuất của hàm định dạng, rồi mới đến kênh mà người ngoài quan sát được. Tách riêng ba mắt xích này giúp ta đánh giá chính xác phạm vi ảnh hưởng trong từng ngữ cảnh ứng dụng.

## Slide 15 — Memory Write và ngữ nghĩa của %n

**11:05–11:45** · 40 giây

Hệ quả thứ ba liên quan đến thao tác ghi bộ nhớ thông qua chỉ thị `%n`. Theo đặc tả thư viện chuẩn C, `%n` không in ra ký tự hiển thị mà ghi tổng số ký tự đã phát của lời gọi hiện tại vào địa chỉ do đối số con trỏ tương ứng chỉ tới; với biến kiểu 2 byte `short`, ta có biến thể `%hn`. Nếu chỉ thị này xuất hiện ngoài dự kiến, trạng thái dữ liệu của chương trình có thể bị thay đổi.

## Slide 16 — Khi trạng thái ảnh hưởng đến luồng thực thi

**11:45–12:20** · 35 giây

Khi một biến trạng thái hoặc biến cờ điều kiện bị thay đổi giá trị ngoài ý muốn, nhánh rẽ tiếp theo của chương trình cũng thay đổi theo. Mức độ tác động phụ thuộc vào ý nghĩa của biến bị ảnh hưởng, quyền hạn tiến trình và các cơ chế bảo vệ bộ nhớ đang bật trên hệ thống.

## Slide 17 — Demo 1 — Từ hai dấu phần trăm còn một

**12:20–13:15** · 55 giây

Trước khi sang bài tập thực hành chính, mình quan sát nhanh sự thay đổi vai trò của dữ liệu qua ví dụ cơ sở trong thư mục `demo`.

*[Chuyển cảnh từ cửa sổ PDF sang cửa sổ Terminal tab 1 đang mở tại thư mục `demo`. Gõ `make -B demo-risk` và nhấn Enter.]*

Trình biên dịch GCC lập tức phát cảnh báo bảo mật ngay tại dòng `printf(message)`. Ở kết quả chạy phía dưới, chuỗi đầu vào có hai dấu phần trăm nhưng đầu ra chỉ còn một dấu, chứng tỏ dữ liệu đã được bộ phân tích đọc như chuỗi mẫu.

*[Rê chuột chỉ vào dòng cảnh báo của GCC và dòng `Tien do: 100%`, giữ 2 giây rồi chuyển lại cửa sổ Slide PDF.]*

## Slide 18 — Thực hành bài Lab — Quy trình 4 bước trên `vul.c`

**13:15–13:55** · 40 giây

Bây giờ em xin trình bày phần thực hành trọng tâm của nhóm trên chương trình `lab/vul.c`. Sơ đồ trên slide tóm tắt quy trình bốn bước: thứ nhất, khởi chạy chương trình với mã số sinh viên `23001915` để lấy các thông số được cá nhân hóa; thứ hai, đưa chuỗi kiểm thử vào để xác định vị trí vùng đệm trên ngăn xếp; thứ ba, tính toán độ rộng in và dùng script Python tạo tệp `input.txt`; và thứ tư, điều hướng tệp `input.txt` vào chương trình để kiểm chứng kết quả. Trong phiên minh họa trên WSL `x86_64`, em cố định không gian địa chỉ bằng lệnh `setarch x86_64 -R` để địa chỉ biến trên ngăn xếp giữ ổn định giữa các lần chạy.

## Slide 19 — Bước 1 — Thông số đầu vào với MSSV `23001915`

**13:55–14:50** · 55 giây

Ở bước một, hàm băm `hash_mssv` nhận mã số sinh viên `23001915` làm hạt giống để sinh bộ thông số riêng cho nhóm: kích thước vùng đệm `user_input` là `144 bytes`, biến mục tiêu `target_val` nằm tại địa chỉ `0x7fffffffdec8`, kiểu dữ liệu kiểm tra là `unsigned short` kích thước 2 byte. Giá trị khởi tạo ban đầu là `0x12345678`, tức hai byte thấp đang là `0x5678`, và đề bài yêu cầu cập nhật giá trị biến này thành `0xBA`, tương đương `186` ở hệ thập phân.

*[Chuyển cảnh sang cửa sổ Terminal WSL tab 2 đang mở tại thư mục `lab`. Chạy `setarch x86_64 -R ./vul 23001915` để màn hình hiện đúng khung thông số như ảnh chụp trên slide, giữ nguyên dấu nhắc `Nhập payload của bạn:` cho bước tiếp theo.]*

## Slide 20 — Bước 2 — Xác định vị trí vùng đệm trên Stack

**14:50–15:55** · 65 giây

*[Đang ở Terminal WSL tại dòng nhắc `Nhập payload của bạn:`. Dán chuỗi kiểm thử `@@@@%p_%p_%p_%p_%p_%p_%p_%p_%p_%p_%p_%p_%p_%p_%p_%p_%p_%p` rồi nhấn Enter.]*

Ở bước hai, để tìm vị trí đầu vùng đệm trên ngăn xếp, em đặt bốn ký tự `@` có mã ASCII `0x40` ở đầu chuỗi, nối tiếp bằng dãy chỉ thị `%p` ngăn cách bởi dấu gạch dưới. Trên kiến trúc System V AMD64, năm chỉ thị `%p` đầu tiên đọc lần lượt năm thanh ghi đối số từ `RSI` đến `R9`. Đếm sang vị trí thứ sáu trên màn hình terminal, ta thấy giá trị `0x255f702540404040`, trong đó bốn byte thấp `40404040` chính là bốn ký tự `@@@@` vừa nhập.

*[Bôi sáng cụm `0x255f702540404040` trên terminal trong 3 giây, sau đó chuyển lại cửa sổ Slide PDF ở Slide 20 để đối chiếu ảnh chụp rồi bấm sang Slide 21.]*

Như vậy, vùng đệm `user_input` bắt đầu chính xác tại đối số thứ 6, ký hiệu là `%6$`.

## Slide 21 — Sơ đồ bố cục Stack và cấu trúc 24 byte trong `input.txt`

**15:55–16:50** · 55 giây

*[Hiển thị Slide 21 toàn màn hình, rê chuột theo sơ đồ TikZ từ ô `%6$` xuống `%8$` rồi sang hộp `target_val`.]*

Nhìn vào sơ đồ bố cục ngăn xếp trên slide, có một chi tiết kỹ thuật quan trọng trên hệ 64-bit: địa chỉ `0x00007fffffffdec8` chứa hai byte `0x00` ở phần cao. Nếu ta đặt địa chỉ này ngay đầu chuỗi ở ô `%6$`, hàm `printf` sẽ gặp byte `0x00` và dừng đọc chuỗi mẫu ngay lập tức trước khi tới chỉ thị ghi. Do đó, nhóm thiết kế phần chuỗi định dạng nằm ở phía trước và đẩy địa chỉ 8 byte xuống cuối tệp. Cụ thể, ô `%6$` chứa 8 byte đầu `%185x_%8`, ô `%7$` chứa `$hn_____` gồm 5 dấu gạch dưới để căn chẵn đúng 16 byte, tức hai ô 8 byte. Nhờ căn lề chẵn này, 8 byte địa chỉ Little-Endian nằm trọn vẹn trong ô thứ 8, tức `%8$`, trỏ thẳng tới biến `target_val`.

## Slide 22 — Bước 3 — Phép tính độ rộng và tạo tệp `input.txt`

**16:50–17:50** · 60 giây

Ở bước ba, ta kiểm tra phép tính số ký tự phát ra trước khi chỉ thị `%8$hn` thực thi. Giá trị mục tiêu cần đạt là `0xBA`, đổi sang hệ thập phân là `186`. Chỉ thị `%185x` in giá trị thập lục phân của đối số đầu tiên với độ rộng tối thiểu 185 ký tự, cộng thêm 1 ký tự gạch dưới `_` ngay sau đó là tròn **186 ký tự**. Khi gặp `%8$hn`, `printf` lấy con trỏ ở đối số thứ 8 và ghi con số `186` dưới dạng số nguyên 2 byte `unsigned short` vào địa chỉ `0x7fffffffdec8`.

*[Chuyển cảnh sang cửa sổ Terminal WSL tab 2. Chạy lệnh Python tạo `input.txt` như trên slide, sau đó có thể gõ `wc -c input.txt` để xác nhận tệp đúng 24 byte.]*

Em dùng một dòng lệnh Python ghi trực tiếp luồng byte nhị phân ra tệp `input.txt` để bảo toàn chính xác thứ tự Little-Endian của địa chỉ 64-bit, tổng dung lượng tệp là 24 byte, nhỏ hơn nhiều so với giới hạn 144 byte của vùng đệm.

## Slide 23 — Bước 4 — Kết quả kiểm chứng trên chương trình `vul`

**17:50–18:50** · 60 giây

*[Tiếp tục trên cửa sổ Terminal WSL tab 2, gõ lệnh `setarch x86_64 -R ./vul 23001915 < input.txt` và nhấn Enter.]*

Ở bước bốn, em điều hướng trực tiếp tệp `input.txt` vừa tạo làm đầu vào chuẩn cho chương trình `vul` với mã sinh viên `23001915`. Sau khi hàm `printf(user_input)` chạy xong, phần kiểm tra kết quả bên dưới cho thấy giá trị hai byte thấp của biến mục tiêu đã đổi từ `0x5678` sang đúng `0xBA`, tức `186`, và chương trình in dòng xác nhận `[SUCCESS] Chúc mừng! Bạn đã khai thác thành công!`.

*[Bôi sáng hai dòng `Giá trị target sau khai thác: 0xBA (186)` và `[SUCCESS]` trong 3 giây, sau đó chuyển về lại cửa sổ Slide PDF ở Slide 23 rồi sang Slide 24.]*

## Slide 24 — Phân công công việc các thành viên trong nhóm

**18:50–19:20** · 30 giây

Slide này tóm tắt phân công công việc của ba thành viên trong nhóm. Bạn thứ nhất phụ trách nghiên cứu nền tảng CWE-134, quy ước gọi hàm AMD64 ABI và cơ chế hàm biến đối số. Em — Người 2 với mã sinh viên `23001915` — phụ trách phân tích cơ chế đọc ghi bộ nhớ, trực tiếp thực hiện bài thực hành `vul.c`, viết script sinh `input.txt` và ghi hình minh họa. Bạn thứ ba phụ trách phân tích CVE-2012-0809, các cơ chế phòng vệ bộ nhớ, cờ biên dịch an toàn trên GCC và phần đối chiếu bản vá.

## Slide 25 — Khai báo minh bạch việc sử dụng AI

**19:20–20:00** · 40 giây

Theo quy định của bài tập về tính minh bạch khi sử dụng công cụ trí tuệ nhân tạo, nhóm em xin khai báo rõ: trong ba mức độ được phân loại, nhóm áp dụng **Mức 2 — Đồng sáng tạo có kiểm soát theo thiết kế của sinh viên**. Cụ thể, toàn bộ phần thực nghiệm cốt lõi — bao gồm biên dịch và chạy `vul.c` với mã sinh viên `23001915`, dò vị trí offset `%6$` trên ngăn xếp, tính toán độ rộng 186 ký tự, tạo và kiểm thử tệp `lab/input.txt`, chụp ảnh kết quả cũng như quay thuyết minh — đều do sinh viên trực tiếp thực hiện và kiểm chứng. Công cụ AI được nhóm sử dụng để hỗ trợ dàn trang LaTeX Beamer, vẽ lại sơ đồ ngăn xếp bằng TikZ theo đúng số liệu của nhóm và rà soát câu chữ kịch bản thuyết trình. Tiếp theo, em xin nhường lời cho bạn `[tên người 3]` trình bày phần phòng chống và khắc phục.

## Lưu ý khi quay video YouTube Unlisted

1. Mở sẵn 2 cửa sổ ở tỷ lệ 16:9 và dùng phím tắt `Alt + Tab` (hoặc Scene trong OBS Studio):
   - **Scene 1 (Slide PDF):** Mở `slides/main.pdf` ở chế độ toàn màn hình.
   - **Scene 2 (WSL Terminal):** Mở sẵn 2 tab trong Windows Terminal (phông chữ cỡ 16–18pt): Tab 1 tại thư mục `demo/`, Tab 2 tại thư mục `lab/` đã biên dịch sẵn `./vul`.
2. Sau khi xuất video `.mp4`, tải lên YouTube, ở bước **Visibility (Chế độ hiển thị)** chọn **Unlisted (Không công khai)**, kiểm tra lại độ nét 1080p để người chấm đọc rõ các con số hex trên terminal trước khi nộp link kèm tệp `lab/input.txt` và slide.
